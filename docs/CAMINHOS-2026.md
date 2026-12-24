# Caminhos para o port rodar — pesquisa online (2026-12-24)

Pergunta: o que ainda falta para este port "dar certo"? Resposta em duas trilhas,
com evidência/link para cada afirmação.

## Descoberta principal: Roblox JÁ roda em Switch de verdade — via Linux4Switch + Cordial

Não via Atmosphere/libnx (a rota deste repo), mas via **userspace Linux no Switch**
(switchroot/Switchroot Fedora, kernel 4.9 l4t). O upstream do Cordial trackeia isso:

- Issue [#71 "Nintendo Switch Linux support"](https://github.com/luohoa97/cordial/issues/71) e
  issue [#85](https://github.com/luohoa97/cordial/issues/85).
- Testador "SpritBit" (Tegra X1, Fedora switchroot, driver NVIDIA Vulkan 32.7.x):
  client inicializa, flags OK, **tela de login funciona, menu principal renderiza e
  entra em servidor** ("Natural Disaster Survival actually starts" — primeira vez que
  Roblox roda em Linux num Switch).
- Crash restante: SIGSEGV determinístico a ~34 s ao entrar em jogo **com avatar de
  roupa em camadas**, sempre no mesmo offset `0xc68e0` de `libnvidia-glvkspirv.so.32.7.6`
  (compilador SPIR-V do driver fechado da NVIDIA). Jogo sem avatares roda 365 s sem crash.
- Workarounds já testados por eles: FastFlag `FStringGraphicsVulkanShaderMTDenyPattern=4318:.*`
  → **não resolveu**; Renderer OpenGL ES (`CORDIAL_GRAPHICS=gles`) → crasha mais cedo (~6,5 s), pior.
- #85 foi fechada em 22/12 como "not planned" (sem resposta do testador), mas o
  mantenedor pediu explicitamente: **testar em 0.36+ com GLES e reportar para reabrir**.
- Status atual upstream (v0.37.2, 23/12): pacotes aarch64 publicados a cada release;
  caminho GLES existe como fallback (ADR-061); "On a Nintendo Switch games crash" é o
  único item de ARM64 em aberto na doc oficial (cordial.mintlify.app/status e /multiarch).

**Conclusão da trilha hardware:** o caminho curto para "Roblox no Switch" hoje não é
portar `native/` para libnx ("meses", como diz o STATUS-EDEN) — é instalar Linux4Switch,
testar o Cordial aarch64 atual (Vulkan e GLES) num Tegra X1 real e reportar em #71/#85.

## Trilha Eden (emulador): o que ainda falta no harness NRO

Estado local: `port/build/cordial-switch-test*.nro` boota no Eden v0.2.1 + llvmpipe
("Loading Roblox Switch Port") mas dá Userspace PANIC; o bisect antigo apontava
`video.init/framebuffer`, porém a evidência nova (abaixo) mostra abort **antes** de
qualquer stage gravar log, logo após o init de console/applet.

Faltam (em ordem de custo/benefício):

1. **Atualizar o Eden** — temos v0.2.1 stable (01/06). Nightlies posteriores trouxeram
   várias correções de homebrew/NRO: args para NRO (#4013, setting `program_args`),
   ETC2 no renderer (#4061), fixes p/ homebrew com compilador MESA (#4012), fix de
   abort em IterateDirEntries (#4100), stubs `sm:AtmosphereHasService`/`GetSystemInfo`.
   Nightlies: `git.eden-emu.dev/eden-ci/nightly`.
2. **Rebuildar com o FIX e13b** (log em `sdmc:/cordial-test.log`, ainda não commitado) —
   o Eden atual (`~/.local/share/eden/sdmc`) está sem o log, ou seja o loop de evidência
   segue quebrado: ou rodou build antigo (dead code `if (FILE* f = nullptr)`), ou o
   `fsdevMountSdmc`+fopen falha silencioso sob o Eden. Adicionar fallback de erro visível.
3. **Simbolizar o PANIC em vez de bisectar às cegas**: os backtraces do
   `~/.local/share/eden/log/eden_log.txt` (PC=0x80DB1CF0, LR=0x80DB331C) são endereços
   de execução já mapeados pelo Eden. Testado hoje: `addr2line` direto não funciona — o
   ELF é NRO pré-linkado (seções em vaddr≈0, `.text` em 0..5c808, sem `-g`) e o log do
   Eden não imprime a base de carregamento. Para simbolizar: (a) rebuildar com `-g`,
   (b) achar a base B subtraindo um offset conhecido — ex.: `stage()` está em +0x8a0; ou
   (c) dump do core/gdbstub se o Eden suportar. Sem isso, seguir bisect + Suyu paralelo.
4. **Isolar Eden vs libnx**: rodar o MESMO .nro no Suyu já instalado
   (`emulator/squashfs-root/usr/bin/suyu-cmd`, que bootou o launcher por 12 s sem PANIC).
   Se paniciar igual → bug é do harness/libnx (framebuffer duplo + MakeLinear sob
   emuladores é suspeito); se só Eden panic → limitação do Eden v0.2.1.
5. Variáveis baratas no video_backend: testar `num_fbs=1` e pular `framebufferMakeLinear`
   no primeiro teste (llvmpipe + nvMap sob emulador é o ponto mais frágil).
6. **Recopiar o payload**: `~/.local/share/eden/sdmc/roblox/{libroblox.so,base.apk}` sumiu
   (reinstalação de 24/12); fonte local: `work2/lib/arm64-v8a/libroblox.so` (2.750.0.2046) e
   `backend/xapk`. Sem isso o gate do launcher sempre reporta MISSING.
7. Higiene: commitar Makefile/script de build em `port/` (hoje os .nro saem de comandos
   ad-hoc; as variantes bisect não são reproduzíveis) e commitar o e13b/e14.

### Resultado do isolamento e da instrumentação (2026-12-24)

Feito nesta sessão (itens 3, 4 e 7 acima):

- **Isolamento concluído: o bug NÃO é do Eden.** O mesmo NRO panicou idêntico no
  Suyu v14.0.1 ("Userspace PANIC! info2=0x4", `debug_buffer_err_code=4359`, aos ~2,3 s,
  depois de `GetTouchScreenMode`). Bug é do harness/libnx sob emulador (ou regressão
  da toolchain nova: gcc 16.1 + libnx 4.12; o launcher antigo que boota 12 s foi
  compilado antes). Logs: `/tmp/opencode/suyu-full.log`, `~/.local/share/suyu/log/`.
- **Simbolização funcionou** (rebuild com `-g3` em `port/build/*.elf`, viés derivado de
  `entry=0x803c6...` vs `_start`): PC1 cai exatamente em `svcBreak+4` no caminho de
  abort; o loop infinito é um `udf #0` logo após `bl svcBreak` dentro de
  **`diagAbortWithResult`** (libnx-4.12, `runtime/diag.c`) — ou seja, libnx aborta em
  console/applet init e morre no próprio loop fatal, não mais em video/framebuffer.
- **Instrumentação added (e17/e18)**: override do fraco `diagAbortWithResult` +
  eco de cada stage via `svcOutputDebugString`, para o motivo do abort aparecer no log
  do emulador. Ainda sem sucesso: nenhum FS Open nos logs e `cordial-test.log` nunca
  aparece — o abort ocorre antes/aterror do primeiro `fopen`. Suspeita adicional: a run
  instrumentada morreu diferente (bad_alloc/terminate dentro de stdio), então a própria
  instrumentação sob emulador é instável. Provas mínimas em `port/switch/probe.cpp`
  (`PROBE_BARE`/`PROBE_CONSOLE`/`PROBE_MOUNT`).
- **Conclusão prática:** o harness Eden fica como validador secundário; a trilha ativa
  passa a ser a de hardware — ver `docs/LINUX4SWITCH.md`.

### e19 (2026-12-24, tarde): revisão — emulador não valida mais NRO nenhum

Rebuild do harness com `-O2` panicou igual ao `-O1` (2/2 runs no Suyu), e o **launcher
simples** (`roblox-switch.nro`, antes estável por 12 s) também passou a panicar (~2 s,
mesma assinatura `Userspace PANIC info2=0x4` → ExceptionRaised + salto p/ endereço não
mapeado). Ou seja: todos os NROs buildados com devkitA64 16.1/libnx-4.12 atuais panicam
sob Suyu/Eden de forma não-determinística, incluindo builds antes "bons". Suspeita:
ambiente do host (libs/atualizações) ou regressão toolchain×emulador — fora do alcance
do repo. **Ação:** parar de usar emulador como veredito; os artefatos vão para o release
v0.2 com notas honestas e serão validados primeiro no hardware real (Sphaira/hbmenu),
onde a stack libnx roda nativamente na Atmosphere.

### e20 (2026-12-24, fim da tarde): o console-alvo é Switch 2 — trilha completa reorientada

Descoberto que o aparelho do usuário é um **Nintendo Switch 2**: a trilha Linux4Switch/
Cordial-Tegra-X1 não se aplica (sem kernel comunitário p/ T239) e Atmosphère não existe
para ns2. Novo plano documentado em `docs/SWITCH2.md`: acesso via kaiHEN (exige firmware
≤ 23.0.1, sem downgrade), NROs nativos recompiláveis com libounce (ouncebrew/ounce-devkit), e o caminho do Roblox completo dentro do **NX2PC v0.5.5** (Arch ARM no guest LKL
com GPU+som; lançado 24/12/2026) — fronteira ainda não explorada por ninguém.

## O que NÃO vai funcionar no Eden (alinhamento de expectativa)

- Rodar o **Cordial completo** dentro do Eden exige portar todo `native/` + runtime Rust
  para libnx: bionic linker sobre newlib, threads, sockets, PipeWire/Wayland → nada disso
  existe; e o maior bloqueio é gráfico — **libnx não tem API GLES/Vulkan para o guest**
  (homebrew renderiza por CPU no framebuffer). O harness NRO continua sendo o teto do que
  é possível validar no emulador; Roblox de verdade dentro do Eden não é caminho.
- Fork `sources/switchblox` (Cinnamonbunni): descreve-alvo "atmosphere CFW", mas o clone
  local (521f327) e a árvore atual não têm backend Switch/libnx visível (`patches/` vazio).

## Bloxicon (rota 2016) — sem mudança de status

Continua exigindo permissão do LeZergan + servidor próprio; nada novo online que mude isso.

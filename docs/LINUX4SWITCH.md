# Linux4Switch + Cordial aarch64 — runbook do Switch físico

Atualizado em 2026-12-24. Este é o **caminho curto** definido em `docs/CAMINHOS-2026.md`:
rodar Roblox no Switch de verdade via Linux no console (Tegra X1) usando os pacotes
aarch64 oficiais do [Cordial](https://github.com/luohoa97/cordial), sem passar pelo Eden/libnx.

## Estado verificado hoje (2026-12-24)

- **v0.37.2** publicada em 2026-12-23 com pacotes aarch64 para todos os formatos
  (AppImage, `.deb` arm64, `.rpm` fc44/fc45, flatpak). Kit baixado e **hashes
  conferidos contra o `SHA256SUMS` oficial** em `backend/switch-kit-0.37.2/`:

  | Arquivo | SHA256 (prefixo) | Uso no Switchroot |
  |---|---|---|
  | `Cordial-0.37.2-0-g4b03f27-aarch64.AppImage` | `bbef3cf…` | qualquer distro (não requer FUSE se extraído) |
  | `cordial_0.37.2-1_arm64.deb` | `b4c5ed7…` | Ubuntu/Debian l4t |
  | `cordial-0.37.2-1.fc44.aarch64.rpm` / `.fc45.…` | `df60049…` / `7a334f2…` | Fedora switchroot |
  | `Cordial-v0.37.2-aarch64.flatpak` | `98b60f6…` | sessões flatpak (foi assim que #85 foi reportado) |

- Smoke test local passou: o AppImage aarch64 **carrega e roda sob emulação
  qemu-aarch64** nesta máquina (`qemu-aarch64 ./Cordial-….AppImage --appimage-extract-and-run`
  → CLI respondeu `cordial: unknown option; see cordial --help`). O pacote não está
  quebrado; o teste fino só no hardware real.
- Issue de tracking [#85](https://github.com/luohoa97/cordial/issues/85) foi fechada
  como "not planned" em 22/12 **por falta de resposta do testador**, com pedido
  explícito do mantenedor (LimesKey): testar **Renderer = OpenGL ES numa versão ≥0.36**
  e relatar o resultado que **reabrem**. [#71](https://github.com/luohoa97/cordial/issues/71)
  virou duplicada dela; commit `0def863` (23/12) atualizou a doc oficial: ARM64 já foi
  executado em hardware real.

## O que se sabe do comportamento no Tegra X1 (reportado por burtvadr/SpritBit)

- **Vulkan funciona longe**: login, menu principal e entrar em servidor ("Natural
  Disaster Survival actually starts"). Driver: NVIDIA Tegra X1 nvgpu, série 32.7.x
  (L4T R32, fim de vida — não há driver novo para o SoC).
- **Crash restante**: SIGSEGV determinístico a ~30–90 s ao renderizar avatar com roupa
  em camadas; PC sempre no offset `0xc68e0` de `libnvidia-glvkspirv.so.32.7.6`
  (compilador SPIR-V fechado da NVIDIA). Sem avatares: roda minutos sem crash (365 s testado).
- `FStringGraphicsVulkanShaderMTDenyPattern=4318:.*`: **testado e NÃO resolveu**
  (não é race condition) — não gastar tempo com isso de novo.
- GLES na 0.34 crashes mais cedo (~6,5 s no init), pior que Vulkan — mas exatamente o
  cenário ≥0.36/0.37.x que o mantenedor pediu para retestar e reportar.
- Avisos do próprio Cordial: sessão **X11 derruba webviews** (login via navegador, Join,
  Robux) — usar sessão **Wayland** quando possível; cliente é não-oficial, há risco de
  ban (aviso oficial no README).

## Passo a passo no console

### 0. Pré-requisito bloqueante: console Erista (Tegra X1)
O Linux4Switch só funciona no Switch original 2017 (HAC-001, Tegra X1/Erista; testadores
usam serial tipo `XAW1`/`XK`… confirmar o modelo em Ajustes → Sistema ou na etiqueta).
**v2 revisado (Mariko), Lite e OLED não têm boot chain comunitária.** Sem Erista, esta trilha morre aqui.

### 1. Instalar Linux4Switch
Seguir o guia oficial da sua distro switchroot (Fedora 42/44 ou Ubuntu l4t) — kernel
comunitário 4.9.x-l4t + driver NVIDIA 32.7.x. Comunidade: Discord linux4switch
(`https://discord.gg/z8kSs4Vhs`, linkado em #71). Instalar `gdb` e confirmar com:

```sh
uname -a                                  # 4.9.xxx-l4t+ aarch64
vulkaninfo --summary | grep driverVersion # NVIDIA Tegra X1 (nvgpu), 32.7.x
echo $XDG_SESSION_TYPE                    # ideally "wayland"
```

### 2. Copiar e instalar o kit
Transferir `backend/switch-kit-0.37.2/` para o console (scp/ssh ou pendrive USB-C).

Atalho automatizado rodando no próprio Switchroot (valida SHA256, checa Vulkan/Wayland/espaço e instala):

```sh
./scripts/install-cordial-l4t.sh              # padrão: AppImage extraído -> ~/.local/bin/cordial
./scripts/install-cordial-l4t.sh --pkg rpm    # ou pacote nativo (dnf/apt) conforme a distro
```

```sh
# Fedora switchroot:
sudo dnf install ./cordial-0.37.2-1.fc4X.aarch64.rpm     # X = 44/45 conforme a distro
# Ubuntu l4t:
sudo apt install ./cordial_0.37.2-1_arm64.deb            # deps podem exigir repo ativo; senão, AppImage
# Qualquer distro (mais robusto — bundla runtime, como sugerido em #71):
chmod +x Cordial-0.37.2-0-g4b03f27-aarch64.AppImage && ./Cordial-*.AppImage   # ou --appimage-extract sem FUSE
```

Rodar com log sempre: `cordial 2>&1 | tee ~/cordial.log` (ou via flatpak/AppImage equivalente).

### 3. Matriz de testes (evidência para reabrir o #85)
1. **Vulkan default**: login → menu → entrar num jogo sem avatar de camadas; manter
   aberto ≥4 min (pedido mínimo do mantenedor em #71/#85). Anotar linhas `[cordial] health: …`.
2. **Com roupa em camadas** (ou entrar num lugar cheio): espera-se o SIGSEGV no driver.
   Imediatamente após o crash coletar:
   ```sh
   coredumpctl info                                   # stack + Signal
   tail -30 ~/cordial.log                            # linha "shell:" diz qual sinal matou
   sudo gdb /usr/bin/cordial-run $(coredumpctl info -q --field=EXE | head -1) \
        -ex 'thread apply all bt 20' -ex 'info proc mappings' -batch > ~/bt.txt  # se houver coredump+gdb
   grep -i nvidia <<< "$(…)"                          # mapear offset p/ libnvidia-glvkspirv (esperado 0xc68e0)
   ```
3. **GLES (o teste que reabre o #85)**: Ajustes → Renderer → OpenGL ES, ou
   `CORDIAL_GRAPHICS=gles cordial …`. Medir até onde vai vs os ~6,5 s da 0.34 e gravar a mesma evidência.

### 4. Reportar upstream
Comentar/reabrir [#85](https://github.com/luohoa97/cordial/issues/85) com: saída de
`cordial --doctor`, `uname -a` + versão do driver, resultados dos itens 1–3 acima e os
logs/backtraces. O mantenedor não tem Switch para testar; patches virão da comunidade e
são aceitos se gated por plataforma (#71). Divulgar também no Discord linux4switch — o
próprio burtvadr acha que a comunidade de Tegra pode saber de workaround para o crash do compilador SPIR-V.

## Expectativa honesta

- O crash final está dentro do driver fechado da NVIDIA (EOL no Tegra X1): se for um bug
  intratável do compilador SPIR-V, não há correção de fornecedor — o objetivo principal é
  gerar dados para upstream/comunidade e verificar se flags/configurações/0.37.x mudam o quadro.
  Sucesso já é alcançado quando: login+menu+jogo sem avatar estável por minutos no hardware,
  documentado e reportado — primeira vez que Roblox roda em Linux num Switch de forma reprodutível.

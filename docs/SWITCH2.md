# Switch 2 — console-alvo real (atualizado 2026-12-24)

O console do usuário é um **Nintendo Switch 2**. Isso invalida tudo que era específico do
Switch original (Erista/Tegra X1, Linux4Switch/Switchroot, Atmosphère). Este documento
registra o estado da cena ns2 e o plano deste repo. Fontes nas referências no final
(tudo verificado em 2026-12-24).

## O que NÃO vale aqui

- **Linux4Switch + Cordial Tegra X1** (`docs/LINUX4SWITCH.md`): exige Switch original;
  não existe kernel Linux comunitário para o Tegra T239. A trilha continua válida só
  como referência/para quem tem Erista.
- **Os NROs v0.1/v0.2 deste repo** (devkitA64 + libnx-4.12, Switch 1): não rodam no ns2
  como estão. Há caminho nativo via libounce (abaixo) → release com variante ns2.

## Acesso ao console ("CFW" no ns2 = kaiHEN)

Atmosphère ainda não existe para Switch 2; o ambiente da comunidade é o **kaiHEN**
(ouncebrew/kaihen). Restrição dura: **firmware ≤ 23.0.1**. O exploit público vai só até
23.0.1 (o oficial mais recente na mídia de dezembro/2026 era 23.6.x, sem exploit), e
**não há downgrade** — console que já atualizou sozinho fica bloqueado até aparecer nova
vulnerabilidade. Manter offline (os servidores da Nintendo bloqueiam os pontos de entrada). Há risco
de brick documentado pelos autores de todos os entry points; ler antes de qualquer passo:

- **Jinkies!** (cpypwn/Jinkies): semi-untethered, roda kaiHEN a partir do save do jogo
  *Jinki: Resurrection* v1.0.0 (título `0100C0501396E000`); ~30 s por boot; precisa do
  release do kaiHEN extraído na raiz do cartão (`hbmenu.nro`, `kaihen/`, `switch/ounceshell/`).
- **ns2jb + SmileBASIC 4** (tethered via PC/WSL com Node.js): FS exploit instável.
- **CivSwitch / CivSwitchFS-kaiHEN**: exige o cartucho *Civilization VII* v1.0.0; o modo
  persist:chain é semi-untethered após instalar.

Após kaiHEN ativo: abrir jogo nativo segurando R para chamar o hbmenu (primeira vez só
grava a policy do jogo). O release traz OunceShell (`switch/ounceshell/`) como shell de
homebrew — o menu compatível citado pela doc do NX2PC é justamente "Sphaira ou similar".

## Stack nativa ns2: libounce + ounce-devkit

**libounce** (ouncebrew/libounce) = libnx com mudanças para Switch 2; **OunceVK** traz
Vulkan 1.4, EGL, OpenGL e GLES; **libkaihen** dá acesso JIT/plugins do kaiHEN. O
`ouncebrew/ounce-devkit` integra tudo no pacman do devkitPro (repo `[ounce]`,
pkg.ouncebrew.org): `sh install.sh` com o devkit instalado, ou imagem docker pronta
(`devkitPro/devkita64` + dev).

Port deste repo: trocar a linha de regras do Makefile em builds ns2 —
`include $(DEVKITPRO)/libnx/rules.mk` → `include $(DEVKITPRO/libounce/switch2_rules)`;
o linker continua `-lnx` (agora libounce). Meta: variante SWITCH2=1 do launcher e do
harness na próxima release.

## Caminho para o Roblox no Switch 2: NX2PC (fronteira aberta)

**NX2PC v0.5.5** (ex-NX2Linux; EreCore/NX2PC — rename + GPU/som, lançado **hoje**,
2026-12-24): Arch Linux ARM aarch64 completo rodando dentro de um app homebrew via LKL
(kernel Linux 6.18 adaptado) — KDE Plasma 6.8 a 60 FPS com aceleração de GPU via OunceVK+Zink,
som (PipeWire/Pulse/ALSA), pacman pronto, e **DNS/HTTPS verificados em medições reais no
hardware** (LibreWolf com 32 abas pesadas; pico medido de 6.2 GiB sob o host Mario Kart World).

- Requisitos: ambiente kaiHEN funcionando + jogo **Mario Kart World** como host para o
  desktop (orçamento de memória dele é exigido; único título testado p/ desktop na 0.5.5) +
  microSD com ≥10 GB livres (FAT32/exFAT). Instalação = extrair `NX2PC-0.5.5.zip` na raiz
  do cartão → `sd:/switch/NX2PC/NX2PC.nro`; abrir pelo menu homebrew sob MKW.
- Limites documentados: **ainda não há janelas Vulkan** no guest (→ Cordial teria de usar o
  fallback GLES, ADR-061); programas que geram código em runtime não funcionam (Java,
  Box64, GCC/Go; Clang funciona — `node --jitless` funciona); sem X11.

**Ninguém publicou Roblox/Cordial rodando dentro do NX2PC/LKL até esta data.** Componentes
tornam a tentativa plausível: pacman instala dependências no guest; HTTPS/DNS confirmados
(login do Roblox alcançável); orçamento de memória sob MKW acomoda navegador pesado.
Desconhecidos honestos: comportamento de relocs/text-rel e afins do engine `libroblox.so`
contra a restrição "não gera código em runtime" do console; compatibilidade da API bionic/JNI
do Cordial (shim próprio, funciona no Pi 5) com syscalls do LKL. Se funcionar, é **primeiro
Roblox no Switch 2 em qualquer lugar** — fronteira aberta para este repo pioneerar.

Engine: `lib/arm64-v8a/libroblox.so` extraído do XAPK já em disco (`backend/`). Cordial
(android) executa esse build nativamente em Linux aarch64 sem tradução de código (ADR-043).

## Marcos propostos

1. **M1 — portão de firmware**: confirmar versão do sistema ≤ 23.0.1 e kaiHEN ativo.
   Se o console já atualizou além disso: parar; não há caminho até novo exploit público.
2. **M2 — boot nativo ns2**: launcher/harness rebuildados com libounce abertos pelo
   hbmenu/OunceShell sem crash (primeira evidência real de código deste repo no T239).
3. **M3 — desktop NX2PC**: Plasma abre sob o host MKW, terminal + pacman respondem.
4. **M4 — Cordial dentro do guest**: instalar deps via pacman; `cordial-run` aarch64
   passar do bionic linker até JNI_OnLoad/init do engine (paridade com a sessão qemu-user
   documentada pelo upstream em 0.37.x).
5. **M5 — login + servidor**: sign-in e entrar numa experiência; crashes de avatar caem na
   mesma classe de bug que o X1 teve (#85/#71, driver NVIDIA) — aqui seria OunceVK/Zink.

## Referências (verificadas 2026-12-24)

- https://github.com/ouncebrew/kaihen · https://switch2.cfw.guide · https://scenegaming.com/en/firmware/switch-2/23-0-1
- https://github.com/cpypwn/Jinkies (requisitos: firmware 23.0.1, save Jinki v1.0.0)
- https://github.com/EreCore/NX2PC (v0.5.5; medições de hardware 23–24/12/2026)
- https://github.com/ouncebrew/ounce-devkit · https://github.com/ouncebrew/libounce
- https://cordial.mintlify.app/multiarch e /status (aarch64, ADR-043/ADR-061; Tegra X1: #71/#85)

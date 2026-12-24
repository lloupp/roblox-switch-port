# Como os ports de Roblox foram feitos — pesquisa (2026-12-23)

## Veredito

**Não existe port oficial nem um port completo jogável hoje.** As 3 rotas reais:

| Rota | Estado | Custo | Jogabilidade |
|---|---|---|---|
| **Bloxicon** (fonte 2016) | ✅ Funciona (PS Vita + Switch 1.5.1) | Servidor próprio + conta Bloxicon | Places originais até 2016, online só entre Bloxicon |
| **Cordial / SwitchBlox** (`libroblox.so` Android) | ⚠️ Linux aarch64 funciona; **Switch ainda não** | Linker bionic + backend libnx | Roblox atual, mas sem Joy-Con/tela |
| **Android / Switchroot** | ⚠️ Funciona, quebra com update | Android 10/11 no Switch | Black void/polígonos após update do Roblox |

## 1. Bloxicon — `LeZergan/Bloxicon`

- Port da **fonte do Roblox 2016** (vazamento `exconfidential/roblox` via `git.rip`), não do binário.
- `patches/engine.patch` sobre baseline `e0cfac59f`, overlay `App/ Base/ Network/ Rendering/ PSVita/`.
- Loader nativo, controles nativos, renderer compartilhado, servidor próprio.
- Switch 1.5.1 = mesmo código, mesmos servidores, mesma conta.
- Licença: rendering GPL-3.0, resto **source-available** — precisa permissão escrita do LeZergan.

## 2. Cordial / SwitchBlox — `luohoa97/cordial`, `cinnamonbunni/switchblox`

- Roda `libroblox.so` **não-modificado** (116 MB) via linker bionic AOSP portado.
- `arm64-v8a` = ABI do Switch (Tegra X1). x86_64 usa dynarmic.
- SwitchBlox = fork de Cordial em `main` (521f327), **sem backend Switch ainda**: `patches/` vazio.
- Próximo passo: `cordial-run` → libnx + Mesa/NVK + Joy-Con.

## 3. Android / Switchroot + Sober

- APK oficial + Android 10 (LineageOS) via dual-boot Hekate.
- Quebra com update do Roblox (driver gráfico). Sober é wrapper Android, não port.

## Fontes

- OpenRBX: `OpenRBX-org/OpenRBX` (Roblox 2007, CMake, Win/Linux/ARM64)
- R2K16: `pato.is-a.dev/R2K16` (fonte 2016 completa: App/Network/Rendering, WindowsClient/Xbox/iOS/Android)
- Autorun/Wine-NX: Wine 11 + Box64/FEX + DXVK — **não serve** para Roblox (anticheat + DirectX 12)

## O que NÃO funciona

- Browser do Switch, APK direto, Wine (anticheat), `libroblox.so` x86_64 sem dynarmic.

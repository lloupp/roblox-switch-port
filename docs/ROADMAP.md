# Roadmap — Roblox Switch Port

## Feito (evidenciado)

- [x] Clonado: Bloxicon (9,2 MB, 426 arquivos), OpenRBX (812 MB), Cordial/SwitchBlox
- [x] Launcher `launcher/` em libnx, linkado: `build/roblox-switch.elf` (3,2 MB, ARM aarch64, `appletMainLoop`/`consoleInit`/`padUpdate` presentes)
- [x] Detecção `sdmc:/roblox/libroblox.so` + `base.apk` + `place.rbxl`

## Não feito (bloqueios reais)

- [ ] `.nro` — `nodepad`/`nacp-gen` não estão no `devkitpro` local (Cloudflare bloqueia `pkg.devkitpro.org`, sem sudo)
- [ ] Backend Cordial aarch64 — `cordial-run` → libnx/Mesa/NVK + Joy-Con (meses)
- [ ] Backend Bloxicon — aplicar `patches/engine.patch` sobre baseline `e0cfac59f` + permissão do LeZergan
- [ ] Teste em hardware — nenhum Switch/emulador nesta máquina

## Próximo passo (hardware)

1. Switch desbloqueado (RCM → Hekate → Atmosphere) + SD
2. `pacman -S devkitpro` (sudo) → `make -C launcher` → `.nro`
3. Copiar `libroblox.so` arm64-v8a para `sdmc:/roblox/`
4. Fork do Cordial: `native/` → libnx, `alsa_backend` → `na_aud`, `pipewire` → `libnx` video

# Status — Eden (antes do Nintendo)

## Feito e evidenciado (2026-12-23)

- **Backend real:** Roblox **2.750.2046** — `libroblox.so` **107 MB**, `base.apk` 99 MB em `~/.local/share/eden/sdmc/roblox/`
- **Cordial aarch64:** `cordial-root/usr/bin/cordial-run` (AppImage extraído via `unsquashfs` offset `hsqs` 936456)
- **`cordial-run --help` sob `qemu-aarch64`:** exit **0** (sysroot `/usr/aarch64-linux-gnu` + `libwayland-client0:arm64` já instalado)
- **`--check-overlays`:** exit 0 — "every overlay file matches something in this build"
- **`--jni-onload --host-libc`:** exit **0** — `LOADED in 3s: 100.5 MB`, `=== no stubs were called ===`
  - `--lib-dir` = pasta `arm64-v8a` diretamente; `--host-libc` resolve `system`/`fgetc`/`__pread_chk`
- **`--game-activity --host-libc` sob Xvfb 1280x720:** **primeira cena** — `app start as nobody signed in`, `gameLoadedCallback: place 0`, `app ready: Startup`, `app ready: Landing` (tela de login, sem conta)
- **Launcher rebuild:** `main.cpp` agora documenta o comando real do backend; `.elf` (aarch64, `appletMainLoop`/`consoleInit`/`padUpdate` presentes) + `.nro` **447 KB** reempacotados via `elf2nro`

## Não feito (bloqueios reais)

- **No Switch, `cordial-run` ainda não roda:** port libnx do `native/` (bionic linker, `alsa_backend` → `na_aud`, PipeWire → libnx video, GTK → libnx) + Mesa/NVK + Joy-Con. **Meses.** O `.nro` só detecta o payload.
- `printf` do libnx não aparece no log do Eden (console não capturado) — detecção no código, evidência visual ainda não capturada.
- Login real exige conta Roblox (nenhuma fornecida).

## Só depois: Nintendo

`RCM → Hekate → Atmosphere` + `sdmc:/roblox/{libroblox.so,base.apk}` + `.nro` em `sdmc:/switch/` + dock/portátil, sleep/resume, saves.

# Port Switch — `native/` → libnx (primeiro corte)

Fork: `sources/cordial` @ `cf8aa92` (mysolaceai/cordial, 114 MB, `native/` = 25.227 linhas).
Inventário: `native/{alsa_backend,pipewire_backend,pulse_backend,oss_backend,opensles,aaudio,accessibility,clipboard,cookies,game_activity,android_classes,...}` — os 4 backends de áudio + display (GTK/Wayland) + bionic linker.

## O que foi portado (verificado)

| Arquivo | Substitui | API libnx real (grep antes de escrever) |
|---|---|---|
| `port/switch/audio_backend.cpp` | `alsa_backend.cpp` / `pipewire_backend.cpp` | `audoutInitialize/OpenAudioOut/Start/AppendAudioOutBuffer` (esta libnx **não** tem `na_aud`) |
| `port/switch/input_backend.cpp` | keyboard/pointer Wayland/X11 | `padConfigureInput` + `padInitializeDefault` (inline) |
| `port/switch/video_backend.cpp` | GTK/Wayland window | `nwindowGetDefault` + `framebufferCreate(..., PIXEL_FORMAT_RGBA_8888)` + `framebufferBegin/End` |
| `port/switch/linker_backend.cpp` | bionic `dlopen` | `stat()` gate — `libroblox.so` ainda precisa do shim bionic |

## Evidência

- `port/build/cordial-switch-test.elf` — `ELF 64-bit aarch64`, link **0**, `nm`: `audoutInitialize`, `framebufferCreate` (pad inline).
- `.nro` 503 KB via `elf2nro`; Eden v0.2.1/Xvfb 15 s: `exit:124`, `Loading Roblox Switch Port`, `Driver: llvmpipe 25.2.8` — app vivo.
- `test_main.cpp`: video/audio/input + gate `sdmc:/roblox/libroblox.so`, saída limpa.

## Não feito (bloqueios reais)

- `cordial-run` (C++/Rust, 25k linhas `native/`) **não** foi linkado: falta portar `opensles/aaudio` → `audout`, `accessibility/clipboard/cookies` → libnx, e o linker bionic → `dlopen` Switch.
- Apresentação GLES3/NVK: libnx aqui não tem headers EGL — framebuffer é software.
- `printf` do libnx não aparece no log do Eden (console não capturado) — detecção no código.

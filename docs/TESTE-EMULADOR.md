# Teste em emulador — Suyu v14.0.1

## Baixado

- `emulator/suyu.AppImage` — 94 MB, sha256 `70b98ac52434ec7ed483784840c162185d0aa56894e8c0c4c350cad587e1f94a`
- Extraído: `squashfs-root/usr/bin/suyu-cmd` (30 MB)
- Fontes: `switch-tools/src/{elf2nro,nacptool}` + `lz4/lib/lz4.c` (compilados)

## Empacotado

`launcher/build/roblox-switch.nro` — 447 KB (elf2nro + nacptool)

## Teste (2026-12-23, Xvfb + llvmpipe)

```sh
export LD_LIBRARY_PATH=$PWD/squashfs-root/usr/lib:/usr/lib/x86_64-linux-gnu
export VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json
timeout 12 xvfb-run -a -s "-screen 0 1280x720x24" \
  ./squashfs-root/usr/bin/suyu-cmd --game ~/projetos/roblox-switch-port/launcher/build/roblox-switch.nro
```

## Resultado

- `Loading Roblox Switch Port (0000000000000000) ...` ✅
- `CreateGPU done` (llvmpipe 25.2.8) ✅
- Vivo 12s até timeout; morreu só no `play_time.bin` (sem diretório)

## Falhas anteriores (Intel)

- Xvfb sem DRI3 → `VK_ERROR_FEATURE_NOT_PRESENT`
- `VK_ICD_FILENAMES` errado; correto é `VK_DRIVER_FILES`
- Xorg :100 exige root (`Xorg.wrap`)

## Pendente

- Screenshot da tela (xwd saiu branco — janela SDL)
- Input Joy-Con (sem hardware)
- Backend real (Cordial/Bloxicon)

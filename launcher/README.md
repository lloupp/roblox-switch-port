# Roblox Switch Port — Launcher (devkitA64 / libnx)

Launcher homebrew que detecta as 3 rotas reais de port e escolhe o backend.
Não empacota o Roblox (binário fechado da Roblox Corp): o usuário coloca
`libroblox.so` (arm64-v8a) e/ou place em `sdmc:/roblox/`.

## Build

```sh
export DEVKITPRO=$HOME/devkitpro
export PATH=$DEVKITPRO/devkitA64/bin:$PATH
make -C launcher        # gera launcher/roblox-switch.nro
```

## O que prova

- Boot em Horizon/Atmosphère (`.nro` no hbmenu)
- Detecção real: `libroblox.so` (tamanho + ABI arm64) e `base.apk`
- 3 backends listados: Cordial (aarch64), Bloxicon (fonte 2016), Android/Switchroot

Ver `../docs/PESQUISA.md` e `../docs/ROADMAP.md`.

# Roblox Switch Port

Tentativa de rodar Roblox no Nintendo Switch. Dois trilhas independentes (detalhes e
evidências em `docs/`):

| Trilha | Status (2026-12) | Documento |
|---|---|---|
| **Hardware físico — Linux4Switch + Cordial aarch64** | Ativa / caminho curto: Roblox já chega a login+menu+servidor em Tegra X1 real; falta fechar o crash de avatares com camadas e reportar upstream (GLES ≥0.36 reabre [#85](https://github.com/luohoa97/cordial/issues/85)) | [`docs/LINUX4SWITCH.md`](docs/LINUX4SWITCH.md) |
| **Emulador (Eden/Suyu) — harness NRO libnx** | Secundária: boot OK, mas o harness panica no caminho de abort da libnx-4.12 (`diagAbortWithResult`); isolado e instrumentado (e13–e18). Roblox completo não roda em emulador por arquitetura (libnx sem GLES/Vulkan p/ guest) | `docs/CAMINHOS-2026.md`, `docs/STATUS-EDEN.md` |
| **Nintendo Switch 2 (console-alvo)** — kaiHEN + NX2PC 0.5.5 com Cordial aarch64 dentro do guest Arch ARM; toolchain libounce p/ NROs nativos ns2 | Fronteira aberta: sem exploit acima de firmware ≤23.0.1; ninguém publicou Roblox no NX2PC ainda — milestone M1–M5 | `docs/SWITCH2.md` |

## Estrutura do repo

- `port/` — harness de teste libnx (`test_main.cpp` + backends) e Makefile reproduzível.
- `launcher/` — NRO que detecta o payload em `sdmc:/roblox/` (gate de diagnóstico).
- `scripts/install-cordial-l4t.sh` — instalador do Cordial no Switchroot Linux4Switch
  (valida SHA256, checa Vulkan/Wayland/espaço; AppImage/deb/rpm).
- `docs/` — runbooks e resultados de bisect/isolamento.
- `backend/`, `sources/`, `tools/` — artefatos locais grandes/clones upstream: **não
  versionados** (ver `.gitignore`). O kit oficial Cordial aarch64 v0.37.x é baixável do
  [releases oficiais](https://github.com/luohoa97/cordial/releases) com `SHA256SUMS`;
  procedimento em `docs/LINUX4SWITCH.md`.

## Instalando no Switch (homebrew / Sphaira)

Os `.nro` deste repo saem como assets do [release v0.1](https://github.com/lloupp/roblox-switch-port/releases/tag/v0.1):

- via **Sphaira** → menu *GitHub* → adicionar `lloupp/roblox-switch-port` → baixar o asset;
  ou manualmente: copiar o `.nro` para `sd:/switch/`. No Sphaira dá para criar *forwarder*
  (ícone no HOME) direto da aba Homebrew.

Aviso: Sphaira instala **homebrew/NRO e NSP** — não executa o Cordial completo. O Roblox
de verdade nesta trilha roda **dentro do Linux4Switch** (boot separado, Switchroot), via
`scripts/install-cordial-l4t.sh`.

**Switch 2:** estes `.nro` são para Switch 1 (libnx) e não rodam no console 2 como estão —
requisito do Linux4Switch acima é Switch original (Erista). Caminho real no ns2 (kaiHEN +
NX2PC/libounce, milestones M1–M5): [`docs/SWITCH2.md`](docs/SWITCH2.md).

## Build local dos NROs

```sh
make -C port DEVKITPRO=$HOME/devkitpro        # harness (+ variante BISECT_NO_AUDIO)
# launcher: ver launcher/Makefile (devkitA64 + libnx 4.12, elf2nro/nacptool)
```

#!/usr/bin/env bash
# Instalador do Cordial (runtime Roblox aarch64) para Linux4Switch (Tegra X1).
# Verifica SHA256 dos pacotes, checa Vulkan/sessão/espaço e instala o formato escolhido.
set -euo pipefail

usage() { cat <<'USAGE'
Uso: install-cordial-l4t.sh [DIR_DO_KIT] [--pkg appimage|deb|rpm]
  DIR_DO_KIT  padrao: backend/switch-kit-* mais novo ao lado deste script
  --pkg       formato do pacote (padrao: appimage — o mais robusto entre distros)
USAGE
}

PKG=appimage; KIT=""
while [ $# -gt 0 ]; do case "$1" in
  --pkg) PKG="${2:?--pkg requer valor (appimage|deb|rpm)}"; shift 2 ;;
  -h|--help) usage; exit 0 ;;
  *) KIT="$1"; shift ;;
esac; done

[ -n "$KIT" ] || KIT="$(ls -d "$(dirname "$0")"/../backend/switch-kit-* 2>/dev/null | sort -V | tail -1)"
{ [ -d "$KIT" ] && [ -f "$KIT/SHA256SUMS" ]; } || { echo "ERRO: kit nao encontrado em '$KIT'. Passe o diretorio como argumento."; exit 1; }
cd "$KIT"

echo "[1/4] Integridade dos pacotes (SHA256)..."
fail=0
while read -r h n; do [ -f "$n" ] && { echo "$h  $n" | sha256sum -c - || fail=1; }; done < SHA256SUMS
[ "$fail" = 0 ] || { echo "ERRO: hashes nao conferem — NAO instale."; exit 1; }

echo "[2/4] Ambiente (arquitetura, Vulkan, sessao, espaco)..."
uname -m | grep -qx aarch64 || { echo "ERRO: requer Switch Linux aarch64 (Tegra X1)."; exit 1; }
if command -v vulkaninfo >/dev/null 2>&1; then
  vulkaninfo --summary 2>/dev/null | { grep -iE 'deviceName|driverVersion' || echo "AVISO: vulkaninfo sem saida de GPU NVIDIA?"; }
else
  ls /usr/lib/aarch64-linux-gnu/tegra/nvidia_icd.json >/dev/null 2>&1 \
    && echo "OK: ICD NVIDIA presente (vulkaninfo nao instalado)." \
    || echo "AVISO: driver Vulkan NVIDIA nao detectado; Cordial pode nao rodar."
fi
[ "${XDG_SESSION_TYPE:-}" = wayland ] || echo "AVISO: sessao '${XDG_SESSION_TYPE:-?}' != Wayland; webviews de login/Join podem falhar (use Wayland se possivel)."
avail=$(df -Pm . | awk 'NR==2{print $4}')
[ "$avail" -ge 3000 ] || echo "AVISO: apenas ${avail} MB livres; Roblox + cache pedem ~3 GB."

echo "[3/4] Instalando (${PKG})..."
case "$PKG" in
  appimage)
    img=(Cordial-*-aarch64.AppImage); [ -e "${img[0]}" ] || { echo "ERRO: AppImage aarch64 nao encontrado no kit."; exit 1; }
    chmod +x "${img[0]}"
    [ -d squashfs-root ] || "./${img[0]}" --appimage-extract >/dev/null # extrai sem depender de FUSE
    mkdir -p "$HOME/.local/bin"
    ln -sf "$PWD/squashfs-root/AppRun" "$HOME/.local/bin/cordial"
    echo "OK: ~/.local/bin/cordial apontando para o AppImage extraido." ;;
  deb)
    command -v apt >/dev/null || { echo "ERRO: --pkg deb requer Ubuntu/Debian (apt)."; exit 1; }
    sudo apt install -y ./cordial_*_arm64.deb ;;
  rpm)
    command -v dnf >/dev/null || { echo "ERRO: --pkg rpm requer Fedora switchroot (dnf)."; exit 1; }
    fed=$(rpm --eval '%{?fedora}' 2>/dev/null || true); [ -n "$fed" ] || fed=45
    f=""; for v in "$fed" 45 44; do cand="cordial-0.37.2-1.fc$v.aarch64.rpm"; [ -f "$cand" ] && { f="$cand"; break; }; done
    [ -n "$f" ] || { echo "ERRO: rpm aarch64 nao encontrado no kit."; exit 1; }
    sudo dnf install -y "./$f" ;;
  *) usage; exit 1 ;;
esac

echo "[4/4] Pronto. Proximos passos:"
cat <<'NEXT'
  cordial                     # inicia o launcher (AppImage: ~/.local/bin/cordial)
  • Primeira vez: "Download Roblox" no launcher (~2 GB de espaco).
  • Teste GLES p/ reabrir a issue #85 upstream: Settings -> Renderer -> OpenGL ES.
  • Evidencia de crash: cordial 2>&1 | tee ~/cordial.log ; depois 'coredumpctl info'.
NEXT

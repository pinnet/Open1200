#!/usr/bin/env bash
# Pico builds in Docker. Run from Linux or WSL2: bash tools/pico.sh <command> [project] [board]
#   image                    build the toolchain image (automatic on the first build)
#   build [project] [board]  compile projects/<project>, check it, copy the .uf2 to Firmware
#   test  [project]          run the project's own tests (no board needed)
#   clean [project]          empty projects/<project>/build
#   shell                    open a shell in the container
# Boards: cm (Waveshare RP2350-USB-CM, the default), pico, pico2
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
IMAGE="${PICO_IMAGE:-pico-toolchain}:latest"
cmd="${1:-help}"; P="${2:-hello}"; B="${3:-cm}"

# Debian's own docker if it answers, else Docker Desktop's docker.exe. PICO_DOCKER overrides.
pick_docker() {
  if [ -n "${PICO_DOCKER:-}" ]; then echo "$PICO_DOCKER"; return; fi
  if command -v docker >/dev/null 2>&1 && docker info >/dev/null 2>&1; then echo docker; return; fi
  if command -v docker.exe >/dev/null 2>&1 && docker.exe info >/dev/null 2>&1; then echo docker.exe; return; fi
  return 1
}
need_docker() {
  DOCKER=$(pick_docker) || { echo "pico.sh: Docker isn't answering. Start Docker Desktop and try again." >&2; exit 1; }
}
# docker.exe needs Windows paths.
hp() { case "$DOCKER" in *.exe) wslpath -w "$1" ;; *) printf '%s' "$1" ;; esac; }
image() { "$DOCKER" build -t "$IMAGE" "$(hp "$ROOT/docker")"; }
ensure_image() { "$DOCKER" image inspect "$IMAGE" >/dev/null 2>&1 || image; }
run() { "$DOCKER" run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp -v "$(hp "$ROOT"):/work" "$@"; }
check_project() {
  case "$P" in *[!A-Za-z0-9_-]*|'') echo "pico.sh: bad project name '$P'" >&2; exit 1 ;; esac
  [ -f "$ROOT/projects/$P/CMakeLists.txt" ] || { echo "pico.sh: no projects/$P/CMakeLists.txt" >&2; exit 1; }
}
check_board() {
  case "$B" in
    cm) BOARD=waveshare_rp2350_usb_cm ;;
    pico|pico2) BOARD="$B" ;;
    *) echo "pico.sh: unknown board '$B' (use cm, pico or pico2)" >&2; exit 1 ;;
  esac
}
build() {
  run -w "/work/projects/$P" "$IMAGE" sh -c "cmake -S . -B build/$B -G Ninja -DPICO_BOARD=$BOARD && cmake --build build/$B"
  local uf2="$ROOT/projects/$P/build/$B/$P.uf2" out="$ROOT/Firmware/$P-$B.uf2"
  # Every UF2 file starts with "UF2" and a newline.
  [ "$(od -An -tx1 -N4 "$uf2" | tr -d ' \n')" = 5546320a ] || { echo "pico.sh: $uf2 is not a UF2 file" >&2; exit 1; }
  mkdir -p "$ROOT/Firmware"; cp "$uf2" "$out"
  echo "Built: Firmware/$P-$B.uf2 ($(wc -c < "$out") bytes). Hold BOOT, plug the board in, copy the file to its drive."
}

case "$cmd" in
  image) need_docker; image ;;
  build) check_project; check_board; need_docker; ensure_image; build ;;
  test)  check_project; [ -f "$ROOT/projects/$P/test/run.sh" ] || { echo "pico.sh: $P has no tests" >&2; exit 1; }
         need_docker; ensure_image; run -w "/work/projects/$P" "$IMAGE" sh test/run.sh ;;
  clean) check_project; need_docker; ensure_image; run -w "/work/projects/$P" "$IMAGE" rm -rf build ;;
  shell) need_docker; ensure_image; run -it "$IMAGE" bash ;;
  *) sed -n '2,8p' "${BASH_SOURCE[0]}" ;;
esac

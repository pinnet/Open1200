#!/usr/bin/env bash
# Amiga builds in Docker. Run from Linux or WSL2: bash tools/amiga.sh <command> [project]
#   image            build the toolchain image (automatic on the first build)
#   build [project]  compile projects/<project>, check it, copy it to Shared (default: hello)
#   test  [project]  build, then run it in vamos, an AmigaOS command-line emulator
#   clean [project]  empty projects/<project>/build
#   shell            open a shell in the container
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
IMAGE="${AMIGA_IMAGE:-thea1200-toolchain}:latest"
cmd="${1:-help}"; P="${2:-hello}"

# Debian's own docker if it answers, else Docker Desktop's docker.exe. AMIGA_DOCKER overrides.
pick_docker() {
  if [ -n "${AMIGA_DOCKER:-}" ]; then echo "$AMIGA_DOCKER"; return; fi
  if command -v docker >/dev/null 2>&1 && docker info >/dev/null 2>&1; then echo docker; return; fi
  if command -v docker.exe >/dev/null 2>&1 && docker.exe info >/dev/null 2>&1; then echo docker.exe; return; fi
  return 1
}
need_docker() {
  DOCKER=$(pick_docker) || { echo "amiga.sh: Docker isn't answering. Start Docker Desktop and try again." >&2; exit 1; }
}
# docker.exe needs Windows paths.
hp() { case "$DOCKER" in *.exe) wslpath -w "$1" ;; *) printf '%s' "$1" ;; esac; }
image() { "$DOCKER" build --platform linux/amd64 -t "$IMAGE" "$(hp "$ROOT/docker")"; }
ensure_image() { "$DOCKER" image inspect "$IMAGE" >/dev/null 2>&1 || image; }
run() { "$DOCKER" run --rm --platform linux/amd64 --user "$(id -u):$(id -g)" -e HOME=/tmp -v "$(hp "$ROOT"):/work" "$@"; }
check_project() {
  case "$P" in *[!A-Za-z0-9_-]*|'') echo "amiga.sh: bad project name '$P'" >&2; exit 1 ;; esac
  [ -f "$ROOT/projects/$P/Makefile" ] || { echo "amiga.sh: no projects/$P/Makefile" >&2; exit 1; }
}
build() {
  run -w "/work/projects/$P" "$IMAGE" make
  local out="$ROOT/projects/$P/build/$P"
  # Every AmigaOS program starts with the hunk header 000003F3.
  [ "$(od -An -tx1 -N4 "$out" | tr -d ' \n')" = 000003f3 ] || { echo "amiga.sh: $out is not an AmigaOS program" >&2; exit 1; }
  mkdir -p "$ROOT/Shared"; cp "$out" "$ROOT/Shared/$P"
  echo "Built: Shared/$P ($(wc -c < "$out") bytes). In a Workbench Shell: Shared:$P"
}

case "$cmd" in
  image) need_docker; image ;;
  build) check_project; need_docker; ensure_image; build ;;
  test)  check_project; need_docker; ensure_image; build
         echo "== running in vamos"; run -w "/work/projects/$P/build" "$IMAGE" vamos -C 68020 "$P" ;;
  clean) check_project; need_docker; ensure_image; run -w "/work/projects/$P" "$IMAGE" make clean ;;
  shell) need_docker; ensure_image; run -it "$IMAGE" bash ;;
  *) sed -n '2,7p' "${BASH_SOURCE[0]}" ;;
esac

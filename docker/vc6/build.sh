#!/bin/bash
# Host wrapper: builds the VC6 Docker image (if needed) and runs the CMake build in it.
#   docker/vc6/build.sh [preset] [-- cmake --build arguments...]
# Presets: vc6 (Release), vc6-debug, vc6-internal (see CMakePresets.json).
# Output: build/<preset>/<Game>/Code/Run/RTS.exe
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
PRESET=${1:-vc6}
shift $(( $# > 0 ? 1 : 0 ))
[ "${1:-}" = "--" ] && shift

# NO_IMAGE_BUILD=1: use the cnc-vc6 image as it is (CI builds it with its own cache).
if [ "${NO_IMAGE_BUILD:-0}" != 1 ]; then
  docker build -q -t cnc-vc6 --build-arg UID="$(id -u)" --build-arg GID="$(id -g)" \
    "$ROOT/docker/vc6" >/dev/null
fi
docker run --rm ${DOCKER_RUN_ARGS:-} -v "$ROOT:/build/cnc" -e PRESET="$PRESET" -e RUN_TESTS="${RUN_TESTS:-0}" \
  cnc-vc6 "$@"

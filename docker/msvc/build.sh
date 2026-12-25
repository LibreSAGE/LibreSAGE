#!/bin/bash
# Host wrapper: builds the Visual Studio 2026 Docker image (if needed) and runs the CMake
# build in it.
#   docker/msvc/build.sh [preset] [-- cmake --build arguments...]
# Presets: msvc (Release), msvc-debug, msvc-internal (see CMakePresets.json).
# Output: build/<preset>/<Game>/Code/Run/RTS.exe
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
PRESET=${1:-msvc}
shift $(( $# > 0 ? 1 : 0 ))
[ "${1:-}" = "--" ] && shift

# NO_IMAGE_BUILD=1: use the cnc-msvc image as it is (CI builds it with its own cache).
if [ "${NO_IMAGE_BUILD:-0}" != 1 ]; then
  docker build -q -t cnc-msvc --build-arg UID="$(id -u)" --build-arg GID="$(id -g)" \
    "$ROOT/docker/msvc" >/dev/null
fi
docker run --rm ${DOCKER_RUN_ARGS:-} -v "$ROOT:/build/cnc" -e PRESET="$PRESET" -e RUN_TESTS="${RUN_TESTS:-0}" \
  cnc-msvc /bin/bash /build/cnc/docker/msvc/entrypoint.sh "$@"

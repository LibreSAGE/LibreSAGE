#!/bin/bash
# Host wrapper: builds the VC6 Docker image (if needed) and runs the CMake build in it.
#   docker/vc6/cmake-build.sh [preset] [-- cmake --build arguments...]
# Presets: vc6 (Release), vc6-debug, vc6-internal (see CMakePresets.json).
# Output: build/<preset>/<Game>/Code/Run/RTS.exe
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
PRESET=${1:-vc6}
shift $(( $# > 0 ? 1 : 0 ))
[ "${1:-}" = "--" ] && shift

docker build -q -t cnc-vc6 --build-arg UID="$(id -u)" --build-arg GID="$(id -g)" \
  "$ROOT/docker/vc6" >/dev/null
docker run --rm ${DOCKER_RUN_ARGS:-} -v "$ROOT:/build/cnc" -e PRESET="$PRESET" \
  --entrypoint /bin/bash cnc-vc6 /build/cnc/docker/vc6/cmake-entrypoint.sh "$@"

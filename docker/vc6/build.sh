#!/bin/bash
# Host wrapper: builds the VC6 Docker image (if needed) and runs the msdev build.
#   docker/vc6/build.sh [GeneralsMD|Generals] [Release|Debug|Internal|Profile] [-- cmd...]
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
GAME=${1:-GeneralsMD}
CONFIG=${2:-Release}
shift $(( $# > 2 ? 2 : $# ))
[ "${1:-}" = "--" ] && shift

docker build -q -t cnc-vc6 --build-arg UID="$(id -u)" --build-arg GID="$(id -g)" \
  "$ROOT/docker/vc6" >/dev/null
docker run --rm ${DOCKER_RUN_ARGS:-} -v "$ROOT:/build/cnc" \
  -e GAME="$GAME" -e CONFIG="$CONFIG" -e TARGET="${TARGET:-RTS}" -e MSDEV_ARGS="${MSDEV_ARGS:-}" \
  cnc-vc6 "$@"

#!/bin/bash
# Plays replays back with the VC6-built RTS.exe against a retail install and reports
# PASS / MISMATCH / ERROR / TIMEOUT / CRASH per replay (uses the -replayCheck flag).
#
#   docker/vc6/replay-check.sh <Generals|GeneralsMD> <retail install> <replay dir> [replay.rep ...]
#
# The retail install and the replay directory are mounted read-only. Maps that replays
# need beyond the retail ones are taken from <replay dir>/../Maps if present.
# Logs: build/replays/<Game>/. TIMEOUT (seconds per replay) and RESOLUTION can be set, and EXE
# (relative to the repository root) selects another build than the vc6 preset's, e.g. build/vc6-debug/GeneralsMD/Code/Run/RTS.exe.
# RUNTIME (a folder relative to the repository root) holds C runtime DLLs to use instead of
# Wine's, for builds of newer compilers, e.g. build/msvc/runtime (see docker/msvc).
# GENERALSDATA is a Generals 1.08 install for Zero Hour (default: ZH_Generals in the ZH install).
# RETRIES plays a failing replay again up to that many times. NO_IMAGE_BUILD=1 uses the cnc-vc6
# image as it is (CI builds it with its own cache).
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
GAME=${1:?game}; GAMEDATA="$(realpath "${2:?retail install}")"; REPLAYDIR="$(realpath "${3:?replay dir}")"
shift 3

EXE=${EXE:-build/vc6/$GAME/Code/Run/RTS.exe}
[ -f "$ROOT/$EXE" ] || { echo "$EXE not found, build it first: docker/vc6/build.sh" >&2; exit 1; }
MAPS=()
[ -d "$REPLAYDIR/../Maps" ] && MAPS=(-v "$(realpath "$REPLAYDIR/../Maps"):/replays/Maps:ro")
BASE=()
[ -n "${GENERALSDATA:-}" ] && BASE=(-v "$(realpath "$GENERALSDATA"):/generalsdata:ro" -e GENERALSDATA=/generalsdata)

if [ "${NO_IMAGE_BUILD:-0}" != 1 ]; then
  docker build -q -t cnc-vc6 --build-arg UID="$(id -u)" --build-arg GID="$(id -g)" "$ROOT/docker/vc6" >/dev/null
fi
docker run --rm -v "$ROOT:/build/cnc" -v "$GAMEDATA:/gamedata:ro" -v "$REPLAYDIR:/replays/Replays:ro" "${MAPS[@]}" "${BASE[@]}" \
  -e GAME="$GAME" -e EXE="$EXE" -e RUNTIME="${RUNTIME:-}" -e GAMEDATA=/gamedata -e REPLAYDIR=/replays/Replays \
  -e TIMEOUT="${TIMEOUT:-1800}" -e RESOLUTION="${RESOLUTION:-800x600}" -e RETRIES="${RETRIES:-0}" \
  --entrypoint /bin/bash cnc-vc6 /build/cnc/docker/vc6/replay-run.sh "$@"

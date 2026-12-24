#!/bin/bash
# Configures and builds the CMake project with VC6: the Linux CMake and Ninja run VC6's
# tools under Wine through the scripts in docker/vc6/bin (cmake/toolchains/vc6.cmake).
#
# Environment:
#   PRESET  configure/build preset from CMakePresets.json (default: vc6)
#   CMAKE_ARGS  extra configure arguments
# Arguments are passed on to "cmake --build" (e.g. --target z_rts).
set -euo pipefail

PRESET=${PRESET:-vc6}
SRC=/build/cnc

# The pinned dependency sources, handed to CMake with FETCHCONTENT_SOURCE_DIR_<NAME>.
bash "$SRC/deps/fetch-deps.sh" "$SRC" --clone-only
deps=()
while read -r name _; do
  case "$name" in ''|'#'*) continue ;; esac
  var=$(echo "$name" | tr 'a-z.-' 'A-Z__')
  deps+=("-DFETCHCONTENT_SOURCE_DIR_$var=$SRC/build/deps/$name")
done < "$SRC/deps/pins.txt"

# One wineserver for all the tool invocations.
wineserver -p
wine wineboot >/dev/null 2>&1

cd "$SRC"
# shellcheck disable=SC2086
cmake --preset "$PRESET" "${deps[@]}" ${CMAKE_ARGS:-}
cmake --build --preset "$PRESET" "$@"

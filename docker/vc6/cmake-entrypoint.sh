#!/bin/bash
# Configures and builds the CMake project with VC6, CMake and Ninja under Wine.
#
# Environment:
#   PRESET  configure/build preset from CMakePresets.json (default: vc6)
#   CMAKE_ARGS  extra configure arguments
# Arguments are passed on to "cmake --build" (e.g. --target z_rts).
set -euo pipefail

PRESET=${PRESET:-vc6}
SRC=/build/cnc
TOOLS=/build/tools
VS='Z:\build\tools\vs6'

# The pinned dependency sources, cloned with the Linux git: CMake's FetchContent would need
# git for Windows under Wine. They are handed to CMake with FETCHCONTENT_SOURCE_DIR_<NAME>.
bash "$SRC/deps/fetch-deps.sh" "$SRC" --clone-only
deps=()
while read -r name _; do
  case "$name" in ''|'#'*) continue ;; esac
  var=$(echo "$name" | tr 'a-z.-' 'A-Z__')
  deps+=("-DFETCHCONTENT_SOURCE_DIR_$var=Z:/build/cnc/build/deps/$name")
done < "$SRC/deps/pins.txt"

# VC6's own headers and libraries. Everything else comes from the CMake targets.
export INCLUDE="$VS\\VC98\\Include;$VS\\VC98\\MFC\\Include;$VS\\VC98\\ATL\\Include"
export LIB="$VS\\VC98\\Lib;$VS\\VC98\\MFC\\Lib"

cd "$SRC"
# shellcheck disable=SC2086
wine "$TOOLS/cmake/bin/cmake.exe" --preset "$PRESET" \
  -DCMAKE_MAKE_PROGRAM=Z:/build/tools/ninja.exe \
  -DCMAKE_C_COMPILER=Z:/build/tools/vs6/VC98/Bin/cl.exe \
  -DCMAKE_CXX_COMPILER=Z:/build/tools/vs6/VC98/Bin/cl.exe \
  "${deps[@]}" ${CMAKE_ARGS:-} 2>&1 | tr -d '\r'
wine "$TOOLS/cmake/bin/cmake.exe" --build --preset "$PRESET" "$@" 2>&1 | tr -d '\r'

#!/bin/bash
# Runs inside the cnc-msvc image: configures and builds a CMake preset with the native
# CMake and Ninja, which drive msvc-wine's cl/link/rc wrappers (on the PATH).
#   PRESET      CMake preset (default: msvc)
#   CMAKE_ARGS  extra configure arguments
# Arguments are passed to "cmake --build".
set -euo pipefail
SRC=/build/cnc
PRESET=${PRESET:-msvc}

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
# The PDB server for cl /Zi, started here: spawned by cl, it would inherit the output
# pipe of the msvc-wine wrapper, which then never finishes.
wine /build/tools/msvc/vc/tools/msvc/*/bin/Hostx86/x86/mspdbsrv.exe -start -spawn -shutdowntime -1 \
  </dev/null >/dev/null 2>&1 &

cd "$SRC"
# Microsoft's C/C++ runtime DLLs of this toolset, for running the game under Wine
# (docker/vc6/replay-check.sh with RUNTIME=build/<preset>/runtime).
mkdir -p "build/$PRESET/runtime"
cp /build/tools/msvc/VC/Redist/MSVC/*/x86/Microsoft.VC*.CRT/{vcruntime140,msvcp140}.dll \
  "/build/tools/msvc/Windows Kits/10/Redist/"*/ucrt/DLLs/x86/ucrtbase.dll "build/$PRESET/runtime/"
# shellcheck disable=SC2086
# Windows tools the build runs (shdpp, nvasm) go through Wine; lib.sh archives through a
# response file.
cmake --preset "$PRESET" -DCMAKE_CROSSCOMPILING_EMULATOR=wine \
  -DCMAKE_AR="$SRC/docker/msvc/lib.sh" "${deps[@]}" ${CMAKE_ARGS:-}
cmake --build --preset "$PRESET" "$@"

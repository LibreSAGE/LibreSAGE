#!/bin/bash
# Runs inside the cnc-msvc image: configures and builds a CMake preset with the native
# CMake and Ninja, which drive msvc-wine's cl/link/rc wrappers (on the PATH, see
# cmake/toolchains/msvc-wine.cmake); vcpkg builds the dependencies with them (triplet
# x86-windows-msvcwine).
#   PRESET      CMake preset (default: msvc)
#   CMAKE_ARGS  extra configure arguments
#   VCPKG_OVERLAY_PORTS  ports that replace those of the registries (vcpkg's own variable)
#   RUN_TESTS   1: run the unit tests (ctest, under Wine) after the build
# Arguments are passed to "cmake --build".
set -euo pipefail
SRC=/build/cnc
PRESET=${PRESET:-msvc}

# vcpkg's binary cache, downloads and registry clones, kept in the repository's build
# folder between containers.
export VCPKG_DEFAULT_BINARY_CACHE=$SRC/build/vcpkg-cache/archives
export VCPKG_DOWNLOADS=$SRC/build/vcpkg-cache/downloads
export X_VCPKG_REGISTRIES_CACHE=$SRC/build/vcpkg-cache/registries
mkdir -p "$VCPKG_DEFAULT_BINARY_CACHE" "$VCPKG_DOWNLOADS" "$X_VCPKG_REGISTRIES_CACHE"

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
# The debug runtime, which Wine does not have, for the Debug configuration.
cp /build/tools/msvc/VC/Redist/MSVC/*/debug_nonredist/x86/Microsoft.VC*.DebugCRT/{vcruntime140d,msvcp140d}.dll \
  "/build/tools/msvc/Windows Kits/10/bin/"*/x86/ucrt/ucrtbased.dll "build/$PRESET/runtime/"
# The MFC DLLs, which Wine does not have either, are copied next to the tools that use MFC
# as a DLL (rts_target_mfc).
MFC_DIRS=$(printf '%s;' /build/tools/msvc/VC/Redist/MSVC/*/x86/Microsoft.VC*.MFC \
  /build/tools/msvc/VC/Redist/MSVC/*/debug_nonredist/x86/Microsoft.VC*.DebugMFC)
# shellcheck disable=SC2086
cmake --preset "$PRESET" "-DRTS_MFC_RUNTIME_DIRS=${MFC_DIRS%;}" ${CMAKE_ARGS:-}
cmake --build --preset "$PRESET" "$@"
if [ "${RUN_TESTS:-0}" = 1 ]; then
  WINEPATH="Z:$SRC/build/$PRESET/runtime" ctest --preset "$PRESET"
fi

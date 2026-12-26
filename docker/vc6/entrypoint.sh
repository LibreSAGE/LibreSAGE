#!/bin/bash
# Configures and builds the CMake project with VC6: the Linux CMake and Ninja run VC6's
# tools under Wine through the scripts in docker/vc6/bin (cmake/toolchains/vc6.cmake), and
# vcpkg builds the dependencies with them (triplet x86-windows-vc6).
#
# Environment:
#   PRESET  configure/build preset from CMakePresets.json (default: vc6)
#   CMAKE_ARGS  extra configure arguments
#   VCPKG_OVERLAY_PORTS  ports that replace those of the registries (vcpkg's own variable)
# Arguments are passed on to "cmake --build" (e.g. --target z_rts).
set -euo pipefail

PRESET=${PRESET:-vc6}
SRC=/build/cnc

# vcpkg's binary cache, downloads and registry clones, kept in the repository's build
# folder between containers.
export VCPKG_DEFAULT_BINARY_CACHE=$SRC/build/vcpkg-cache/archives
export VCPKG_DOWNLOADS=$SRC/build/vcpkg-cache/downloads
export X_VCPKG_REGISTRIES_CACHE=$SRC/build/vcpkg-cache/registries
mkdir -p "$VCPKG_DEFAULT_BINARY_CACHE" "$VCPKG_DOWNLOADS" "$X_VCPKG_REGISTRIES_CACHE"

# One wineserver for all the tool invocations.
wineserver -p
if ! wine wineboot >/tmp/wineboot.log 2>&1; then
  echo "entrypoint: Wine does not start:" >&2; cat /tmp/wineboot.log >&2; exit 1
fi

cd "$SRC"
# mfc42.dll, which Wine does not have, is copied next to the tools that use MFC as a DLL
# (rts_target_mfc). The redistributable has no debug MFC (mfc42d.dll).
# shellcheck disable=SC2086
cmake --preset "$PRESET" -DRTS_MFC_RUNTIME_DIRS=/build/tools/vc6redist ${CMAKE_ARGS:-}
cmake --build --preset "$PRESET" "$@"

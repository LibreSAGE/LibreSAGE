#!/bin/bash
# Fetches the third-party SDKs that EA could not ship (see README.md "Dependencies")
# from TheSuperHackers' replacement repositories, pinned by commit, and places them
# where the original VC6 project files (*.dsp) expect them.
#
# Usage: fetch-deps.sh <repo-root>
#
# Layout produced:
#   build/deps/<name>                                        pristine clones (shared by both games)
#   <Game>/Code/Libraries/Source/Compression/ZLib            zlib 1.1.4 sources
#   <Game>/Code/Libraries/Source/Compression/LZHCompress/... LZH-Light 1.0
#   <Game>/Code/Libraries/Source/GameSpy/{GameSpy,src}       GameSpy SDK + .dsp files
# All in-tree destinations are covered by EA's own .gitignore placeholders.
set -euo pipefail

ROOT="$(cd "${1:-.}" && pwd)"
DEPS="$ROOT/build/deps"
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
mkdir -p "$DEPS"

# name  repository  commit
PINS=(
  "min-dx8-sdk    https://github.com/TheSuperHackers/min-dx8-sdk.git    7bddff8c01f5fb931c3cb73d4aa8e66d303d97bc"
  "stlport-4.5.3  https://github.com/TheSuperHackers/stlport-4.5.3.git  501824065f5b1eab77ca7f53ed3a227acf965eb1"
  "zlib-1.1.4     https://github.com/TheSuperHackers/zlib-1.1.4.git     ac753eee3990a2f592bd4807ff0b30ff572c2104"
  "lzhl-1.0       https://github.com/TheSuperHackers/lzhl-1.0.git       dfd96e2ca64adaddb35dd4ebadd6add7d5586783"
  "GamespySDK     https://github.com/TheSuperHackers/GamespySDK.git     b1b77d8f1f30d289b4b4910d305a377f706a0bf7"
  "miles-sdk-stub https://github.com/TheSuperHackers/miles-sdk-stub.git 6e32700d7ba4b4713a03bf1f5ffc3b0ac8d17264"
  "bink-sdk-stub  https://github.com/TheSuperHackers/bink-sdk-stub.git  f661603abeb4edace21a8a89ddd23587b76f0fc6"
)

fetch() {
  local name=$1 url=$2 sha=$3 dir="$DEPS/$1"
  if [ "$(git -C "$dir" rev-parse HEAD 2>/dev/null)" = "$sha" ]; then
    return
  fi
  echo "fetch-deps: $name @ ${sha:0:12}"
  rm -rf "$dir"
  git init -q "$dir"
  git -C "$dir" fetch -q --depth 1 "$url" "$sha"
  git -C "$dir" -c advice.detachedHead=false checkout -q FETCH_HEAD
}

for pin in "${PINS[@]}"; do
  # shellcheck disable=SC2086
  fetch $pin
done

# Copy the files of $1 (without .git) into $2.
sync_dir() {
  mkdir -p "$2"
  tar -C "$1" --exclude=.git -cf - . | tar -C "$2" -xf -
}

for GAME in GeneralsMD Generals; do
  CODE="$ROOT/$GAME/Code"
  COMP="$CODE/Libraries/Source/Compression"

  # zlib 1.1.4: Compression.dsp compiles ZLib\*.c directly.
  cp -u "$DEPS"/zlib-1.1.4/*.[ch] "$COMP/ZLib/"

  # LZH-Light: headers in CompLibHeader (used by NoxCompress.cpp); the library sources
  # include their private headers from their own directory, so they get a copy too.
  cp -u "$DEPS"/lzhl-1.0/*.cpp "$DEPS"/lzhl-1.0/*.tbl "$DEPS"/lzhl-1.0/*.h "$COMP/LZHCompress/CompLibSource/"
  cp -u "$DEPS"/lzhl-1.0/*.h "$COMP/LZHCompress/CompLibHeader/"

  # BYTEmark (Benchmark.lib): sources not released. Provide a stub under the file names
  # Benchmark.dsp compiles. Generals lacks the .dsp too, so it gets Zero Hour's.
  BENCH="$CODE/Libraries/Source/Benchmark"
  [ -f "$BENCH/Benchmark.dsp" ] || cp "$ROOT/GeneralsMD/Code/Libraries/Source/Benchmark/Benchmark.dsp" \
                                      "$ROOT/GeneralsMD/Code/Libraries/Source/Benchmark/benchmark.h" "$BENCH/"
  cp -u "$HERE/benchmark/nbench0.c" "$BENCH/"
  for f in emfloat.c misc.c nbench1.c sysspec.c; do
    [ -f "$BENCH/$f" ] || echo "/* BYTEmark not released; see nbench0.c */" > "$BENCH/$f"
  done

  # GameSpy: headers where EA's code includes them from ("GameSpy/peer/peer.h"),
  # sources under src/, and the EA-named .dsp projects next to the headers.
  # See gamespy/gen_gamespy_dsp.py.
  GS="$CODE/Libraries/Source/GameSpy"
  sync_dir "$DEPS/GamespySDK/include/gamespy" "$GS/GameSpy"
  sync_dir "$DEPS/GamespySDK/src" "$GS/src"
  sync_dir "$HERE/gamespy/dsp" "$GS/GameSpy"
done

# Generals' RTS.RC embeds Install_Final.bmp (the splash screen), which was not released.
# WinMain.cpp loads the splash from the install directory at run time, never from the
# resource, so a 1x1 placeholder is enough for rc.exe.
SPLASH="$ROOT/Generals/Code/Main/Install_Final.bmp"
if [ ! -f "$SPLASH" ]; then
  # BITMAPFILEHEADER + BITMAPINFOHEADER, 1x1 24bpp, one black pixel (row padded to 4 bytes)
  printf 'BM\x3a\0\0\0\0\0\0\0\x36\0\0\0\x28\0\0\0\x01\0\0\0\x01\0\0\0\x01\0\x18\0\0\0\0\0\x04\0\0\0\x13\x0b\0\0\x13\x0b\0\0\0\0\0\0\0\0\0\0\0\0\0\0' > "$SPLASH"
fi

echo "fetch-deps: done"

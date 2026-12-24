#!/bin/bash
# Fetches the third-party SDKs that EA could not ship (see README.md "Dependencies")
# from TheSuperHackers' replacement repositories, pinned by commit, and places them
# where the original VC6 project files (*.dsp) expect them.
#
# Usage: fetch-deps.sh <repo-root> [--clone-only]
#   --clone-only  only the clones in build/deps (what the CMake build uses)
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

# Pins (name, repository, commit) are shared with the CMake build.
while read -r name url sha; do
  case "$name" in ''|'#'*) continue ;; esac
  fetch "$name" "$url" "$sha"
done < "$HERE/pins.txt"

if [ "${2:-}" = "--clone-only" ]; then
  exit 0
fi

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
# resource, so a 1x1 placeholder (resources/placeholders/Install_Final.bmp) is enough for rc.exe.
cp -n "$ROOT/resources/placeholders/Install_Final.bmp" "$ROOT/Generals/Code/Main/"

echo "fetch-deps: done"

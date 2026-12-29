#!/bin/bash
# Plays replays with the Linux build and compares the CRCs of the game logic with those of an
# earlier build: a quick check that a change did not alter the simulation. It says nothing about
# the retail games: the Linux build goes out of sync with their replays at the first CRC. That
# check is docker/vc6/replay-check.sh.
#
#   scripts/replay-crc.sh --save <Generals|GeneralsMD> <install> <replay dir> [replay.rep ...]
#   scripts/replay-crc.sh        <Generals|GeneralsMD> <install> <replay dir> [replay.rep ...]
#
# --save keeps the CRCs as the reference, without it they are compared with the reference.
# Verdicts: SAVED, SAME, DIFFERENT (with the first frame), NEW (no reference), ERROR, TIMEOUT.
# GENERALSDATA is the Generals install for Zero Hour (default: ZH_Generals in the ZH install).
# JOBS replays run at once (default 10), TIMEOUT is in seconds per replay (default 600), EXE is
# another executable. The reference and the logs are in build/replay-crc/<Game>. The game runs in
# Xvfb with a HOME of its own, the settings of the user are not touched.
set -uo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SAVE=0; [ "${1:-}" = --save ] && { SAVE=1; shift; }
GAME=${1:?game}; DATA="$(realpath "${2:?install}")"; REPLAYS="$(realpath "${3:?replay dir}")"; shift 3
EXE="$(realpath "${EXE:-$ROOT/build/linux-x64/$GAME/Code/Run/RTS_SDL3}")" || exit 1
BASE="${GENERALSDATA:-$DATA/ZH_Generals}"
TIMEOUT=${TIMEOUT:-600}
OUT="$ROOT/build/replay-crc/$GAME"; mkdir -p "$OUT"
TMP="$(mktemp -d)"; trap 'rm -rf "$TMP"' EXIT
export SAVE GAME DATA REPLAYS EXE BASE TIMEOUT OUT TMP

play() {
  local rep=$1 name=${1%.rep} dir user args rc start secs verdict xvfb
  dir="$(mktemp -d "$TMP/XXXXXX")"
  user="$dir/home/Command and Conquer Generals$([ "$GAME" = GeneralsMD ] && echo ' Zero Hour') Data"
  mkdir -p "$dir/data" "$user/Replays" "$user/Maps"
  ln -s "$DATA"/* "$dir/data/"
  cp "$REPLAYS/$rep" "$user/Replays/"
  [ -d "$REPLAYS/../Maps" ] && cp -r "$REPLAYS/../Maps/." "$user/Maps/"
  # without a saved detail level the game measures the CPU first, see docker/vc6/replay-run.sh
  printf 'IdealStaticGameLOD = High\r\nStaticGameLOD = High\r\n' > "$user/Options.ini"
  args=(-win -xres 800 -yres 600 -dir "$dir/data")
  [ "$GAME" = GeneralsMD ] && args+=(-basedir "$BASE")
  # Xvfb takes the first free display itself: xvfb-run -a can give two replays the same one
  Xvfb -displayfd 3 -screen 0 800x600x24 -nolisten tcp 3> "$dir/display" 2> /dev/null &
  xvfb=$!
  for _ in {1..100}; do [ -s "$dir/display" ] && break; sleep 0.1; done
  start=$(date +%s)
  (cd "$dir/data" && env -u WAYLAND_DISPLAY -u XDG_DATA_HOME -u XDG_CONFIG_HOME -u XDG_CACHE_HOME \
     HOME="$dir/home" DISPLAY=":$(cat "$dir/display")" SDL_VIDEO_DRIVER=x11 SDL_AUDIO_DRIVER=dummy \
     timeout --kill-after=10 "$TIMEOUT" "$EXE" "${args[@]}" -replayContinue "$rep") > "$OUT/$name.log" 2>&1
  rc=$?; secs=$(($(date +%s) - start))
  kill "$xvfb"; wait "$xvfb" 2> /dev/null
  # the CRCs and the frame of the end
  grep -aoE '^REPLAYCRC: .*|(end of replay|game over) at frame [0-9]+' "$OUT/$name.log" > "$dir/crc"
  case $rc in
    0|1) if ! grep -qa '^REPLAYCHECK:' "$OUT/$name.log"; then verdict=ERROR
         elif [ "$SAVE" = 1 ]; then cp "$dir/crc" "$OUT/$name.ref"; verdict=SAVED
         elif [ ! -f "$OUT/$name.ref" ]; then verdict=NEW
         elif cmp -s "$dir/crc" "$OUT/$name.ref"; then verdict=SAME
         else verdict="DIFFERENT from: $(diff "$OUT/$name.ref" "$dir/crc" | sed -n 's/^[<>] //p' | head -1)"; fi ;;
    124|137) verdict=TIMEOUT ;;
    *) verdict="ERROR (exit code $rc)" ;;
  esac
  printf '%4ss  %s  %s\n' "$secs" "$rep" "$verdict"
  rm -rf "$dir"
  case $verdict in SAVED|SAME) return 0 ;; *) return 1 ;; esac
}
export -f play
if [ $# -eq 0 ]; then mapfile -t list < <(cd "$REPLAYS" && ls -1S -- *.rep); set -- "${list[@]}"; fi
printf '%s\0' "$@" | xargs -0 -n1 -P "${JOBS:-10}" bash -c 'play "$1"' _

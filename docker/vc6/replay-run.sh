#!/bin/bash
# Runs inside the cnc-vc6 image (see replay-check.sh): plays replays back with the
# freshly built RTS.exe against retail game data and reports pass/mismatch per replay.
#
# Environment (set by replay-check.sh):
#   GAME         GeneralsMD | Generals
#   GAMEDATA     read-only retail install (mounted)
#   REPLAYDIR    directory with *.rep files (and optionally ../Maps)
#   TIMEOUT      seconds per replay (default 1800)
#   RESOLUTION   game window size (default 800x600)
#   GENERALSDATA Generals install for Zero Hour (default: $GAMEDATA/ZH_Generals)
#   RETRIES      how often a failing replay is played again (default 0)
# Arguments: replay file names inside REPLAYDIR (default: all *.rep).
set -uo pipefail

GAME=${GAME:?}
GAMEDATA=${GAMEDATA:?}
REPLAYDIR=${REPLAYDIR:?}
TIMEOUT=${TIMEOUT:-1800}
RESOLUTION=${RESOLUTION:-800x600}
RETRIES=${RETRIES:-0}
SRC=/build/cnc
OUT="$SRC/build/replays/$GAME"
mkdir -p "$OUT"

if [ "$GAME" = GeneralsMD ]; then
  USERDIR_NAME="Command and Conquer Generals Zero Hour Data"
  BASEDATA="${GENERALSDATA:-$GAMEDATA/ZH_Generals}"   # Zero Hour also loads the base game's .big files
else
  USERDIR_NAME="Command and Conquer Generals Data"
  BASEDATA="$GAMEDATA"
fi

# --- game folder: retail data (symlinked, read-only) + our RTS.exe ----------------------
RUNDIR=/build/tmp/game
rm -rf "$RUNDIR" && mkdir -p "$RUNDIR"
for f in "$GAMEDATA"/*; do ln -s "$f" "$RUNDIR/"; done
cp "$SRC/${EXE:-build/vc6/$GAME/Code/Run/RTS.exe}" "$RUNDIR/RTS.exe"

# --- C runtime: Microsoft's msvcrt.dll instead of Wine's -------------------------------
# Wine's msvcrt computes acos/asin/pow/fmod slightly differently from Microsoft's, and the
# game logic is sensitive to the last bit: replays then go out of sync after a few minutes.
# The prefix belongs to this container only, so the compiler environment is not affected.
cp /build/tools/vc6redist/msvcrt.dll "$WINEPREFIX/drive_c/windows/syswow64/msvcrt.dll"
# winedbg is disabled so that a crash ends the run at once instead of waiting for the timeout.
export WINEDLLOVERRIDES="msvcrt=n,b;winedbg.exe=d${WINEDLLOVERRIDES:+;$WINEDLLOVERRIDES}"
# Builds of newer compilers bring their runtime DLLs (RUNTIME), for the same reason.
if [ -n "${RUNTIME:-}" ]; then
  cp "$SRC/$RUNTIME"/*.dll "$RUNDIR/"
  for dll in "$SRC/$RUNTIME"/*.dll; do
    name=$(basename "${dll%.*}"); WINEDLLOVERRIDES="$WINEDLLOVERRIDES;$name=n,b"
  done
fi

# --- sound: an ALSA null device ----------------------------------------------------------
# Without a sound device the game turns audio off. Scripted sounds then skip the calls to
# the logic random generator they make otherwise, and replays go out of sync.
printf 'pcm.!default { type null }\nctl.!default { type hw card 0 }\n' > "$HOME/.asoundrc"

# --- registry: what the installer would have written -----------------------------------
win() { echo "Z:${1//\//\\}"; }
regadd() { wine reg add "$1" /v "$2" /t REG_SZ /d "$3" /f /reg:32 >/dev/null 2>&1; }
regadd 'HKLM\SOFTWARE\Electronic Arts\EA Games\Generals' InstallPath "$(win "$BASEDATA")\\"
regadd 'HKLM\SOFTWARE\Electronic Arts\EA Games\Generals' Language english
regadd 'HKLM\SOFTWARE\Electronic Arts\EA Games\Command and Conquer Generals Zero Hour' InstallPath "$(win "$GAMEDATA")\\"
regadd 'HKLM\SOFTWARE\Electronic Arts\EA Games\Command and Conquer Generals Zero Hour' Language english
# Run Direct3D on the game's own thread. With Wine's command-stream thread (csmt) some
# replays went out of sync at random frames (1 of 6 runs passed); without it 9 of 9 passed.
wine reg add 'HKCU\Software\Wine\Direct3D' /v csmt /t REG_DWORD /d 0 /f >/dev/null 2>&1

# --- user data folder: replays + custom maps ---------------------------------------------
DOCS="$(winepath -u "$(wine cmd /c 'echo %USERPROFILE%' 2>/dev/null | tr -d '\r')")/Documents"
USERDIR="$DOCS/$USERDIR_NAME"
rm -rf "$USERDIR" && mkdir -p "$USERDIR/Replays" "$USERDIR/Maps"
cp "$REPLAYDIR"/*.rep "$USERDIR/Replays/" 2>/dev/null
if [ -d "$REPLAYDIR/../Maps" ]; then cp -r "$REPLAYDIR/../Maps/." "$USERDIR/Maps/"; fi
# Without a saved detail level the game measures the CPU for about 30 seconds on every start.
# High is what that gives on a current PC.
printf 'IdealStaticGameLOD = High\r\nStaticGameLOD = High\r\n' > "$USERDIR/Options.ini"
wineserver -w

# --- run ----------------------------------------------------------------------------------
if [ $# -gt 0 ]; then REPLAYS=("$@"); else
  mapfile -t REPLAYS < <(cd "$REPLAYDIR" && ls -1 *.rep)
fi
XRES=${RESOLUTION%x*}; YRES=${RESOLUTION#*x}
pass=0; fail=0   # a failing replay does not stop the run: every replay gets a verdict
SUMMARY="$OUT/summary.txt"; : > "$SUMMARY"
play() {   # play() <replay> <log>: sets status and line
  local start rc
  start=$(date +%s)
  (cd "$RUNDIR" && timeout --kill-after=30 "$TIMEOUT" \
     xvfb-run -a -s "-screen 0 ${XRES}x${YRES}x24" \
     wine RTS.exe -win -xres "$XRES" -yres "$YRES" -replayCheck "$1") > "$2" 2>&1
  rc=$?
  wineserver -k 2>/dev/null; wineserver -w
  secs=$(( $(date +%s) - start ))
  # The game prints its verdict ("REPLAYCHECK: ...") and exits with 0 (OK), 1 (MISMATCH) or 2 (ERROR).
  line=$(grep -a -m1 'REPLAYCHECK:' "$2" | tr -d '\r' | sed 's/^.*REPLAYCHECK: //')
  case "$rc:$line" in
    0:OK*)          status=PASS ;;
    1:MISMATCH*)    status=MISMATCH ;;
    2:ERROR*)       status=ERROR ;;
    124:*|137:*)    status=TIMEOUT ;;
    *)              status="CRASH(rc=$rc)" ;;
  esac
}
for rep in "${REPLAYS[@]}"; do
  log="$OUT/${rep%.rep}.log"
  play "$rep" "$log"
  try=0
  while [ "$status" != PASS ] && [ "$try" -lt "$RETRIES" ]; do
    try=$((try + 1))
    printf '%-9s %5ss  %s  %s (playing it again)\n' "$status" "$secs" "$rep" "$line" | tee -a "$SUMMARY"
    mv "$log" "${log%.log}.try$try.log"
    play "$rep" "$log"
  done
  [ "$status" = PASS ] && pass=$((pass + 1)) || fail=$((fail + 1))
  printf '%-9s %5ss  %s  %s\n' "$status" "$secs" "$rep" "$line" | tee -a "$SUMMARY"
done
echo "replay-check: $GAME: $pass passed, $fail failed" | tee -a "$SUMMARY"
[ "$fail" -eq 0 ]

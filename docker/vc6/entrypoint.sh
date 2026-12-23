#!/bin/bash
# Builds the original EA VC6 workspace (RTS.dsw) with msdev under Wine.
#
# Environment:
#   GAME    GeneralsMD (default) | Generals
#   CONFIG  Release (default) | Debug | Internal | Profile
#   TARGET  msdev project to build (default: RTS)
#   MSDEV_ARGS  extra msdev arguments, e.g. /REBUILD or /CLEAN
# Any arguments are run as a command inside the prepared environment instead
# (e.g. "bash" for an interactive shell).
set -euo pipefail

GAME=${GAME:-GeneralsMD}
CONFIG=${CONFIG:-Release}
TARGET=${TARGET:-RTS}
MSDEV_ARGS=${MSDEV_ARGS:-}

SRC=/build/cnc
DEPSRC="$SRC/deps"
DEPS="$SRC/build/deps"
STUBS="$SRC/build/msdev/stubs"
CODE="$SRC/$GAME/Code"

win() { echo "Z:${1//\//\\}"; }   # /a/b -> Z:\a\b
VS=/build/tools/vs6/VC98

# --- third-party SDK replacements -------------------------------------------------
bash "$DEPSRC/fetch-deps.sh" "$SRC"

# Windows-side search paths, as EA had them configured globally in the VC6 IDE.
# STLport and the DirectX SDK must come before VC6's own (older) headers. Common/Compat
# is ours: the CMake build adds it through rts_config.
export INCLUDE="$(win "$DEPS/stlport-4.5.3");$(win "$DEPS/min-dx8-sdk");$(win "$DEPS/min-dx8-sdk/extra");\
$(win "$VS/Include");$(win "$VS/MFC/Include");$(win "$VS/ATL/Include");\
$(win "$DEPS/miles-sdk-stub");$(win "$DEPS/miles-sdk-stub/mss");$(win "$DEPS/bink-sdk-stub");\
$(win "$CODE/Libraries/Source/GameSpy/GameSpy");$(win "$CODE/Libraries/Source/GameSpy/src/stdint");\
$(win "$DEPSRC/safedisc");$(win "$DEPSRC/dbghelp");$(win "$SRC/Common/Compat")"
export LIB="$(win "$DEPS/min-dx8-sdk");$(win "$VS/Lib");$(win "$VS/MFC/Lib");$(win "$STUBS")"

# --- stub libraries (built once) --------------------------------------------------
mkdir -p "$STUBS"
if [ ! -f "$STUBS/mss32.lib" ] || [ ! -f "$STUBS/binkw32.lib" ]; then
  echo "entrypoint: building stub libraries"
  (
    cd "$STUBS"
    # Miles Sound System: mss32.dll + import lib, with MSS_auto_cleanup() folded in.
    wine cl.exe /nologo /O2 /MD /LD /DBUILD_STUBS "$(win "$DEPS/miles-sdk-stub/miles.c")" \
      /Femss32.dll /link /IMPLIB:mss32_imp.lib
    wine cl.exe /nologo /O2 /MD /c "$(win "$DEPS/miles-sdk-stub/cleanup.c")" /Fomss_cleanup.obj
    wine lib.exe /nologo /OUT:mss32.lib mss32_imp.lib mss_cleanup.obj
    # Bink video: binkw32.dll + import lib.
    wine cl.exe /nologo /O2 /MD /LD /DBINKDLL "$(win "$DEPS/bink-sdk-stub/bink.c")" /Febinkw32.dll
    rm -f *.exp *.obj
  ) 2>&1 | grep -v -e '^Creating library' -e '^\s*$' || true
fi
# Dbghelp.lib: StackDump.cpp links dbghelp.dll's Sym*/StackWalk API directly
# ("#pragma comment(linker, /defaultlib:Dbghelp.lib)"), but VC6 only has imagehlp.lib.
# Build an import library for dbghelp.dll (Microsoft KB131313 technique): __stdcall stubs
# with the argument sizes from imagehlp.lib, then "lib /DEF" with the undecorated names,
# so callers bind to _Name@N while the DLL is imported by its plain export name.
if [ ! -f "$STUBS/Dbghelp.lib" ]; then
  echo "entrypoint: building Dbghelp.lib"
  (
    cd "$STUBS"
    wine dumpbin.exe /nologo /linkermember:1 "$(win "$VS/Lib/IMAGEHLP.LIB")" 2>/dev/null | tr -d '\r' \
      | grep -oE '__imp__[A-Za-z0-9_]+@[0-9]+' | sed 's/^__imp__//' | sort -u \
      | grep -E '^(Sym|StackWalk|UnDecorateSymbolName|ImagehlpApiVersion|ImageNtHeader|ImageDirectoryEntryToData|ImageRvaTo|EnumerateLoadedModules|SearchTreeForFile|FindDebugInfoFile|FindExecutableImage|MakeSureDirectoryPathExists|GetTimestampForLoadedLibrary)' \
      > dbghelp.syms
    {
      echo "/* generated: __stdcall stubs giving the decorated names for Dbghelp.lib */"
      while IFS=@ read -r name bytes; do
        args=""
        for ((i = 0; i < bytes / 4; ++i)); do args+="${args:+,}int a$i"; done
        echo "void __stdcall $name(${args:-void}) {}"
      done < dbghelp.syms
    } > dbghelp_stubs.c
    { echo "LIBRARY dbghelp.dll"; echo "EXPORTS"; sed 's/@.*//; s/^/  /' dbghelp.syms; } > dbghelp.def
    wine cl.exe /nologo /c /Zl dbghelp_stubs.c >/dev/null
    wine lib.exe /nologo /MACHINE:IX86 /DEF:dbghelp.def dbghelp_stubs.obj /OUT:Dbghelp.lib 2>/dev/null \
      | grep -v '^\s*Creating library' || true
    rm -f Dbghelp.exp dbghelp_stubs.obj
  )
fi
for f in mss32.lib binkw32.lib Dbghelp.lib; do
  [ -f "$STUBS/$f" ] || { echo "entrypoint: failed to build $f" >&2; exit 1; }
done

# NVASM replacement (deps/nvasm/nvasm.c), placed where GameEngineDevice.dsp runs it from.
if [ ! -f "$STUBS/nvasm.exe" ] || [ "$DEPSRC/nvasm/nvasm.c" -nt "$STUBS/nvasm.exe" ]; then
  echo "entrypoint: building nvasm.exe"
  (cd "$STUBS" && wine cl.exe /nologo /O2 /MD /TP "$(win "$DEPSRC/nvasm/nvasm.c")" /Fenvasm.exe /link d3dx8.lib d3d8.lib gdi32.lib user32.lib advapi32.lib) \
    | grep -v -e '^nvasm.c' || true
  [ -f "$STUBS/nvasm.exe" ] || { echo "entrypoint: failed to build nvasm.exe" >&2; exit 1; }
fi
mkdir -p "$CODE/Tools/NVASM" "$SRC/$GAME/Run/Shaders"
cp -u "$STUBS/nvasm.exe" "$CODE/Tools/NVASM/nvasm.exe"

if [ $# -gt 0 ]; then
  exec "$@"
fi

# --- build ------------------------------------------------------------------------
mkdir -p "$SRC/build/msdev"
LOG="$SRC/build/msdev/$GAME-$TARGET-$CONFIG.log"
rm -f "$LOG"
echo "entrypoint: msdev RTS.dsw /MAKE \"$TARGET - Win32 $CONFIG\" $MSDEV_ARGS"
cd "$CODE"
# msdev.exe creates a (hidden) main window even in /MAKE mode, so it needs an X server.
# A wineserver left over from the cl.exe runs above has no display; let it exit first.
wineserver -w
# msdev's /OUT log is unreliable under Wine; msdev.com mirrors the build output on stdout.
set +e
xvfb-run -a wine msdev.com RTS.dsw /MAKE "$TARGET - Win32 $CONFIG" $MSDEV_ARGS /USEENV 2>/dev/null \
  | tr -d '\r' | tee "$LOG"
set -e
wineserver -w
# msdev's exit status is not reliable under Wine; judge by the summary line.
grep -qE -- '- 0 error\(s\)' "$LOG" || { echo "entrypoint: build FAILED" >&2; exit 1; }
echo "entrypoint: build OK"

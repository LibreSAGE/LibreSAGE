#!/bin/bash
# Runs a tool of Visual C++ 6.0 under Wine for a build driven from Linux (CMake and Ninja
# on the host, see cmake/toolchains/vc6.cmake):
#   wine-vc6.sh [--rsp] <tool.exe> <arguments>
#
# - Absolute Linux paths in the arguments become Z: paths with backslashes, as Windows
#   CMake wrote them: VC6 would read /build/... as an option, and the paths end up in the
#   programs (__FILE__, the PDB name).
# - --rsp passes the arguments in a response file. Ninja on Linux puts them on the command
#   line, and the link of a large program or library exceeds the 32K limit of Windows.
# - INCLUDE and LIB name VC6's own headers and libraries, as its environment did.
# - The output loses its CRs, and the file names of diagnostics become Linux paths.
set -uo pipefail

vs=${VC6_DIR:-/build/tools/vs6}

# Z:\path for an absolute Linux path.
winpath() {
  local p=${1//\//\\}
  REPLY="Z:$p"
}

# The argument with its absolute path, if any, converted. Only paths below an existing
# directory are converted, which keeps options such as /W3 or /nologo.
convert() {
  local a=$1 path=
  case "$a" in
    [-/][A-Za-z]/*) path=${a#??} ;;                # -I/dir
    [-/][A-Za-z][A-Za-z]/*) path=${a#???} ;;       # /Fo/file, /Fd, /Fp, /FI, /Yu, /Fe
    [-/][A-Za-z][A-Za-z]*:/*) path=${a#*:} ;;      # /out:/file, /LIBPATH:/dir, /DEF:
    /*) path=$a ;;                                 # /file
  esac
  if [ -n "$path" ]; then
    local dir=${path%/*}
    if [ -n "$dir" ] && [ -d "$dir" ]; then
      winpath "${path%/}"
      a=${a%"$path"}$REPLY
    fi
  fi
  REPLY=$a
}

rsp=
if [ "${1:-}" = "--rsp" ]; then
  rsp=$(mktemp --tmpdir vc6-XXXXXX.rsp)
  trap 'rm -f "$rsp"' EXIT
  shift
fi
exe=$1
shift

winpath "$vs"
vsw=$REPLY
export INCLUDE="$vsw\\VC98\\Include;$vsw\\VC98\\MFC\\Include;$vsw\\VC98\\ATL\\Include"
export LIB="$vsw\\VC98\\Lib;$vsw\\VC98\\MFC\\Lib"
export WINEPATH="$vsw\\VC98\\Bin;$vsw\\Common\\MSDev98\\Bin;$vsw\\Common\\Tools"
export WINEDEBUG=${WINEDEBUG:--all}

args=()
for a; do
  convert "$a"
  if [ -n "$rsp" ]; then
    printf '"%s"\n' "${REPLY//\"/\\\"}" >> "$rsp"
  else
    args+=("$REPLY")
  fi
done
if [ -n "$rsp" ]; then
  winpath "$rsp"
  args=("@$REPLY")
fi

# Z:\dir\file.cpp(12) : error C2065: ... -> /dir/file.cpp(12) : error C2065: ...
unixify='s/\r$//; /^[Zz]:\\[^(]*\([0-9]+\) ?: /{ s/^[Zz]://; :a; s/^([^(\\]*)\\/\1\//; ta; }'
wine "$exe" "${args[@]}" | sed -E "$unixify"
exit "${PIPESTATUS[0]}"

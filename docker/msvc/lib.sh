#!/bin/bash
# lib.exe for CMake (CMAKE_AR): passes the arguments in a response file. On a Linux host
# Ninja does not use one, and the archive command of a large library exceeds the 32K
# command line limit of Windows. Absolute paths become z: paths, as msvc-wine's wrapper does.
set -euo pipefail
rsp=$(mktemp --tmpdir lib-XXXXXX.rsp)
trap 'rm -f "$rsp"' EXIT
for a; do
  case "$a" in
    /out:/*) a="/out:z:${a#/out:}" ;;
    /*) [ -e "$a" ] && a="z:$a" ;;
  esac
  printf '"%s"\n' "$a" >> "$rsp"
done
lib "@$rsp"

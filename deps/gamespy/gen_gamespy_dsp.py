#!/usr/bin/env python3
"""Generates the five GameSpy*.dsp projects referenced by EA's RTS.dsw.

EA's GameSpy SDK was not released. TheSuperHackers/GamespySDK is used instead; its
layout differs (include/gamespy/<mod>/*.h, src/<mod>/*.c), so fetch-deps.sh places
  include/gamespy/*  -> Libraries/Source/GameSpy/GameSpy/    (where EA's code looks)
  src/*              -> Libraries/Source/GameSpy/src/
and these projects live at Libraries/Source/GameSpy/GameSpy/<dir>/<Name>.dsp.

Usage: gen_gamespy_dsp.py <GamespySDK checkout> deps/gamespy/dsp
The SDK modules are split across the five EA libraries without overlap;
RTS.dsw links every dependency project's output, so the split is only cosmetic.
"""
import os
import sys

# EA project name, directory, SDK modules compiled into it
PROJECTS = [
    ("GameSpyHTTP", "ghttp", ["common", "ghttp"]),
    ("GameSpyPatching", "pt", ["pt"]),
    ("GameSpyPeer", "peer", ["peer", "chat", "qr2", "serverbrowsing", "natneg",
                             "pinger", "gt2", "qr", "gcdkey"]),
    ("GameSpyPresence", "gp", ["gp"]),
    ("GameSpyStats", "gstats", ["gstats"]),
]

# Relative to Libraries/Source/GameSpy/GameSpy/<dir>/
INC = '/I ".." /I "..\\..\\src\\stdint"'
DEFS = '/D "WIN32" /D "_MBCS" /D "_LIB" /D "GS_PEER" /D "_CRT_SECURE_NO_DEPRECATE"'
LIBDIR = "..\\..\\..\\..\\Lib"  # -> Code/Libraries/Lib, like EA's other libraries

CONFIGS = [
    # name, debug, cpp flags, lib suffix
    ("Release", 0, f'/nologo /G6 /MD /W3 /GX /O2 {INC} {DEFS} /D "NDEBUG" /FD /c', ""),
    ("Debug", 1, f'/nologo /G6 /MDd /W3 /GX /Z7 /Od {INC} {DEFS} /D "_DEBUG" /D "GSI_COMMON_DEBUG" /FD /GZ /c', "Debug"),
    ("Internal", 0, f'/nologo /G6 /MD /W3 /GX /O2 {INC} {DEFS} /D "NDEBUG" /FD /c', "Internal"),
]


def dsp(name, sources):
    out = []
    w = out.append
    w(f'# Microsoft Developer Studio Project File - Name="{name}" - Package Owner=<4>')
    w("# Microsoft Developer Studio Generated Build File, Format Version 6.00")
    w("# ** DO NOT EDIT **")
    w("")
    w('# TARGTYPE "Win32 (x86) Static Library" 0x0104')
    w("")
    w(f"CFG={name} - Win32 Debug")
    w("!MESSAGE This is not a valid makefile.")
    w("!MESSAGE Possible choices for configuration are:")
    w("!MESSAGE ")
    for c, *_ in CONFIGS:
        w(f'!MESSAGE "{name} - Win32 {c}" (based on "Win32 (x86) Static Library")')
    w("!MESSAGE ")
    w("")
    w("# Begin Project")
    w("# PROP AllowPerConfigDependencies 0")
    w('# PROP Scc_ProjName ""')
    w('# PROP Scc_LocalPath ""')
    w("CPP=cl.exe")
    w("RSC=rc.exe")
    w("")
    for i, (c, dbg, cpp, suffix) in enumerate(CONFIGS):
        w(("!IF  " if i == 0 else "!ELSEIF  ") + f'"$(CFG)" == "{name} - Win32 {c}"')
        w("")
        for base in ("BASE ", ""):
            w(f"# PROP {base}Use_MFC 0")
            w(f"# PROP {base}Use_Debug_Libraries {dbg}")
            w(f'# PROP {base}Output_Dir "{c}"')
            w(f'# PROP {base}Intermediate_Dir "{c}"')
            w(f'# PROP {base}Target_Dir ""')
        w(f"# ADD BASE CPP {cpp}")
        w(f"# ADD CPP {cpp}")
        w("BSC32=bscmake.exe")
        w("# ADD BASE BSC32 /nologo")
        w("# ADD BSC32 /nologo")
        w("LIB32=link.exe -lib")
        w("# ADD BASE LIB32 /nologo")
        w(f'# ADD LIB32 /nologo /out:"{LIBDIR}\\{name}{suffix}.lib"')
        w("")
    w("!ENDIF ")
    w("")
    w("# Begin Target")
    w("")
    for c, *_ in CONFIGS:
        w(f'# Name "{name} - Win32 {c}"')
    w('# Begin Group "Source Files"')
    w("")
    w('# PROP Default_Filter "c"')
    for s in sources:
        w("# Begin Source File")
        w("")
        w(f"SOURCE={s}")
        w("# End Source File")
    w("# End Group")
    w("# End Target")
    w("# End Project")
    return "\r\n".join(out) + "\r\n"


def module_sources(sdk, mod):
    """The .c files the SDK's own CMakeLists.txt compiles for a module."""
    cml = open(os.path.join(sdk, "src", mod, "CMakeLists.txt")).read()
    files = []
    for tok in cml.replace("(", " ").replace(")", " ").split():
        tok = tok.strip('"')
        if tok.endswith(".c") and os.path.exists(os.path.join(sdk, "src", mod, tok)):
            files.append(tok)
    if not files:
        sys.exit(f"no sources found for module {mod}")
    return [f"..\\..\\src\\{mod}\\{f.replace('/', chr(92))}" for f in files]


def main():
    sdk, outdir = sys.argv[1], sys.argv[2]
    for name, d, mods in PROJECTS:
        srcs = [s for m in mods for s in module_sources(sdk, m)]
        os.makedirs(os.path.join(outdir, d), exist_ok=True)
        with open(os.path.join(outdir, d, name + ".dsp"), "w", newline="") as f:
            f.write(dsp(name, srcs))


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Compile annotated source and compare each function's bytes with the original.

    tools/match.py [-v] [ADDR|NAME ...] [src/path/file.cpp ...]
    (a diff's listing cuts long runs of identical instructions; -v prints all)
    (ADDR with or without 0x; NAME = function name. Colour unless piped or NO_COLOR.)

Scans src/**/*.c, *.cpp for reccmp-style annotations:

    // FUNCTION: LEGOINDY 0x0058b6d0
    int SetValue(int v) { ... }

Each TU is compiled with the VC8 flag set (cflags() below) under wibo into
build/, on all cores, and reused until something it was built from changes
(compile_tu). The function is located in the .obj by demangled name, its bytes
are compared against orig/LEGOIndy.exe at the annotated address, with the 4
bytes at every relocation masked (the .obj does not know final addresses). What the
mask hides is then checked for each function whose bytes match
(tools/reloccheck.py): a wrong global or callee is a DIFF too. That needs the
object of every file, so it is left out, and said so, until a full run built them.
Exit code is the number of mismatching functions.
"""
import os
import re
import sys
from pathlib import Path

import pefile

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE / d) for d in (".", "mapping", "decomp-tools")]
if not (HERE / "decomp-tools/vc8/coff.py").is_file():
    sys.exit("tools/decomp-tools is empty or old: run git submodule update --init tools/decomp-tools")

ROOT = HERE.parent
EXE = Path(os.environ.get("EXE", ROOT / "orig/LEGOIndy.exe"))
SRC = ROOT / "src"
BUILD = ROOT / "build"
VC8 = Path(os.environ.get("VC8", ROOT / "toolchain/msvc8"))
WINSDK6 = Path(os.environ.get("WINSDK6", ROOT / "toolchain/msvc8/PlatformSDK"))
DXSDK = Path(os.environ.get("DXSDK", ROOT / "toolchain/dxsdk"))
MODULE = "LEGOINDY"
VERSION = "gog"  # the build orig/ holds
FUNCTIONS, ENDS = ROOT / "config/functions.tsv", ROOT / "config/manifest.tsv"
COMPLETE = False  # most functions are not written yet
LABEL = ""

# The starting flag set (docs/setup.md#flags). /Gy only changes packaging: one
# COMDAT section per function, so each function's size is exact.
CFLAGS = ["/nologo", "/c", "/O2", "/Oy", "/GS", "/EHsc", "/MT", "/Gd", "/Gy", "/Z7"]

# Per-TU exceptions, proven by matching: the libvorbis core library was built
# with /GS- (29 alloca/array functions match only that way); libvorbisfile
# (vorbisfile.c, its own library upstream) and libogg use the game's flags.
NO_GS = [("lib/libvorbis/lib", {"vorbisfile.c"})]


def vc8_bin(src):
    return VC8 / "bin"


def cflags(src):
    """The flag set for one TU (C has no /EHsc; see NO_GS), and the include folders."""
    src = Path(src).resolve()
    f = [x for x in CFLAGS if not (src.suffix == ".c" and x == "/EHsc")]
    for d, keep in NO_GS:
        if (SRC / d).resolve() in src.parents and src.name not in keep:
            f = ["/GS-" if x == "/GS" else x for x in f]
    return f + [f"/IZ:{d}" for d in (SRC, VC8 / "include", DXSDK / "Include", WINSDK6 / "Include")]


def open_exe():
    return pefile.PE(str(EXE), fast_load=True)  # a full parse counts every byte of the exe


def game_names():
    """{address: name} of config/confirmed.txt"""
    lines = (ROOT / "config/confirmed.txt").read_text().splitlines()
    return {int(line.split()[0], 16): line.split()[1] for line in lines if line.strip() and not line.startswith("#")}


def corrected(sizes):
    pass


def also_wrong(pe, addr, code, relocs):
    return []


sys.modules.setdefault("match", sys.modules[__name__])  # one copy for both, also as a command
from annotated import matching  # noqa: E402
from annotated.matching import *  # noqa: E402,F403

_find = matching.find


def find(funcs, name, sig=None):
    """The shared find(), and a SYNTHETIC that spells out template arguments or parameters."""
    if "<" in name or "(" in name:
        full = [k for k in funcs if re.search(r"(?:^|[\s:*&])" + re.escape(name) + r"(?:\(|$|(?<=\))\s*const$)", k)]
        if len(full) == 1:
            return funcs[full[0]], full[0]
    return _find(funcs, name, sig)


matching.find = find

if __name__ == "__main__":
    run()  # noqa: F405

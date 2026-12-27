#!/usr/bin/env python3
"""Progress: how much is matched, and the todo list, all from tracked files.

    tools/progress.py            print the summary. Reads tracked files only, so
                                 it prints the same with or without the exe
    tools/progress.py --readme   write the numbers into README.md and
                                 docs/badges/ (make proof)
    tools/progress.py --check    fail when README.md or docs/badges/ do not have
                                 today's numbers (CI)
    tools/progress.py --todo     write build/todo.md: every named function that
                                 is not matched yet (make todo)
    tools/progress.py --refresh  (make refresh) first re-measure sizes.tsv
                                 against the exe, with VC8. The only thing that
                                 writes it
    tools/progress.py --functions DUMP   (make refresh) rewrite functions.tsv
                                 from ghidra's dump (make ghidra-import, make
                                 fid): its rows in GAME

Inputs (all tracked, so this works on a fresh clone, without the exe):
  config/functions.tsv      every function ghidra found in game code (GAME)
  config/sizes.tsv          sizes of written functions where ghidra has none
                            or not the real one
  config/retail-hashes.csv  the least length each function can have
  config/symbols.csv        the address of every function and variable in src/
  matching.json             which functions are written but not exact, and
                            how close they are (tools/decomp.py results)
  config/confirmed.txt      names checked by hand
  config/sagapc-names.csv   names saga-pc's byte matches give the rest
                            (tools/decomp.py sagapc_match --names)
  config/link.tsv           how much of the whole exe src/ produces, per area
                            (tools/decomp.py linkstat)
  docs/mapping/linkmap.md   leaked source-file anchors
  build/reference/ (optional) saga and saga-pc (make reference): marks todo items
                            that have a body there

Library functions (FID/EH-named by ghidra) are excluded from the denominator.
"""
import csv
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE / d) for d in (".", "mapping", "decomp-tools")]
if not (HERE / "decomp-tools/annotated/counting.py").is_file():
    sys.exit("tools/decomp-tools is empty or old: run git submodule update --init tools/decomp-tools")

ROOT = HERE.parent
TOOLCHAIN = "build/tools"  # from make setup
os.environ["PATH"] = f"{ROOT / TOOLCHAIN / 'bin'}{os.pathsep}{os.environ['PATH']}"  # wibo
MODULE = "LEGOINDY"
# Game code in .text (docs/mapping/recon.md), measured from the first Ghidra pass:
# game code up to 0x7126AA, then the CRT block (FID named 681 of its
# functions; the ~166 unnamed ones are CRT helpers too), a padding gap, then
# game code again to the end of the section - which holds ~512 KB of int3
# padding at 0x780000..0x810000 and a run of small stubs at
# 0x816710..0x81D000. The complement of these two ranges is the static
# libraries; the bounds get tighter as passes prove them. An
# function outside the bounds is not counted, and main() says so.
GAME = ((0x00401000, 0x007126AA), (0x007518F2, 0x0081D000))
FUNCS = ROOT / "config/functions.tsv"
LINKMAP = ROOT / "docs/mapping/linkmap.md"
EXE = Path(os.environ.get("EXE", ROOT / "res/orig/LEGOIndy.exe"))
SIZES = ROOT / "config/sizes.tsv"
MANIFEST = ROOT / "config/retail-hashes.csv"
SYMBOL_FILE = ROOT / "config/symbols.csv"
LIBRARY = frozenset()  # all library code in GAME has a name from Ghidra

METHOD = {}                   # addr -> where its name is from: confirmed, saga-pc, saga-pc-guess
WEAK = ("saga-pc-guess",)
SAGAPC_NAMES = ROOT / "config/sagapc-names.csv"

# Only tools/decomp-tools reads these: its annotated/__init__.py says what they are.
THUNKS = (0x401005, 0x402707)  # the exe's 1178 incremental-link jmp thunks
DATA_LO = 0x81D000  # docs/mapping/recon.md
BUILT_AT = "c:\\projects\\indy_branch\\"
SYMBOLS = ROOT / "config"
REFERENCE = ROOT / "build/reference"  # make reference: saga-pc and saga
NOTES = ROOT / "docs/functions"
COMPILER_NOTES = "tools/decomp-tools/notes/spots"
UNPROVEN = ""
GAME_FOLDER = "legogame"
AFTERWARDS = ""
FOUND_BY = {"confirmed": "checked by hand", "saga-pc": "from saga-pc's byte match", "saga-pc-guess": "from saga-pc's byte match"}


def confirmed_names():
    """{addr: name} of config/confirmed.txt: names checked by hand."""
    rows = (line.split()[:2] for line in open(ROOT / "config/confirmed.txt") if line.strip() and not line.startswith("#"))
    return {int(a, 16): name for a, name in rows}


def read_names():
    """{addr: name}, the names checked by hand before saga-pc's. Fills METHOD."""
    names = confirmed_names()
    METHOD.update(dict.fromkeys(names, "confirmed"))
    if SAGAPC_NAMES.exists():
        for r in csv.DictReader(l for l in open(SAGAPC_NAMES) if not l.startswith("#")):
            a = int(r["pc_addr"], 16)
            if a not in names:
                names[a], METHOD[a] = r["name"], r["method"]
    return names


sys.modules.setdefault("progress", sys.modules[__name__])  # one copy for both, also as a command
from annotated.counting import *  # noqa: E402,F403
from annotated.counting import (MATCHED, NAMED, STUB, UNKNOWN, start, write_todo)  # noqa: E402


# --- the whole exe: link.tsv --------------------------------------------------
LINK = ROOT / "config/link.tsv"


def exe_bytes(by):
    """(bytes of LEGOIndy.exe that come out of src/, its size). Game code is
    counted now, the rest is as of the last make refresh."""
    done = size = 0
    for line in LINK.read_text().splitlines():
        kind, *row = line.split("\t")
        if kind == "bytes" and row[0] != ".bss":  # zeroed globals take no room in the file
            n = int(row[2])
            size += n
            done += min(by[MATCHED][1], n) if row[:2] == [".text", "game"] else int(row[3])
    return done, size


# --- the numbers in README.md ---------------------------------------------------
README = ROOT / "README.md"


def readme_files(funcs, lib, by, total, pct):
    """{path in the repository: text} of everything that shows the numbers."""
    from report import badges
    functions = sum(1 for a in funcs if a not in lib)
    named = by[NAMED][0]
    done, size = exe_bytes(by)
    shown = [badges.percent("exact", "exact match", pct),
             badges.count("functions", "functions matched", by[MATCHED][0], functions)]
    block = f"""{badges.images(shown)} [![build](https://img.shields.io/github/actions/workflow/status/opensagadev/lij1/build.yml?branch=main&style=for-the-badge&label=build)](https://github.com/opensagadev/lij1/actions/workflows/build.yml)

<details>
<summary>What the numbers mean, and more detail</summary>

- **Exact match**: {by[MATCHED][1]:,} of {total:,} bytes of game code sit in functions that compile to the
  original's exact bytes. One differing instruction and the whole function does not count.
- **Functions matched**: by count, {by[MATCHED][0]:,} of {functions:,} game functions. Statically linked libraries are
  not counted.
- {by[STUB][0]:,} more are written but not exact, {named:,} are not written but have a name, and
  {by[UNKNOWN][0]:,} have no name yet.
- Of the whole `LEGOIndy.exe`, {done:,} of {size:,} bytes ({100 * done / size:.2f}%) come out of `src/`.
- What each number counts exactly: [docs/manifest.md](docs/manifest.md#what-is-counted).

</details>
"""
    return {"README.md": badges.replace(README.read_text(), "progress", block), **badges.files(shown)}


def write_todo_list(funcs, state, names, by):
    path = ROOT / "build/todo.md"
    write_todo(path, [
        "# todo",
        "",
        "Generated by `make todo` from `src/`. Only functions whose name is known",
        f"(through saga-pc, or by hand) and inexact ones are listed; the other {by[UNKNOWN][0]:,} are in",
        "`config/functions.tsv`.",
        "",
        "Smallest first inside each group. **saga-pc** = opensagadev/saga-pc (TCS PC,",
        "same compiler and flags) has it in `build/reference/saga-pc/`; *exact* there means",
        "VC8 source for the same engine, so try it first. **saga** = opensagadev/saga",
        "(TCS Android) has a body under `build/reference/saga/src/` (a starting point, not VC8).",
        "**stub** = written but not byte-identical yet. **hint** = the name is",
        "saga-pc's own guess: check the code agrees; fix it in `config/confirmed.txt`",
        "or `config/rejected.txt`.",
    ], funcs, state, names)
    print(f"todo: {path.relative_to(ROOT)}")


def main(argv):
    funcs, lib, names, state, total, by, pct = start(argv, lambda funcs, lib, by: [(EXE.name, *exe_bytes(by))])
    if "--todo" in argv:
        write_todo_list(funcs, state, names, by)
    if "--readme" in argv or "--check" in argv:
        from report import badges
        files = readme_files(funcs, lib, by, total, pct)
        if "--check" in argv:
            if stale := badges.stale(ROOT, files):
                sys.exit(f"progress: {', '.join(stale)} not up to date: run make proof and commit what it wrote")
            return
        for name in badges.write(ROOT, files):
            print(f"wrote {name}")


if __name__ == "__main__":
    main(sys.argv[1:])

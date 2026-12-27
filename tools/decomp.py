#!/usr/bin/env python3
"""The shared decomp tools for this repository: tools/decomp.py TOOL ARGUMENTS...

    tools/decomp.py whyline 0x0041de50       # address or name of a function in src/
    tools/decomp.py TOOL --help

The tools are in the submodule tools/decomp-tools. Lij1 is all they have to know about this repository. The scripts
beside this one get them with `import decomp` first, then `from vc8 import ...` or `from annotated import ...`.
"""
import csv
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import match  # noqa: E402  (puts the shared tools on the path)
import progress  # noqa: E402
import annotated  # noqa: E402
from annotated import game  # noqa: E402
from vc8 import project  # noqa: E402


class Lij1(game.Game):
    helpers = {0x712750: "__ftol2_sse", 0x712739: "@__security_check_cookie@4", 0x712940: "_memset", 0x7129c0: "__allshl"}
    notes = progress.NOTES
    # ghidra's dump also names library code; without one, the committed game list
    listings = (match.ROOT / "ghidra/LEGOIndy.exe.stats.tsv", match.ROOT / "config/functions.tsv")
    function_tool = "tools/func.py"
    vendored = ("src/lib",)

    def known(self):
        sizes, names = super().known()
        with open(match.ROOT / "config/sagapc-names.csv") as f:
            names.update((int(row["pc_addr"], 16), row["name"]) for row in csv.DictReader(l for l in f if not l.startswith("#")))
        return sizes, names


GAME = Lij1()
project.setup(GAME)

if __name__ == "__main__":
    sys.exit(annotated.run(GAME))

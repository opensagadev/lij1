#!/usr/bin/env python3
"""Match manifest: check matches without the exe (CI, or anyone without one).

    tools/manifest.py generate              write the data below (needs the exe and VC8)
    tools/manifest.py verify [-s] [file...] compile src/ and check every function
                                            against the manifest (needs VC8, not the
                                            exe); -s also reports the inexact ones.
                                            Exit code = number of problems.
    tools/manifest.py allow                 rewrite config/unchecked.tsv: a
                                            maintainer's word for what src/ compiles
                                            unchecked

docs/manifest.md says for humans what the manifest publishes and what it
proves. One line per plausible (start, length) of a function in the game:

    addr  len  hash  relocs  values

  hash    sha256 (first 128 bits) of the original's `len` bytes with every
          operand listed in relocs/values zeroed
  relocs  off:target of operands that must be relocations in a match (call
          and jump targets leaving the function, switch jump-table entries)
  values  off:value of operands that may be an address or a constant
          (immediates and displacements inside the image)

The exe has no relocation table, so these are inferred from the original
alone. A candidate (our compiled function, relocation offsets C) passes when

    len(code) == len,  relocs <= C <= relocs | values,
    hash(code with relocs and values zeroed) == hash,
    every value not in C is exactly the recorded value.

Same verdict as tools/match.py (same bytes under the relocations), plus
relocations must sit exactly on the original's operands, plus the length must
be one the original's code allows (see ends()). A wrong inference can only
reject a correct match, never accept a wrong one.

A full verify also resolves each relocation's target without the exe and
compares it with the recorded operand (reloccheck.Checker, fed by Recorded;
floats and strings by the hashes in config/consts.tsv; variables, vtable
slots, imports and class names by config/recorded.tsv, as far as it has them),
that no address has two functions (duplicate_addresses), that no two files'
matched address ranges interleave (verify_layout), and that src/ compiles
nothing that escapes all of this (tools/decomp-tools/annotated/surface.py).
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.modules.setdefault("manifest", sys.modules[__name__])  # one copy for both, also as a command
import match  # noqa: E402

ROOT = match.ROOT
MANIFEST = ROOT / "config/manifest.tsv"
CONSTS = ROOT / "config/consts.tsv"
DATA = {match.VERSION: ROOT / "config/recorded.tsv"}
STARTS = ROOT / "config/starts.txt"
UNCHECKED = ROOT / "config/unchecked.tsv"
NOTES = ONLY_NOTES = ROOT / "docs/functions"
PRAGMAS = {"push_macro", "pop_macro"}
SWITCH = None
# Third-party code the game really was built from, asm and all. Pinned by
# content: an edit to one of these files is checked like any other file.
ALLOWED = {
    "src/lib/libvorbis/lib/os.h":  # libvorbis 1.2.0 vorbis_ftoi (x87 fistp)
        "cb8ecc2fb374d421915d6749492e099aee0461d6383bad5bc85893b504dbb32e",
    # the licenses of both libraries
    "src/lib/libogg/COPYING": "d2ab5758336489da61c12cc5bb757da5339c4ae9001f9bb0562b4370249af814",
    "src/lib/libvorbis/COPYING": "045268414de7e90eb43968f749e99b9d463d64a4c3b2029087043e2686eccec6",
}
# The game's own functions that were asm in its source. Each entry pins one
# function, from its first line to the closing brace, so asm can neither
# grow nor sit in an inexact function, and adding one needs the maintainer. What an entry needs: docs/manifest.md, "Asm".
# LIJ1 has no pinned asm function yet; each one it finds gets an entry here
# (address: the digest of its pinned text).
ASM = {}

# Files whose matched functions are not one contiguous run of the exe, though
# the linker lays a translation unit out contiguously: the file name came from
# a sibling game and holds functions of several originals, or functions filed
# in the wrong place (measured by the first `make check` of this rule; the
# reason says how bad). Inlines and templates the linker folded away can land
# elsewhere too, and would be listed here with what they are. Each entry is
# debt: split the file, delete the entry (one that no longer interleaves with a
# file outside this table is an error, so the table only shrinks).
LAYOUT_EXEMPT = {}

from annotated.verifying import *  # noqa: E402,F403

if __name__ == "__main__":
    run()  # noqa: F405

# The manifest and the numbers

CI has no copy of the game, so it cannot compare our code with the original. `config/manifest.tsv` lets
it anyway: per function, a hash of the original's bytes. `make check` compiles `src/`, hashes our bytes
the same way, and compares.

## What is in it

One line per possible (start, length) of a function in the game:

| column | what |
|---|---|
| `addr` | where the function starts |
| `len` | how long it could be (some addresses have more than one candidate) |
| `hash` | sha256 (128 bits) of the original's bytes, operands below zeroed |
| `relocs` | `offset:target` the original calls/jumps to (must be relocations in ours) |
| `values` | `offset:value` address-like operands (relocation in ours, or exactly this value) |

`config/consts.tsv` goes with it: `addr kind hash` for read-only data the
operands point at (`4`/`8` = a float/double of that size, `s`/`w` = a narrow/wide
string up to its NUL), 64 bits of sha256 each, so a float constant or string
literal can be compared without the bytes being published.

It is built from the executable, `config/functions.tsv` and `config/starts.txt`. The generator never
reads `src/`, so a change to the source cannot change what it is judged against.

## What a pass proves

Identical bytes outside relocations, relocations exactly where the original's operands are, and a length
the original's code allows. A wrong guess in the manifest can make a correct match fail, never a wrong one
pass. If `make check` fails with `no manifest entry` or `the original's could be N B` where `make match`
says MATCH, the manifest is wrong: fix `config/starts.txt`, or `starts()`/`ends()` in `tools/decomp-tools/annotated/hashes.py`, and
run `make refresh`.

### Relocation targets

On a whole-tree `make check` (not when you name files), every relocation of our object is resolved to a game address without the exe
and compared with what the manifest recorded for that operand: target +
addend must equal it, after following the exe's incremental-link thunks.
Resolved by the linker name's row in `config/symbols.csv` (a file-local name by its own file's row), a label in the
function's own section (jump tables), `__real@` float constants and string
literals (our bytes hashed and compared with `consts.tsv`; `__FILE__` strings
are skipped). A global with no row is taken to be at the address in its
name (`g_unk029f18a0`, `DAT_00850fac`, `g_9ceff8`, `g_str0086fb14`), and so is
a function without a row (`FUN_006fda90`). So loading the wrong global,
calling the wrong function or a wrong struct offset in an addend fails with
`DIFF ... relocation at +0x..`. A target nothing names (a global or a function
with neither) is counted as "unverified" and not checked: give it a row to get it
checked. `tools/match.py` runs the same
logic against the exe (pre-commit hook).

`config/recorded.tsv` does the same for data: hashes of the variables that matched functions use, with the
pointers in them, and the slots of vtables, the imports and the class names. So a wrong initial value or a
wrong virtual function fails too. It has what was matched at the last `make refresh`. What is newer counts as
"unverified" here, while `make match` checks it against the exe.

### Layout

The linker lays one source file out contiguously, so the matched functions of one `.cpp` must sit in one
address range that no other file's functions interleave with. Folded inlines and templates that land
elsewhere are listed with a measurement in `LAYOUT_EXEMPT` in `tools/manifest.py`; an entry that no longer
interleaves is an error.

### Asm

"The compiler won't give me these bytes" is not a reason for asm: that function stays inexact in C.
The exception is a function that was asm in the game's own source, listed in `ASM` in
`tools/manifest.py`. An entry pins one function by hash, and needs both of these:

- instructions or an order VC8 never generates from C, intrinsics included; a low score or many failed
  tries prove nothing
- source for it that is not the disassembly typed over

### Source nobody compares

`make check` refuses what could hide code from it: a preprocessor branch our build never compiles, a token
paste, a use of `__FILE__`, linker directives and all pragmas but a few. `config/unchecked.tsv` has a digest of each one
that is allowed; most are in `src/lib/`. `tools/manifest.py allow` rewrites the file. A new line in it is an
exception like one in `ASM`: ask the owner first.

## What is counted

**Exact match** is matched bytes over bytes of game code: every function Ghidra found in the game's
part of `.text` (`GAME` in `tools/progress.py`) that is not a named library function, corrected by
`config/sizes.tsv` where Ghidra has a size wrong. A matched function counts the bytes it compiles to. A
function that is not exact counts nothing. **Functions matched** is the same by count.

The share of the whole `LEGOIndy.exe` is the other view: bytes `src/` produces at the original's address,
over the size of the file. Game code is current; data and the rest are as of the last `make refresh`
(`config/link.tsv`; `tools/decomp.py linkstat` says how each is counted).

`make proof` writes the numbers into the README; `make progress` prints them.

## Files

### Written by hand

| file in `config/` | what |
|---|---|
| `confirmed.txt`, `rejected.txt` | names checked by hand, and saga-pc pairings proven wrong |
| `symbols.csv` | the address of every function and variable, under its linker name ([rules](source-rules.md#names-and-addresses)); `tools/decomp.py symbols` keeps it up to date |
| `starts.txt` | function starts the manifest generator cannot find by itself |
| `skip.txt` | addresses `make new` should not offer at random |

### Generated and committed

Never edited by hand. `make refresh` rebuilds them in this order; it needs the executable. Run it when an
input changed, read the diff, and commit it on its own.

| file | made from | by |
|---|---|---|
| `config/functions.tsv` | Ghidra's stats dump (skipped without the Ghidra project) | `tools/progress.py --functions` |
| `config/manifest.tsv`, `consts.tsv` | exe, `functions.tsv`, `starts.txt` | `tools/manifest.py generate` |
| `config/recorded.tsv` | exe, `src/` | `tools/manifest.py generate` |
| `config/sagapc-names.csv` | the manifest, saga-pc (`make reference`), `confirmed.txt`, `rejected.txt`, `src/` | `tools/decomp.py sagapc_match --names` |
| `docs/mapping/linkmap.md` | exe, Ghidra's stats dump | `tools/decomp.py linkmap` |
| `config/sizes.tsv` | exe, `src/` | `tools/progress.py --refresh` |
| `config/link.tsv`, `data.tsv` | exe, `src/`, the toolchain's libraries | `tools/decomp.py linkstat` |
| `matching.json` | the manifest, `config/symbols.csv`, `src/` | `tools/decomp.py results` (`make proof`) |
| the README numbers, `docs/badges/` | all of the above | `tools/progress.py --readme` (`make proof`) |

`config/lb1-map.tsv` is not rebuilt here: it is the result of a one-time comparison
([mapping/coverage.md](mapping/coverage.md)).

`make ghidra-import` seeds Ghidra with the starts and sizes in `src/`, so `functions.tsv` and the manifest
follow matched code between two refreshes. That is why their diffs are read before they are committed.
`sizes.tsv` and `sagapc-names.csv` fall behind as `src/` moves; none of them can make a wrong
match pass.

## What it publishes

- In the clear: function addresses and lengths, call targets, address-like operands. Anyone with the game
  gets that call graph from Ghidra.
- Hashed: the rest. A hash can be brute-forced only when few bytes are unknown, which means thunks and
  functions of a few instructions.
- Hashed, but guessable: the float constants and short strings of `consts.tsv`, and small variables of
  `recorded.tsv`. They are values and
  identifiers, not code.

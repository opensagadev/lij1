# Tools

Every tool is a script run from the repository root. Most explain their options in their opening
docstring. Those marked *exe* read `orig/LEGOIndy.exe`.

## Make targets

| target | what |
|---|---|
| `make next [N=15]`, `make todo` | the functions most ready to match; the whole list in `build/todo.md` |
| `make brief FUNC=0x...` | everything known about one function |
| `make new [FUNC=0x...] [NAME=...]` | start a function in its file |
| `make match [FUNC=0x...]`, `make match-v` | compare with the executable |
| `make check` | compare with the manifest, as CI does |
| `make fmt`, `make fmt-check` | format `src/` |
| `make proof` | all of the above in one verdict, and the README numbers |
| `make progress` | print the numbers |
| `make refresh` | rebuild the generated files in `config/` ([manifest.md](manifest.md#generated-and-committed)) |
| `make verify`, `make vc8`, `make hooks` | setup ([setup.md](setup.md)) |
| `make ghidra-import`, `make ghidra-sync`, `make ghidra`, `make fid` | the Ghidra project ([setup.md](setup.md#ghidra)) |

## tools/: build, checks and everyday work

- `func.py`: one call per step of matching a function: `row`, `def`, `why`, `asm`, `puzzle`, `end`. *exe*
- `match.py`: compiles annotated source and compares each function's bytes. `make match`. *exe*
- `manifest.py`: `verify` is `make check`; `generate` rebuilds the manifest (*exe*).
- `reloccheck.py`: checks what every relocation of a matched function points at. *exe*
- `brief.py`: behind `make next` and `make brief`.
- `new.py`: behind `make new`. *exe*
- `tiny.py`: writes the unwritten functions whose whole code is one simple statement; `--list` counts
  them. *exe*
- `disasm.py`: disassembles functions, with the names of what they call and read. *exe*
- `progress.py`: the numbers, the todo list, the README block.
- `fuzzy.py`: how close each stub is, in percent, or one function with its class and idioms. *exe*
- `linkstat.py`: how much of the whole executable `src/` produces. `make refresh`. *exe*
- `coff.py`: reads object files (library).
- `casefold.py`: lets the editor find the Windows headers in any spelling. `make vc8`.

## Why a function differs

These come from [decomp-tools](https://github.com/opensagadev/decomp-tools), which saga-pc uses too: the submodule
`tools/decomp-tools`. Run them as `tools/decomp.py TOOL ARGUMENTS`; `decomp.py` tells them how this repository names
and compiles its functions.

- `whyline`: each differing spot with the source lines behind it.
- `diffclass`: classifies why a function differs.
- `idiomscan`: tags differing spots with the entries of the
  [idiom catalogue](https://github.com/opensagadev/decomp-tools/blob/main/notes/idioms.md).
- `c2trace`: the compiler's own choices: registers, stack slots, operand order.

These are in `tools/matching/`:

- `fingerprint.py`: structural differences: calls, branches, reads and writes, frame.
- `targets.py`: wrong call targets, globals and constants, which the score does not see.
- `spell.py`: scores many spellings in one call.
- `statics.py`: tries a file's globals as `static`.
- `permute.py`: random source variations; writes a patch to `build/permute/` and leaves `src/` alone.
- `like.py`: matched functions that have the original's instructions at a differing spot.
- `siblings.py`: pairs every stub with our most similar matched function.
- `twindiff.py`: where saga-pc's compiled twin differs from our original.
- `short.py`: compact disassembly.
- Libraries: `attempt.py`, `reduced.py`, and `mutate` and `rewrite` of decomp-tools.

## tools/mapping/: what an address is

- `sagapc_match.py`: finds functions saga-pc already has, byte for byte; `--names` writes
  `config/sagapc-names.csv`. *exe*
- `port.py`: ports a whole saga-pc source file: every function in it that compiles to LIJ1's bytes, with the
  types, globals and headers they need; `--list` ranks the files. *exe*
- `twinmap.py`: pairs every open function with the most similar one in saga-pc. *exe*
- `saga.py`: prints saga-pc's or saga's body of a function.
- `linkmap.py`: writes [mapping/linkmap.md](mapping/linkmap.md). *exe*
- `namecheck.py`: names in `src/` that contradict `config/confirmed.txt`.
- `protos.py`: functions declared with more than one prototype.

## tools/ghidra/, tools/ghidra-plugin/, tools/hooks/

The scripts behind the `make ghidra-*` and `make fid*` targets, the plugin that colors what is matched,
and the git hooks `make hooks` turns on.

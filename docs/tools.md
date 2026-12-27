# Tools

Every tool is a script run from the repository root. Most explain their options in their opening
docstring. Those marked *exe* read `res/orig/LEGOIndy.exe`.

## Make targets

| target | what |
|---|---|
| `make next [N=15]`, `make todo` | the functions most ready to match; the whole list in `build/todo.md` |
| `make brief FUNC=0x...` | everything known about one function |
| `make new [FUNC=0x...] [NAME=...]` | start a function in its file |
| `make match [FUNC=0x...]`, `make match-v` | compare with the executable |
| `make check` | compare with the hashes of the original, as CI does |
| `make fmt`, `make fmt-check` | format `src/` |
| `make proof` | all of the above in one verdict, and the README numbers |
| `make check-source` | banned forms and clang-tidy, as CI does |
| `make progress` | print the numbers |
| `make refresh` | rebuild the generated files in `config/` ([manifest.md](manifest.md#generated-and-committed)) |
| `make setup` (`make hooks` and `make vc8`), `make verify` | setup ([setup.md](setup.md)) |
| `make ghidra-import`, `make ghidra-sync`, `make ghidra`, `make fid` | the Ghidra project ([setup.md](setup.md#ghidra)) |

## tools/: build, checks and everyday work

- `func.py`: one call per step of matching a function: `row`, `def`, `why`, `asm`, `puzzle`, `end`. *exe*
- `match.py`: compiles `src/` and compares each function's bytes. `make match`. *exe*
- `manifest.py`: `verify` is `make check`; `generate` is `tools/decomp.py retail` (*exe*); `allow` rewrites
  `config/unchecked.tsv`.
- `reloccheck.py`: checks what every relocation of a matched function points at. *exe*
- `progress.py`: the numbers, the todo list, the README block.

- `mapping/port.py`: ports a whole saga-pc source file: every function in it that compiles to LIJ1's bytes, with the
  types, globals and headers they need; `--list` ranks the files. *exe*
- `hooks/`: the git hooks `make hooks` turns on; they run the shared ones.

The rest comes from [decomp-tools](https://github.com/opensagadev/decomp-tools), which saga-pc uses too: the submodule
`tools/decomp-tools`. Run a tool as `tools/decomp.py TOOL ARGUMENTS`. `decomp.py` and `progress.py` tell the tools how
this repository names and compiles its functions and where its files are. `func.py`, `match.py`, `manifest.py` and
`reloccheck.py` are only this repository's settings for them, and `progress.py` counts with the shared code.

## Everyday work

- `brief`: behind `make next` and `make brief`.
- `new`: behind `make new`. *exe*
- `tiny`: writes the unwritten functions whose whole code is one simple statement; `--list` counts them. *exe*
- `link`: behind `make link`.
- `linkstat`: how much of the whole executable `src/` produces. `make refresh`. *exe*

## Why a function differs

- `disasm`, `short`: the original's code of a function, with the names of what it calls and reads; in full, or
  compact. *exe*
- `fuzzy`: how close each function is that is not exact, in percent, or one function with its class and idioms. *exe*
- `whyline`: each differing spot with the source lines behind it. *exe*
- `diffclass`: classifies why a function differs. *exe*
- `idiomscan`: tags differing spots with the entries of the
  [idiom catalogue](https://github.com/opensagadev/decomp-tools/blob/main/notes/idioms.md). *exe*
- `fingerprint`: structural differences: calls, branches, reads and writes, frame. *exe*
- `targets`: wrong call targets, globals and constants, which the score does not see. *exe*
- `c2trace`: the compiler's own choices: registers, stack slots, operand order.
- `spell`: scores many spellings in one call. *exe*
- `statics`: tries a file's globals as `static`. *exe*
- `permute`: random source variations; writes a patch to `build/permute/` and leaves `src/` alone. *exe*
- `like`: matched functions that have the original's instructions at a differing spot. *exe*
- `siblings`: pairs every function that is not exact with our most similar matched function. *exe*
- `twindiff`: where saga-pc's compiled twin differs from our original. *exe*
- `committed`: how close the committed text of a function comes. *exe*

## What an address is

The first three need `make reference`.

- `sagapc_match`: finds functions saga-pc already has, byte for byte; `--names` writes
  `config/sagapc-names.csv`. *exe*
- `twinmap`: pairs every open function with the most similar one in saga-pc. *exe*
- `saga`: prints saga-pc's or saga's body of a function.
- `linkmap`: writes [mapping/linkmap.md](mapping/linkmap.md). *exe*
- `units`: where each original source file starts in the code; `--across` lists our files that hold functions of more
  than one. *exe*
- `symbols`: writes `build/symbols.csv`, every name and address that the comments in `src/` give; `--check`,
  `--problems`. With `SYMBOLS=build/symbols.csv`, `make match` and `make check` read that file instead.
- `namecheck`: names in `src/` that contradict `config/confirmed.txt`.
- `libmatch`: which function of the C runtime or the DirectX SDK stands at which address; `--rest` lists the code that
  no library explains. *exe*
- `protos`: functions declared with more than one prototype.

## Ghidra

The scripts and the plugin behind the `make ghidra-*` and `make fid*` targets are in
`tools/decomp-tools/annotated/ghidra/`; its `ghidra.mk` has the targets.

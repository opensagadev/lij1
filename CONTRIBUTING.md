# Contributing

LIJ1 reconstructs the GOG executable of *LEGO Indiana Jones: The Original Adventures* with the
original compiler, MSVC 2005 SP1 (VC8), and compares each function against the retail binary. Much of
the code is ported from [saga-pc](https://github.com/opensagadev/saga-pc).

## Quick start

You need Linux (or WSL) and your own copy of the game.

```sh
git clone --recurse-submodules https://github.com/opensagadev/lij1
cd lij1
nix develop                      # pinned tools; or by hand, see docs/setup.md
make setup                       # once per clone: the git hooks, the compiler and DirectX SDK
cp /path/to/LEGOIndy.exe orig/   # your copy, from the GOG release
make verify                      # checks it is the right build
make match                       # compare everything: should end with 0 differ
```

Then, for one function:

```sh
make next                        # the functions most ready to match, and why
make brief FUNC=0x0044bf40       # everything known about one
make new FUNC=0x0044bf40         # put it in its file, with saga-pc's body if there is one
make match FUNC=0x0044bf40       # until it says matched
make proof                       # format, match, check, README numbers: one verdict
```

The system packages and the details are in [setup](docs/setup.md).

## How work lands

- Work on a branch and open a pull request. One file or subsystem at a time is ideal.
- Commit what `make proof` wrote: `config/symbols.csv`, `matching.json`, the README numbers and `docs/badges/`.
- Title it `area: what changed`, for example `gizmo: match the position getters`.
- CI compiles `src/` and checks every match without the game.

The steps for one function and proving a change are in [the workflow](docs/workflow.md); what CI
checks, and what its messages mean, is in [CI checks](docs/ci-checks.md).

A function that is close but not exact is welcome too: `make proof` records it as such in
`matching.json`, and someone can finish it.

## Rules

[docs/source-rules.md](docs/source-rules.md) says what source may and may not look like. Read it
before your first change.

Never commit game files, executables, DLLs, disassembly dumps, a Ghidra project, or anything from
leaked or confidential sources.

## Where to read next

[docs/README.md](docs/README.md) lists every document by topic: [the compiler
notes](https://github.com/opensagadev/decomp-tools/blob/main/notes/README.md) before matching work, and [the tools](docs/tools.md). AI agents start
at [AGENTS.md](AGENTS.md).

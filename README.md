# LEGO Indiana Jones: The Original Adventures

<!-- progress -->
<img src="docs/badges/fuzzy.svg" alt="fuzzy match: 63.492%" width="194" height="28"> <img src="docs/badges/exact.svg" alt="exact match: 63.331%" width="194" height="28"> <img src="docs/badges/executable.svg" alt="whole exe match: 1.401%" width="218" height="28"> <img src="docs/badges/functions.svg" alt="functions matched: 13,930 / 15,393" width="294" height="28"> [![build](https://img.shields.io/github/actions/workflow/status/opensagadev/lij1/build.yml?branch=main&style=for-the-badge&label=build)](https://github.com/opensagadev/lij1/actions/workflows/build.yml)

<details>
<summary>What the numbers mean</summary>

- **Fuzzy match**: the share of the original's code and data, by size, that lines up with ours. A function or variable that differs counts for the part that is the same, one that is not written for nothing.
- **Exact match**: 2,899,440 of 4,578,261 bytes of code and data are in functions and variables that are the original's byte for byte, addresses included. One differing byte and the whole function or variable does not count. Code alone: 69.58%, data alone: 46.94%.
- **Whole exe match**: 104,941 of 7,492,872 bytes of the linked program are the same as the original's at the same place in the file. Only the four fields that say when it was linked are left out: the two time stamps, the checksum and the identity of the PDB file. It stays low until the end: what is missing or has another size moves everything behind it to another place.
- **Functions**: 13,930 of 15,393 are exact, 10 are written but not exact, 1,453 are not written. 1,178 of them are from the libraries that the original is linked with, such as the C runtime; 1,177 of those are exact.
- Not counted are the bytes that only align the next function or variable, and the tables that the linker makes.

</details>
<!-- /progress -->

A matching decompilation of the PC release of *LEGO Indiana Jones: The Original
Adventures* (GOG, 2008): C/C++ source that compiles with the original compiler (MSVC 2005 SP1)
into the exact bytes of the retail executable. Much of the engine code is adapted from
[saga-pc](https://github.com/opensagadev/saga-pc), the decompilation of *LEGO Star Wars: The
Complete Saga*, which shares its engine and compiler.

The goal is 100% matched code. `src/` compiles function by function and is
compared with the original. `make link` also makes a program of it, with a stand-in for each function and
variable that is still missing. It is not playable: it stops at the first missing function.

## Quick start

You need Linux (or WSL) and your own copy of the game.

```sh
git clone --recurse-submodules https://github.com/opensagadev/lij1
cd lij1
make setup                       # once per clone: compiler, SDK, wibo, Python packages, git hooks
. .venv/bin/activate             # in every new shell
make reference                   # saga-pc and saga, to port from
mkdir -p res/orig
cp /path/to/LEGOIndy.exe res/orig/   # your copy, from the GOG release (res/README.md)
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

The details are in [setup](https://github.com/opensagadev/decomp-tools/blob/main/docs/setup.md) and [the workflow](https://github.com/opensagadev/decomp-tools/blob/main/docs/workflow.md).

## Contributing

Read the [rules for a contribution](https://github.com/opensagadev/decomp-tools/blob/main/docs/workflow.md#rules-for-a-contribution) and the
[source rules](https://github.com/opensagadev/decomp-tools/blob/main/docs/source-rules.md) before your first change. They also apply to AI agents.
All other pages are listed in [docs/README.md](docs/README.md).

A function that is close but not exact is welcome too: `make proof` records it as such in
`matching.json`, and someone can finish it.

## Credits

This project stands on [saga](https://github.com/opensagadev/saga) and
[saga-pc](https://github.com/opensagadev/saga-pc) by [opensaga](https://opensaga.dev/), and on
[lb1](https://github.com/wasdhjklxyz/lb1), whose tools it started from.
[docs/credits.md](docs/credits.md) has the full list.

## License

Source is distributed under [GNU GPL version 3](LICENSE). This independent project does not
distribute the original game or its assets, which remain the property of their respective owners. It
is not affiliated with or endorsed by TT Games, Lucasfilm, or the LEGO Group.

The game has the open-source Ogg/Vorbis audio decoder built into it. Those sources are
downloaded into the ignored `src/lib/`, under their own license; see [where they come from](docs/game.md#ogg-and-vorbis).

# LIJ1

<!-- progress -->
<img src="docs/badges/exact.svg" alt="exact match: 45.248%" width="194" height="28"> <img src="docs/badges/functions.svg" alt="functions matched: 9,211 / 14,220" width="285" height="28"> [![build](https://img.shields.io/github/actions/workflow/status/opensagadev/lij1/build.yml?branch=main&style=for-the-badge&label=build)](https://github.com/opensagadev/lij1/actions/workflows/build.yml)

<details>
<summary>What the numbers mean, and more detail</summary>

- **Exact match**: 1,354,444 of 2,993,397 bytes of game code sit in functions that compile to the
  original's exact bytes. One differing instruction and the whole function does not count.
- **Functions matched**: by count, 9,211 of 14,220 game functions. Statically linked libraries are
  not counted.
- 0 more are written but not exact, 27 are not written but have a name, and
  4,982 have no name yet.
- Of the whole `LEGOIndy.exe`, 1,381,328 of 7,492,904 bytes (18.44%) come out of `src/`.
- What each number counts exactly: [docs/manifest.md](docs/manifest.md#what-is-counted).

</details>
<!-- /progress -->

**LIJ1** is a matching decompilation of the PC release of *LEGO Indiana Jones: The Original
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

The details are in [setup](docs/setup.md) and [the workflow](docs/workflow.md).

## Contributing

Read the [rules for a contribution](docs/workflow.md#rules-for-a-contribution) and the
[source rules](docs/source-rules.md) before your first change. They also apply to AI agents.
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
downloaded into the ignored `src/lib/`, under their own license; see [where they come from](docs/setup.md#ogg-and-vorbis).

# LIJ1

<!-- progress -->
<img src="docs/badges/exact.svg" alt="exact match: 41.442%" width="194" height="28"> <img src="docs/badges/functions.svg" alt="functions matched: 8,865 / 14,217" width="285" height="28"> [![build](https://img.shields.io/github/actions/workflow/status/opensagadev/lij1/check.yml?branch=main&style=for-the-badge&label=build)](https://github.com/opensagadev/lij1/actions/workflows/check.yml)

<details>
<summary>What the numbers mean, and more detail</summary>

- **Exact match**: 1,240,449 of 2,993,222 bytes of game code sit in functions that compile to the
  original's exact bytes. One differing instruction and the whole function does not count.
- **Functions matched**: by count, 8,865 of 14,217 game functions. Statically linked libraries are
  not counted.
- 0 more are written but not exact (stubs), 27 are not written but have a name, and
  5,325 have no name yet.
- Of the whole `LEGOIndy.exe`, 1,267,333 of 7,492,904 bytes (16.91%) come out of `src/`.
- What each number counts exactly: [docs/manifest.md](docs/manifest.md#what-is-counted).

</details>
<!-- /progress -->

**LIJ1** is a matching decompilation of the PC release of *LEGO Indiana Jones: The Original
Adventures* (GOG, 2008): C/C++ source that compiles with the original compiler (MSVC 2005 SP1)
into the exact bytes of the retail executable. Much of the engine code is adapted from
[saga-pc](https://github.com/opensagadev/saga-pc), the decompilation of *LEGO Star Wars: The
Complete Saga*, which shares its engine and compiler.

See [CONTRIBUTING.md](CONTRIBUTING.md) for setup and the workflow, and
[docs/README.md](docs/README.md) for the documentation and the tools.

The goal is 100% matched code. There is no playable build yet: `src/` compiles function by function
and is compared with the original, and does not link into a game.

## Credits

This project stands on [saga](https://github.com/opensagadev/saga) and
[saga-pc](https://github.com/opensagadev/saga-pc) by [opensaga](https://opensaga.dev/), and on
[lb1](https://github.com/wasdhjklxyz/lb1), whose tools it started from.
[docs/credits.md](docs/credits.md) has the full list.

## License

Source is distributed under [GNU GPL version 3](LICENSE). This independent project does not
distribute the original game or its assets, which remain the property of their respective owners. It
is not affiliated with or endorsed by TT Games, Lucasfilm, or the LEGO Group.

The game has the open-source Ogg/Vorbis audio decoder built into it. Those sources are in `src/lib/`,
under their own license; see [dependency provenance](DEPENDENCIES.md).

# Setup

How to get a working environment on Linux or WSL. Everything fetched lands inside the repository in
ignored directories (`toolchain/`, `ghidra/`, `build/`).

## The original executable

You supply it: `LEGOIndy.exe` from the GOG release. Copy it to `orig/` ([size and hash](../orig/README.md)); nothing
else from the install is needed. Other releases have a different file and do not pass `make verify`.

`make verify` compares it with `orig/checksum.sha1`, the only definition of "the binary". No tool
writes to `orig/`.

## Tools: with nix

`nix develop` has everything below, pinned by `flake.lock`.

## Tools: by hand

| tool | version | why |
|---|---|---|
| git, GNU make, coreutils, binutils | any | the repository, `make`, downloads |
| Python and `tools/requirements.txt` | 3.10 or later | the tools and the git hooks |
| [wibo](https://github.com/decompals/wibo/releases/tag/1.3.0) (`wibo-i686`, on `PATH` as `wibo`) | 1.3.0 | runs the Windows compiler |
| clang-format, clang-tidy | 21 | `make fmt`, `make check-source`; other versions format and find differently |
| llvm-objdump, llvm-ar, llvm-undname, clangd | 17 or later | reading objects, the editor |
| gdb | any | `tools/decomp.py c2trace` only |
| Ghidra and a JDK | 12.x, 25 | optional: the easiest way to read the original |

```sh
python3 -m venv .venv && . .venv/bin/activate && pip install -r tools/requirements.txt
```

Keep the environment active when you commit: the hooks run Python.

## The compiler

Visual C++ 2005 SP1: `cl.exe` 14.00.50727.762, with a static CRT.

`make setup` turns on the git hooks (`make hooks`) and gets the compiler (`make vc8`).

`make vc8` downloads into `toolchain/`: the compiler with its own headers and libraries
(`msvc8/`), and the August 2007 DirectX SDK (`dxsdk/`), the release of the `d3dx9_35.dll` the game imports.
The script is `vc8/setup.py` in `tools/decomp-tools`, and saga-pc gets the same compiler from it. It checks
every file against `vc8/toolchain.json` there. Compilers are not redistributable, so the repository has
hashes, never the files.

Set `LIJ1_TOOLCHAIN` to keep them elsewhere. The tools read `VC8`, `WINSDK6` and `DXSDK`, which `nix develop`
exports: set those too when you moved it.

### Flags

`CFLAGS` in `tools/match.py` is the one place: `/O2 /Oy /GS /EHsc /MT /Gd /Gy /Z7`. C files have no
`/EHsc`, and most of libvorbis is built with `/GS-` ([below](#ogg-and-vorbis)). Do not use
`/Zi`: it needs a helper process wibo cannot run.

## Shared tools

`tools/decomp-tools` is a submodule with the tools and compiler notes that several of these decompilations use. It is
pinned to a tag of [decomp-tools](https://github.com/opensagadev/decomp-tools); change a shared tool there, then move
the pin here.

## Reference source

`make reference` fetches the newest [saga-pc](https://github.com/opensagadev/saga-pc) (TCS for PC) and
[saga](https://github.com/opensagadev/saga) (TCS for Android), both GPL-3.0, into `build/reference/`. Run it again to
update them. Set `SAGA_PC` or `SAGA` to use a checkout you already have. `tools/decomp.py saga NAME|0xADDR` prints a
body, and `make new` inserts it; without them, both only know LIJ1. Copy, never include: our version has to
follow LIJ1's layouts.

## Ogg and Vorbis

The game links the Xiph Ogg and Vorbis libraries statically, so their code is part of what LIJ1 has to
match. Their sources are in the tree, unlike the compiler and the SDK.

| folder | release | archive sha256 |
|---|---|---|
| `src/lib/libogg/` | [libogg 1.1.3](https://downloads.xiph.org/releases/ogg/libogg-1.1.3.tar.gz) | `bae29e79fbc50bbedf1235852094b71c8c910a1ef0cd42fe4163b7b545630b65` |
| `src/lib/libvorbis/` | [libvorbis 1.2.0](https://downloads.xiph.org/releases/vorbis/libvorbis-1.2.0.tar.gz) | `6eb7040048e35448fe224fa3fd993eb4e49a905c57893886082f1674d43b0e73` |

Only the files the game needs are kept. They are the released files but for include paths and a header
that says so, and they are exempt from `make fmt`. The exe names
its version itself: `Xiph.Org libVorbis I 20070622` is 1.2.0. The licenses are in each folder's `COPYING`.

The libvorbis core is compiled with `/GS-`; `vorbisfile.c` and libogg use the game's flags
(`NO_GS` in `tools/match.py`). `lib/os.h` holds the one piece of inline assembly the checks allow,
pinned by hash in `tools/manifest.py`.

## Editor

`compile_flags.txt` makes clangd parse `src/` the way VC8 sees it. It needs `make vc8` first. On
nix, start the editor from `nix develop`: the usual wrapped clangd would find Linux's headers. clang is
stricter than MSVC 2005: `.clang-tidy` lists the warnings that code here still gives.

## Ghidra

Optional: `make new` and `make match` do not need it. By hand, `export GHIDRA_INSTALL_DIR=/path/to/ghidra`
and put the JDK's `javac` on `PATH`.

- `make ghidra-import` builds the project from scratch in `ghidra/` (30 to 60 minutes), seeded with what
  the repository knows: function starts, names, prototypes and types from `src/`, saga-pc's names
  (`_hint` on weak ones), and Function ID for the static CRT.
- `make ghidra-sync` brings an existing project up to date after a pull, and writes Ghidra's pseudo-C of
  every unmatched function to `build/ghidra-c/`, which `make brief` points to.
- `make ghidra` opens it with a plugin that colors the listing: green is matched, amber written but not exact, red not
  matched, blue library or compiler code, purple linker code. Its panel shows the source of what you
  click and steps to the next unmatched item. Change the colors under Edit > Theme (`color.lij1.*`).

Never open the GUI while one of the other targets runs: headless Ghidra holds the project lock.

## Repository layout

| path | contents |
|---|---|
| `src/` | the decompiled source ([which file](source-rules.md#which-file)) |
| `config/` | the manifest, names and other data ([manifest.md](manifest.md#files)) |
| `tools/` | [the tools](tools.md) |
| `docs/` | [the documentation](README.md) |
| `orig/` | your copy of the executable (ignored) |
| `toolchain/`, `ghidra/`, `build/` | fetched or generated, ignored. `rm -r build` is always safe |

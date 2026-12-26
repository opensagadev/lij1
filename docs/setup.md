# Setup

How to get a working environment on Linux or WSL. Everything fetched lands inside the repository in
ignored directories (`toolchain/`, `ghidra/`, `build/`).

## The original executable

You supply it: `LEGOIndy.exe` from the Steam release (app 32330). Steam ships it wrapped, so unpack it
first and copy the result to `orig/` ([orig/README.md](../orig/README.md)). Nothing else from the
install is needed. Other distributions are different builds and do not work.

`make verify` compares it with `orig/checksum.sha1`, the only definition of "the binary". No tool
writes to `orig/`.

## Tools: with nix

`nix develop` has everything below, pinned by `flake.lock`.

## Tools: by hand

| tool | version | why |
|---|---|---|
| git, GNU make, curl, coreutils, binutils | any | the repository, `make`, downloads |
| Python and `tools/requirements.txt` | 3.10 or later | the tools and the git hooks |
| [wibo](https://github.com/decompals/wibo/releases/tag/1.3.0) (`wibo-i686`, on `PATH` as `wibo`) | 1.3.0 | runs the Windows compiler |
| p7zip, msitools, cabextract, unzip | any | unpack the compiler and SDK |
| clang-format | 21 | `make fmt`; other versions format differently |
| llvm-objdump, llvm-ar, llvm-undname, clangd | 17 or later | reading objects, the editor |
| gdb | any | `tools/decomp.py c2trace` only |
| Ghidra and a JDK | 12.x, 25 | optional: the easiest way to read the original |

```sh
python3 -m venv .venv && . .venv/bin/activate && pip install -r tools/requirements.txt
```

Keep the environment active when you commit: the hooks run Python.

## The compiler

Visual C++ 2005 SP1: `cl.exe` 14.00.50727.762, with a static CRT.

- `make vc8` (`tools/vc8.sh`) downloads 1.2 GB from Microsoft: the *Windows SDK Update for Windows
  Vista*, whose compilers are the SP1 ones. It extracts and verifies the compiler, CRT and Windows SDK.
- `make dxsdk` (`tools/dxsdk.sh`) downloads 469 MB: the August 2007 DirectX SDK, the release of the
  `d3dx9_35.dll` the game imports. Microsoft no longer hosts it, so it comes from the Internet Archive and is
  refused unless its SHA-1 is the one Microsoft published.

They land in `toolchain/`; set `LIJ1_TOOLCHAIN` to keep them elsewhere. The tools read `VC8`, `WINSDK6`
and `DXSDK`, which `nix develop` exports: set those too when you moved it. `tools/compiler.sha256` pins
every binary that matters. Compilers are not redistributable, so the repository has hashes, never the
files. The one file not from Microsoft is `msvcr80.dll`, Wine's build of it: Microsoft's own does not
load under wibo.

### Flags

`CFLAGS` in `tools/match.py` is the one place: `/O2 /Oy /GS /EHsc /MT /Gd /Gy /Z7`. C files have no
`/EHsc`, and most of libvorbis is built with `/GS-` ([DEPENDENCIES.md](../DEPENDENCIES.md)). Do not use
`/Zi`: it needs a helper process wibo cannot run.

## Shared tools

`tools/decomp-tools` is a submodule with the tools and compiler notes that several of these decompilations use. It is
pinned to a tag of [decomp-tools](https://github.com/opensagadev/decomp-tools); change a shared tool there, then move
the pin here.

## Reference source

`ref/saga-pc` (TCS for PC) and `ref/saga` (TCS for Android) are submodules, both GPL-3.0, pinned to a
commit. `make hooks` keeps them in step on every pull. `tools/mapping/saga.py NAME|0xADDR` prints a
body, and `make new` inserts it. Copy, never include: our version has to follow LIJ1's layouts.

`fatal: gitfile does not point to a valid repository: ref/...` after a pull means a submodule was set
up halfway. For `ref/saga-pc`: `rm ref/saga-pc/.git && rm -r .git/modules/ref/saga-pc && git submodule
update --init`.

## Editor

`compile_flags.txt` makes clangd parse `src/` the way VC8 sees it. It needs `make vc8 dxsdk` first. On
nix, start the editor from `nix develop`: the usual wrapped clangd would find Linux's headers. clang is
stricter than MSVC 2005, so a few red squiggles in code that matches are expected.

## Ghidra

Optional: `make new` and `make match` do not need it. By hand, `export GHIDRA_INSTALL_DIR=/path/to/ghidra`
and put the JDK's `javac` on `PATH`.

- `make ghidra-import` builds the project from scratch in `ghidra/` (30 to 60 minutes), seeded with what
  the repository knows: function starts, names, prototypes and types from `src/`, saga-pc's names
  (`_hint` on weak ones), and Function ID for the static CRT.
- `make ghidra-sync` brings an existing project up to date after a pull, and writes Ghidra's pseudo-C of
  every unmatched function to `build/ghidra-c/`, which `make brief` points to.
- `make ghidra` opens it with a plugin that colors the listing: green is matched, amber a stub, red not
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
| `ref/` | saga and saga-pc, for reference |
| `toolchain/`, `ghidra/`, `build/` | fetched or generated, ignored. `rm -r build` is always safe |

# What is particular about LIJ1

LIJ1 is built on the engine of *LEGO Star Wars: The Complete Saga* with the same compiler, Visual C++ 2005 SP1. Much of `src/` comes
from [saga-pc](https://github.com/opensagadev/saga-pc), its decompilation, and from
[lb1](https://github.com/opensagadev/lb1), that of *LEGO Batman*. Run `make reference` after `make setup`.

## Port whole files first

`tools/decomp-tools/decomp.py port --list` ranks saga-pc's source files by how much of LIJ1 they already reproduce, and
`tools/decomp-tools/decomp.py port FILE` ports one: every function in it that compiles to LIJ1's bytes, with the types, globals and headers they
need. It reads the original. The steps of [the workflow](https://github.com/opensagadev/decomp-tools/blob/main/docs/workflow.md#one-function) are for what is left.

saga-pc's bodies are for another game with the same compiler, [saga](https://github.com/opensagadev/saga)'s for another compiler too:
both are starting points. [mapping/coverage.md](mapping/coverage.md) says what lb1 has, and `config/lb1-map.tsv` lists it per function.
That file is the result of a one-time comparison, and nothing rebuilds it.

## Files

The tree under `src/` follows saga-pc's: `nu2api/` is the engine, `gameapi/` the shared game layer, `legoapi/` and `legogame/` the
game, `editor/` the built-in editor and `lib/` third-party code. Files ported from lb1 keep its paths, with its `batman/` under
`legogame/`; their headers are in `lb1/`. Use the name of saga-pc's file for a function, checked against its neighbours in address
order and [the link map](mapping/linkmap.md).

## Names and types

- `lb1x<address>` in a name is an address in *LEGO Batman*, for something ported from lb1 whose place in LIJ1 is not known. Once it
  is, rename it to the LIJ1 address or, with evidence, to a real name.
- Code ported from lb1 can carry that game's names (`Batman_...`). They say where the body is from, not what LIJ1 called it.
- Headers copied whole from saga-pc or lb1 carry their layouts. Only a member that a matched function uses is proven for LIJ1.

## Ogg and Vorbis

The game links libogg 1.1.3 and libvorbis 1.2.0 statically, so their code is part of what LIJ1 has to match. The exe names the
version itself: `Xiph.Org libVorbis I 20070622` is 1.2.0. [Setup](https://github.com/opensagadev/decomp-tools/blob/main/docs/setup.md#third-party-code) says where the sources come from. The
libvorbis core is compiled with `/GS-`; `vorbisfile.c` and libogg use the game's flags (`EXCEPTIONS` in `tools/settings.py`). The
licenses are in each folder's `COPYING` in `src/lib/`.

## Shaders

The exe holds 120 compiled Direct3D shaders. Their HLSL is in `src/nu2api/nu3d/shaders/`, mostly as in lb1;
`tools/decomp-tools/decomp.py shaders check` compiles it with Microsoft's compiler of the time (`d3dx9` in `LIBRARIES`) and
compares the bytes. The text that the materials' shaders are built from at run time is `src/nu2api/nu3d/shader_source_unk.c`.

## The linked program

`build/LEGOIndy.exe` needs the game's `binkw32.dll` beside it to start.

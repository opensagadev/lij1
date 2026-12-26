# Credits and sources

Things this project leans on that it did not produce. Add to it when you use
something new.

## Symbol donors

None yet. The Feral Interactive macOS port may ship unstripped; check the TT
modding wiki's [Debug symbols](https://ttmodding.fandom.com/wiki/EXE_file)
section. Until then names come from saga-pc, strings and RTTI.

## Other decompilations of the same engine (Nu2 / "nu2api")

Read for conventions, struct names and workflow; do not copy code without
checking the licence and the engine revision.

- **saga** - LEGO Star Wars: The Complete Saga (Android x86), matching decomp,
  GPL-3.0. https://github.com/opensagadev/saga . Same class names as our RTTI
  (`NuSSAOFilter`, `NuDeferredFilter`, `NuPostFilterGen`...),
  `src/nu2api/{nucore,nu3d,numath,nusound,nufile}` layout, `nupad.cpp`.
- **saga-pc** - LEGO Star Wars: The Complete Saga (PC), matching decomp with
  our compiler, GPL-3.0. https://github.com/opensagadev/saga-pc . The
  `ref/saga-pc` submodule: bodies, names, VC8 compiler notes, and the
  permuter ported into `tools/`.
- **lb1** - LEGO Batman: The Videogame (PC), matching decomp with our
  compiler, GPL-3.0. https://github.com/wasdhjklxyz/lb1 . This repository
  started as a copy of its tools, and the pages in `docs/compiler/` are mostly
  its findings. Its matched source is a second twin to port from.
- **matohero** - BIONICLE Heroes (PC 2006, MSVC 7.1).
  https://github.com/ChristopherJMiller/matohero . Closest workflow analogue:
  pairs PC functions with PS2-prototype symbols by strings, call order, link
  order and features.
- **lsw1-decomp** - LEGO Star Wars (GameCube).
  https://github.com/ellierocks/lsw1-decomp . Another Nu2 naming reference;
  the conventions it documents: `Nu{Subsystem}{Verb}` functions,
  `nu{name}_s` engine structs, `NU{NAME}_s` game structs, `u8/s8/u16/s16/
  u32/s32/f32/f64` types.
- **crashwoc-decomp** - Crash: Wrath of Cortex (GC/PS2), the first Nu2 game.
  https://github.com/denzi-gh/crashwoc-decomp

## Engine and format documentation

- TT modding wiki: https://ttmodding.fandom.com/wiki/Engine (GSC, GHG,
  glossary, the "Holy Trinity" of moddable Nu2 LEGO games).
- TTGames-Explorer-Rebirth (DAT/GHG/GSC):
  https://github.com/AcK77/TTGames-Explorer-Rebirth
- Bionicle Heroes PS2 prototype with ELF symbols, `.mdebug` and a linker
  map, the authority on original TT names and types for the 2006 engine:
  https://hiddenpalace.org/Bionicle_Heroes_(Sep_4,_2006_prototype) ,
  parsed with https://github.com/chaoticgd/ccc .

## Tooling

- Ghidra (NSA), ReVa (cyberkaida), ghidra-delinker-extension (boricj),
  wibo (decompals), objdiff (encounter), reccmp (isledecomp; the annotation
  grammar), Steamless (atom0s) - the unpacker that produced our target,
  encounter/winedll (Wine's msvcr80 build).

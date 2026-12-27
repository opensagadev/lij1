# Source rules

This page owns the rules for how source is written. Other documents link here and do not restate them.

## Goal

Source that plausibly is the original and compiles to identical code. When a function differs, find out
why and what the original most likely looked like. Do not coax the compiler.

## Names and addresses

`config/symbols.csv` says which address of the original each function and variable has. `src/` has no addresses above
its functions. One row per name:

```
address,symbol,size,ctype,unit
0x00445a10,_AI_GetMaxGizmos,6,,gameapi/ai_unk.cpp
```

- `symbol` is the linker's name, `file.cpp:name` for a file-local one, so the row also covers code the compiler
  generates, such as ``FadeBase::`scalar deleting destructor'``. A function that `src/` has carries its `size`.
- `make new` and `tools/decomp.py tiny` add the rows of what they write. For a function you wrote by hand:
  `tools/decomp.py symbols --set 0x00445a10 _AI_GetMaxGizmos`.
- After a rename, a changed signature or a move to another file, run `tools/decomp.py symbols`: it updates the rows.
- Search the file for the address before you write a function.
- `matching.json` says which functions are exact. `make proof` writes it; never edit it by hand.
- A body that does not compile yet stays in `#if 0` below `// TODO LEGOINDY 0x...`. It has no linker name, so it gets
  no row.
- A function without a row has no known address in LIJ1: a helper that the functions around it need.
- A body ported from another project says so above it: `// from saga-pc legogame/hub.cpp`.

## Which file

The tree under `src/` follows saga-pc's: `nu2api/` is the engine, `gameapi/` the shared game layer,
`legoapi/` and `legogame/` the game, `editor/` the built-in editor and `lib/` third-party code.
Files ported from lb1 keep its paths, with its `batman/` under `legogame/`; their headers are in `lb1/`.

The linker lays one source file out in one address range, so the functions of a file must not
interleave with another file's; `make check` fails with `LAYOUT` when they do. `make new` picks the
file. By hand, use the name of saga-pc's file, checked against the neighbours in address order and
[mapping/linkmap.md](mapping/linkmap.md). If nothing pins it, use `unk_<addr>.cpp` and move the
function when evidence arrives.

Functions stay in address order within a file.

## Names

- Use a name only with evidence for it: saga-pc's byte match, a string, RTTI.
- Otherwise describe what the code provably does and keep the address in the name
  (`SetUnk0095e230`, `struct Unk0051e910`). Unknown globals are `g_unk<address>`, unknown functions
  `FUN_<address>`. Never invent a plausible name; that is how wrong names become permanent.
- The checks read the address out of such names, so it has to be right.
- `lb1x<address>` in a name is an address in *LEGO Batman*, for something ported from lb1 whose place in
  LIJ1 is not known. Once it is, rename it to the LIJ1 address or, with evidence, to a real name.
- Code ported from lb1 can carry that game's names (`Batman_...`). They say where the body is from,
  not what LIJ1 called it.

## Types

- Declare only the fields you have evidence for and pad the rest (`unsigned char pad_04[0x24]`), with
  the offset in a comment.
- Headers copied whole from saga-pc or lb1 carry their layouts. In those, only a member that a matched function uses
  is proven for LIJ1; correct the header when LIJ1's code disagrees, and run a full `make match`.
- Access fields by name, never through a byte-offset cast, once the struct is known.
- Declare a function everywhere the way it is defined.
- Write globals that the original zero-initialized with an explicit `= 0` or `= {0}`.

## Allowed, with no marker

- Local declarations in any order, extra locals, unused locals.
- A cast that changes the generated code.
- Flipped comparisons, another statement order, any ordinary loop form, a helper call instead of open
  code.
- `volatile` on data that really is shared between threads or that the sibling source declares so.
  Name the evidence in a comment.
- `goto` for a shared cleanup or exit path.
- An `__declspec(noinline)` or a caller with no row in `config/symbols.csv` on a *stand-in* for code that is not written yet, when a
  static needs its real callers to compile the same. It goes when the real code arrives.

## Banned, also when it would make a function exact

- Inline assembly, `_emit`, `naked`, custom code sections. CI refuses them; the exceptions are pinned
  one by one in `tools/manifest.py` ([manifest.md](manifest.md#asm)).
- A new `goto` that shapes control flow, `register`, branch hints.
- Pragmas and per-function compiler flags.
- Extra blocks `{ }`, doubled parentheses or no-effect statements that only steer the compiler.
- `volatile` without evidence.
- `__forceinline` or `noinline` on a real function to force an inlining decision.
- A stand-in that does something the real code does not.

A function that matches only with one of these stays inexact. When a spelling is ordinary C but you
have no evidence it is the original's, say so: `// Exact, but this spelling is a guess: ...`.

## Spelling

`make fmt` formats `src/` with [.clang-format](../.clang-format). Never write `// clang-format off`; only the
third-party files in `src/lib/` have it.

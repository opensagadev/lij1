---
name: lij1-decomp
description: "How to make a LIJ1 function match retail: pick a function, port or write it, find why its code differs, fix the source, prove it, record it. Use it for any matching work in this repository: a function that is not exact, a batch of functions, 'continue matching', the todo list, reading a func.py why, fingerprint or c2trace result, a make proof or make check failure, or briefing a matching worker."
---

# Matching a LIJ1 function

The goal is source that plausibly is the original and that VC8 compiles to identical code. An honest
"not exact, and here is why" is a good result.

[AGENTS.md](../../../AGENTS.md) (commits, proof, clutter) and
[docs/source-rules.md](../../../docs/source-rules.md) (names, files, allowed and banned source) apply
throughout. Read both first if they are not in your context. Run every command from the repository root.

Matching needs `orig/LEGOIndy.exe` and the toolchain ([setup](../../../docs/setup.md)). If one is missing
and you cannot supply it, say so and stop. Do not write "should match" changes that nobody measured.

Time goes into turns: every look at one thing is a round trip that sends your whole context again. So: one
command per step, everything independent in one response, and long output cut with `head` or a line range.

## Once per clone

```
make match                 # builds every object; without it call targets go unchecked
tools/decomp.py twinmap           # pairs every open function with its saga-pc twin (needs ref/saga-pc)
tools/decomp.py siblings          # pairs every inexact function with our own most similar matched function
```

The results are in `build/`, never committed. Run `tools/decomp.py siblings` again after a
pull, `twinmap` when the `ref/saga-pc` pin moves.

In a git worktree the exe, the toolchain and the submodules are missing. Run
`git submodule update --init tools/decomp-tools` there too.
`tools/func.py` finds the main checkout's by itself; for the other tools:

```
main=/path/to/the/main/checkout
export EXE=$main/orig/LEGOIndy.exe LIJ1_TOOLCHAIN=$main/toolchain SAGA_PC=$main/ref/saga-pc
nix develop
```

## The loop

`tools/func.py` puts each step in one call. It works from any directory, and
starts `nix develop` itself if it has to.

| Step | Command |
|---|---|
| everything to know before writing: name, calls, globals and how `src/` declares them, the file and its types, the note, the twin's body, where the twin differs, disassembly; `--body` adds the body `src/` has now | `tools/func.py row 0x...` (several addresses at once for small ones) |
| types, functions, globals and macros by name, whole | `tools/func.py def src/FILE NAME NAME...` |
| score, structure, the differing spots grouped by source line, in under 40 lines (`--all`: every one) | `tools/func.py why 0x...` |
| the original's instructions from one offset to another | `tools/func.py asm 0x... [FROM [TO]]` |
| before you commit: manifest, call targets, format | `tools/func.py end src/FILE...` |

1. `row`. If its last line names more pages, fetch them all in one response.
   Then one response with every other lookup you need.
2. Write the function, in address order in the file. The twin decides how:
   - ratio 0.85 or more: port its body. Statement order is nearly the same;
     struct offsets, constants and extra parameters differ, and `row` lists
     those spots. Such functions close about nine times in ten.
   - 0.7 to 0.85: use its structure only.
   - lower: check that it is the same function before you trust it.
   - `NOT exact in their game either`: some spelling in the twin is wrong too.
3. Edit and run `why` in the same response. One hypothesis per round. Keep the
   change if the distance falls, or if it stays and the score rises; put back a
   change that raises the distance, whatever the score did. From the second round
   `why` says first which spots are gone, new or changed, and marks them `!`.
   Spots that are one register rename or one stack slot shift share a line. It
   checks call targets and globals only when both sides have the same number of
   instructions.
4. `why` says `STOP` when the rounds no longer help: leave it as it is, write a
   note of at most three tagged lines, take the next function. Rows worked on
   past that point cost half of one run and almost none closed.

### What to fix first

Later differences follow from earlier ones, so go in this order:

1. calls: one too few is often an inline you wrote out, one too many an inline
   the original expanded
2. branches and returns
3. reads and writes of fields and globals
4. stack frame and saved registers
5. register choice and instruction order

Wrong targets come before all of it: `tools/decomp.py targets 0x...` finds the
`0.1` that should be `0.1f`, the swapped callee, the swapped global. The score
does not see them.

## Almost there

For a function above about 85%, where only registers, slots or order are left:

- `tools/func.py puzzle 0x...`: our body, its spots, wrong targets, and matched
  functions that have the original's instructions at each spot, with the
  source that made them (`tools/decomp.py like`). Copy that spelling. From an exact
  sibling, copy all its forms at once: forms that look like "no gain" on
  their own can close a function together.
- `tools/decomp.py spell 0x... <<'E'`: scores many spellings in one call, and every
  combination of them, mostly in one compile. Put ten ideas in one call, not
  one idea in ten. `--show N` prints row N's differing instructions. Five
  calls without a gain: stop.
- `tools/decomp.py statics src/FILE`: tries the file's `extern` globals as defined
  here or `static`. VC8 orders loads and stores by that. `EXACT` with nothing
  lost is a match.
- `tools/decomp.py permute 0x...`: run it unattended, after you are done.
  `tools/decomp.py permute --all` sweeps every inexact function with edits that have closed a
  function before. Higher scores can change behaviour or store order: check
  every gain against the disassembly before believing it.

Then the page in `tools/decomp-tools/notes/` for the kind of diff
([index](https://github.com/opensagadev/decomp-tools/blob/main/notes/README.md)), first
[`near-miss.md`](https://github.com/opensagadev/decomp-tools/blob/main/notes/spots/near-miss.md).
Pages are long: read its "start here" list, and `grep` for the rest.

## Register arguments

A `static` whose callers are all in its file can take arguments in any
register. When a call site or a function's entry shows that, and the other side
is in another file:

- **We call it**: put a `static` copy without a row in `config/symbols.csv` of the callee above the
  caller and call that. It must not get inlined; `__declspec(noinline)` if it
  does.
- **It is ours, its caller is not here**: make it `static` and put
  `Unk_InlineUser_<addr8>`, also without a row, below it that calls it the way the real
  caller does. `grep -rn Unk_InlineUser src` has examples.

[`calling-conventions.md`](https://github.com/opensagadev/decomp-tools/blob/main/notes/spots/calling-conventions.md) has the rest.

## Picking work

- `make next`, or `make todo` for the whole list. Unwritten functions pay more than written ones that were
  already tried, and those with a saga-pc twin at 0.85 or more (`build/sagapc-map.tsv`) pay most.
- `tools/decomp.py fuzzy | sort -k2 -rn` lists every inexact function, closest first. Skip those whose
  `docs/functions/` note names a blocker.
- Do not write one-line functions by hand. `tools/decomp.py tiny` writes getters, setters and forwarding calls
  from their bytes. If you see many small ones that look alike, add the shape to `SHAPES`.
- A name from saga-pc is evidence, not proof. When the bytes contradict it, do not land the function
  under it: write the note and go on.

## Prove and record

1. Not exact: write a note. `make proof` records the state. Tag each line of a note `[confirmed]`,
   `[likely]`, `[guess]` or `[open]`.
2. `make proof`, and commit what it wrote with your change.
3. A habit that closed functions in two places belongs in the shared notes, `notes/` of
   [decomp-tools](https://github.com/opensagadev/decomp-tools), with an address that proves it. Open a pull
   request there.

## Several agents at once

- One owner per source file: two agents in one file undo each other. A worktree for each.
- Small functions in batches of up to eight; one agent per function above about 800 B. A fresh agent is
  cheaper than a long one. Smallest first within a batch: that teaches the file's types.
- Give each agent this page, its addresses and its files. Nothing else to edit: no headers, no `tools/`.
- Read each batch's diff and run `make proof` yourself before you commit it. Revert what was added only
  to steer the compiler.
- Stop after a round that matches nothing.

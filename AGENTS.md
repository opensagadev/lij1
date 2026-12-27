# AGENTS.md

## Goal

Write source that plausibly is the original and compiles to identical code with VC8. No hacks: a
function that matches only with a banned form stays inexact, and is recorded so.

## Before you start

- For matching work, use the `lij1-decomp` skill. If your tool does not list it, read
  [.claude/skills/lij1-decomp/SKILL.md](.claude/skills/lij1-decomp/SKILL.md); it owns the matching loop.
- Read [docs/source-rules.md](docs/source-rules.md) before you edit `src/`. It owns the source-form
  rules. [docs/README.md](docs/README.md) lists the other pages: open the one your task needs.
- Merge the current `main` into your branch, and look at the open pull requests, so you do not redo work.
  Then run `git submodule update --init tools/decomp-tools`: `make proof` and the matching tools need it.
- Run a full `make match` once per clone. Before that, `make match FUNC=...` cannot check which global
  or callee you used.

## Decide or ask

- Decide matching questions yourself by the goal above, and say in the commit what you chose.
- Ask the owner first for: a new exception in `tools/manifest.py` (`ASM`, `ALLOWED`, `LAYOUT_EXEMPT`) or
  `config/unchecked.tsv`, a rewrite of someone else's branch, or deleting files that you did not create.

## Names and types

- A name comes from evidence: saga-pc's byte match, a string, RTTI. Never invent a plausible one. A
  name the bytes contradict is wrong, whatever its source: leave the function out and write down why in
  `docs/functions/<addr>.md`.
- saga-pc being "exact" means it matches *its* game. Compare LIJ1's disassembly with the body before
  you trust it.
- Declare only the struct fields you have evidence for. After a change to a shared header, run a full
  `make match`.

## Before every commit

- `make proof` must pass for a change to source, `config/` or the tools. For a change to `src/`, `make check-source` must
  pass too: CI runs it. Commit `config/symbols.csv`, `matching.json`, the README numbers and `docs/badges/` as
  `make proof` writes them.
- Never lose a matched function silently, and never report a check as passed that you did not run.
- Commit through the hooks, never with `--no-verify`.
- A function that matches now must not keep a note that says it is stuck: delete the note, or keep what
  still holds and add `- [confirmed] matched: <what did it>`.

## Do not clutter the repository

- No new tool or script for a one-off job: keep scratch scripts outside the repository.
- No test files, harnesses or CI steps: `make match` and `make check` are the tests.
- No new documentation page, except a `docs/functions/<addr>.md` note. No session log, date, or count a
  command can print, in any document: they go stale at once. A new compiler finding goes into the
  shared notes (`notes/` of [decomp-tools](https://github.com/opensagadev/decomp-tools)), under the symptom it
  explains, with the function it was measured on.
- Never write to `orig/`. Nothing from `orig/`, `build/`, `toolchain/` or `ghidra/`, no third-party
  binaries and no disassembly in a commit.
- Generated files in `config/` are written by `make refresh`, never by hand
  ([docs/manifest.md](docs/manifest.md#generated-and-committed)).
- Do not reformat or rename outside your task. Delete what your change makes dead.

## Commits

Add yourself as co-author with one trailer at the end of every commit message, naming the model that did
the work, for example `Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>`. Use your own model name.
Keep the human author as the commit author.

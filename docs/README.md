# Documentation

[CONTRIBUTING.md](../CONTRIBUTING.md) is the entry point; AI agents also follow
[AGENTS.md](../AGENTS.md) and, for matching,
[the matching skill](../.claude/skills/lij1-decomp/SKILL.md). [source-rules.md](source-rules.md) owns the
rules for how source is written.

## Getting started

- [setup.md](setup.md): system packages, the executable you supply, the pinned toolchain and its flags,
  the Ghidra project, and the repository layout.
- [workflow.md](workflow.md): the steps for one function, and proving a change with `make proof`.
- [ci-checks.md](ci-checks.md): what CI enforces, the message each check prints and what to do about it.
- [tools.md](tools.md): the tools, what each does and when to use it.
- [manifest.md](manifest.md): how matches are checked without the game, what the README numbers count,
  and which files are generated from what.

## Compiler: why code matches or not

The [compiler notes](https://github.com/opensagadev/decomp-tools/blob/main/notes/README.md) are shared
with the other games, here under `tools/decomp-tools/notes/`: look up what your diff shows, and open that one
page. The addresses in them are the other games': what the compiler does carries over, a layout or a name does
not.

## Mapping: what is where in the executable

- [mapping/recon.md](mapping/recon.md): facts about the binary: packing, sections, entry point.
- [mapping/linkmap.md](mapping/linkmap.md): source files the executable names, by address (generated).
- [mapping/coverage.md](mapping/coverage.md): how much of LIJ1 the sibling games already have.

## Functions

`functions/<addr>.md` is a note on one function that is stuck or was hard: what was tried, and what
blocks it. `make brief` prints it.

[DEPENDENCIES.md](../DEPENDENCIES.md) describes the bundled Ogg/Vorbis sources, and
[credits.md](credits.md) the projects and sources LIJ1 leans on.

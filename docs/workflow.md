# Workflow

The rules for the source you write are in [source-rules.md](source-rules.md).

Start with whole files: `tools/mapping/port.py --list` ranks saga-pc's source files by how much of LIJ1 they
already reproduce, and `tools/mapping/port.py FILE` ports one. The steps below are for what is left.

1. **Pick.** `make next` lists the named functions most ready to match, and why. `make todo` writes the
   whole list, by subsystem, to `build/todo.md`.
2. **Look.** `make brief FUNC=0x...` prints what is known: name and where it is from, file, callers and
   callees, globals, the sibling games' bodies, and the note in `docs/functions/`.
   `tools/func.py row 0x...` adds the types in the file and the disassembly.
3. **Write.** `make new FUNC=0x...` picks the file, inserts saga-pc's body if it has one (else saga's),
   compiles it and compares. Without a body it leaves a TODO with the name. Without `FUNC` it picks a
   small one at random. Runs of one-line getters and setters are written by `tools/decomp.py tiny`.
4. **Compare.** `make match FUNC=0x...` prints original and recompiled side by side, `!` on the lines
   that differ; `make match-v` does so for a match too. `tools/func.py why 0x...` gives the score, what
   to fix first, and the source lines behind each difference. The order of fixes is in
   [the matching skill](../.claude/skills/lij1-decomp/SKILL.md); the technique is in
   [the compiler notes](https://github.com/opensagadev/decomp-tools/blob/main/notes/README.md).
5. **Settle.** Exact: `// FUNCTION:`. Not exact: `// STUB:`, and a short `docs/functions/<addr>.md` with
   what you tried and what blocks it.
6. **Prove.** Run `make proof` and commit what it wrote with your change.

The executable decides identity, constants, layouts and control flow. saga-pc's bodies are for another
game with the same compiler, saga's for another compiler too: both are starting points.

## Proving a change

`make proof` formats `src/`, compares every annotated function with the executable
(`tools/match.py`), checks them against the manifest as CI does, and writes the numbers into the README
and `docs/badges/`. The log of the comparison is `build/match.log`.

The parts, when you need one:

| run | what it checks | needs |
|---|---|---|
| `make check` | every `// FUNCTION:` against [the manifest](manifest.md). CI runs this one, and its answer is the final one | VC8 |
| `make match` | the same against the real bytes, with a diff, and what each relocation points at | VC8, exe |
| `tools/reloccheck.py` | also the initial value of every variable those relocations point at | VC8, exe |
| the pre-commit hook | format, `make match` and `make check` on the staged files; everything when a header is staged | VC8, exe |

There is no third state between `// FUNCTION:` and `// STUB:`. A stub that behaves correctly is a stub.

## When something bigger changes

| what changed | what to do | what catches a miss |
|---|---|---|
| a shared header or struct layout | a full `make match` | `DIFF` for each function that no longer matches |
| a function moves to another file | move it with its annotation | `LAYOUT`, if the files' address ranges now cross |
| a real name turns up | rename it in `src/`; for an unwritten function, add it to `config/confirmed.txt` | |
| a name is proven wrong | add the address to `config/rejected.txt` with the reason, then `make refresh` | |
| Ghidra missed a function | annotate it; if `make check` says `no manifest entry`, add it to `config/starts.txt`, then `make refresh` | `make check` fails until the manifest has it |
| a stub becomes exact | change the annotation and delete its note | `LINT`, naming the note |
| matched code outside the counted ranges | add the range to `GAME` in `tools/progress.py`, then `make refresh` | `make progress` prints `NOT COUNTED` |

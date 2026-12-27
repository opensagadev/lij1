# What CI checks

CI has no copy of the game. [check.yml](../.github/workflows/check.yml) runs four steps on every pull
request and every push to `main`:

| step | rule | run locally |
|---|---|---|
| `format` | `src/` follows [.clang-format](../.clang-format) | `make fmt` fixes it, `make fmt-check` checks |
| `matches` | every function that `matching.json` does not call `different` compiles to what [the manifest](manifest.md) recorded, and the rules below hold | `make check` |
| `matching.json` | it fits `config/symbols.csv` | `make proof` writes it, `tools/decomp.py results --check` checks |
| `README numbers` | the README and `docs/badges/` show the current numbers | `make proof` writes them, `tools/progress.py --check` checks |

## What `make check` prints

- `DIFF <addr> <name>: ...`: the bytes or a relocation target disagree with the manifest. `make match
  FUNC=0x<addr>` shows the difference; if a new function will not match, `make proof`
  records it as `different`.
- `DIFF ... no manifest entry`: the manifest does not know the function start. Add it to
  `config/starts.txt` and run `make refresh`.
- `LAYOUT ...`: the matched functions of two files interleave. `make brief FUNC=0x<addr>` names the file
  a function belongs in.
- `DUP ...`: the function or address is already defined at the place named. Edit that one; never give one
  address a second function.
- `LINT <file>: ...`: a rule about a file, listed here. The line says the fix.

## What `LINT` refuses

- Inline asm, `_emit`, `naked` and custom code sections in `src/`.
- `#line`, symlinks, odd file names, and includes from outside `src/` and the toolchain.
- A `docs/functions/` note for a function that matches now, unless a `[confirmed]` line in it says so.

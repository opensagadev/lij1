#!/usr/bin/env python3
"""Progress: how much is matched, and the todo list, all derived from src/.

    tools/progress.py            print the summary. Reads tracked files only, so
                                 it prints the same with or without the exe
    tools/progress.py --readme   write the numbers into README.md and
                                 docs/badges/ (make proof)
    tools/progress.py --check    fail when README.md or docs/badges/ do not have
                                 today's numbers (CI)
    tools/progress.py --todo     write build/todo.md: every named function that
                                 is not matched yet (make todo)
    tools/progress.py --refresh  (make refresh) first re-measure sizes.tsv and
                                 fuzzy.tsv against the exe, with VC8. The only
                                 thing that writes them
    tools/progress.py --functions DUMP   (make refresh) rewrite functions.tsv
                                 from ghidra's dump (make ghidra-import, make
                                 fid): its rows in GAME

Inputs (all tracked, so this works on a fresh clone, without the exe):
  config/functions.tsv      every function ghidra found in game code (GAME)
  config/sizes.tsv          sizes of annotated functions where ghidra has none
                            or not the real one
  config/manifest.tsv       the least length each function can have
  config/fuzzy.tsv          stub fuzzy %, keyed by source sha1
  config/confirmed.txt      names checked by hand
  config/sagapc-names.csv   names saga-pc's byte matches give the rest
                            (tools/decomp.py sagapc_match --names)
  config/link.tsv           how much of the whole exe src/ produces, per area
                            (tools/decomp.py linkstat)
  docs/mapping/linkmap.md   leaked source-file anchors
  src/**                    // FUNCTION: / // STUB: annotations
  ref/saga/src (optional)   marks todo items that already have a saga body
  ref/saga-pc/matching.json (optional) the same for saga-pc, with its status

Library functions (FID/EH-named by ghidra) are excluded from the denominator.
"""
import bisect, csv, hashlib, json, os, re, sys
from collections import defaultdict
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MODULE = "LEGOINDY"
ANNOT = re.compile(r"//\s*(FUNCTION|STUB|SYNTHETIC):\s*" + MODULE + r"\s+0x([0-9a-fA-F]+)")
# Game code in .text (docs/mapping/recon.md), measured from the first Ghidra pass:
# game code up to 0x7126AA, then the CRT block (FID named 681 of its
# functions; the ~166 unnamed ones are CRT helpers too), a padding gap, then
# game code again to the end of the section - which holds ~512 KB of int3
# padding at 0x780000..0x810000 and a run of small stubs at
# 0x816710..0x81D000. The complement of these two ranges is the static
# libraries; the bounds get tighter as passes prove them. An
# annotation outside the bounds is not counted, and main() says so.
GAME = ((0x00401000, 0x007126AA), (0x007518F2, 0x0081D000))
FUNCS = ROOT / "config/functions.tsv"
LINKMAP = ROOT / "docs/mapping/linkmap.md"
EXE = Path(os.environ.get("EXE", ROOT / "orig/LEGOIndy.exe"))
SIZES = ROOT / "config/sizes.tsv"
FUZZY = ROOT / "config/fuzzy.tsv"

MATCHED, STUB, NAMED, UNKNOWN = "matched", "stub", "named", "unknown"
METHOD = {}                   # addr -> where its name is from: confirmed, saga-pc, saga-pc-guess
WEAK = ("saga-pc-guess",)
SAGAPC_NAMES = ROOT / "config/sagapc-names.csv"

# Only tools/decomp-tools reads these: its annotated/__init__.py says what they are.
THUNKS = (0x401005, 0x402707)  # the exe's 1178 incremental-link jmp thunks
DATA_LO = 0x81D000  # docs/mapping/recon.md
BUILT_AT = "c:\\projects\\indy_branch\\"
SYMBOLS = ROOT / "config"
NOTES = ROOT / "docs/functions"
COMPILER_NOTES = "tools/decomp-tools/notes/spots"
UNPROVEN = ""
GAME_FOLDER = "legogame"
AFTERWARDS = ""
FOUND_BY = {"confirmed": "checked by hand", "saga-pc": "from saga-pc's byte match", "saga-pc-guess": "from saga-pc's byte match"}


def in_game(a):
    return any(lo <= a < hi for lo, hi in GAME)


def refresh_functions(dump):
    """FUNCS = the rows of ghidra's dump (addr, size, calling convention,
    name) that lie in GAME. Ghidra's project is local and unpinned: FUNCS is
    tracked, so a different analysis shows up as a diff here.

    Refuses a dump without a function FUNCS lists and src/ annotates: ghidra is
    seeded with src/'s starts, so that dump is from a project older than FUNCS."""
    rows, found = [], set()
    for line in open(dump):
        if not line.startswith("#"):
            a, s, _, n = line.rstrip("\n").split("\t")
            if in_game(int(a, 16)):
                found.add(int(a, 16))
                rows.append(f"{a}\t{s}\t{n}\n")
    listed = {int(line.split("\t")[0], 16) for line in open(FUNCS) if not line.startswith("#")}
    lost = (listed - found) & {int(a, 16) for _, text in sources() for _, a in ANNOT.findall(text)}
    if lost:
        sys.exit(f"progress: {dump} is stale: it lacks {len(lost)} function(s) that src/ annotates and "
                 f"{FUNCS.name} lists, first 0x{min(lost):08x}. Rebuild the project: make ghidra-import")
    FUNCS.write_text("# addr\tsize\tghidra_name  (game code of orig/LEGOIndy.exe as ghidra found it: "
                     "make ghidra-import, then make refresh writes this)\n" + "".join(rows))


def confirmed_names():
    """{addr: name} of config/confirmed.txt: names checked by hand."""
    rows = (line.split()[:2] for line in open(ROOT / "config/confirmed.txt") if line.strip() and not line.startswith("#"))
    return {int(a, 16): name for a, name in rows}


def all_names():
    """{addr: name}, the names checked by hand before saga-pc's. Fills METHOD."""
    names = confirmed_names()
    METHOD.update(dict.fromkeys(names, "confirmed"))
    if SAGAPC_NAMES.exists():
        for r in csv.DictReader(l for l in open(SAGAPC_NAMES) if not l.startswith("#")):
            a = int(r["pc_addr"], 16)
            if a not in names:
                names[a], METHOD[a] = r["name"], r["method"]
    return names


@lru_cache(maxsize=None)
def sources():
    """[(repo path, text)] of every src/ file."""
    return [(f.relative_to(ROOT).as_posix(), f.read_text(errors="ignore"))
            for ext in ("c", "cpp") for f in ROOT.glob(f"src/**/*.{ext}")]


def load(refresh=False):
    """refresh: rewrite SIZES from the exe and the compile (make refresh).
    Everything else reads SIZES, with or without an exe, so every run counts
    the same bytes."""
    funcs = {}  # addr -> (size, ghidra name)
    for line in open(FUNCS):
        if line.startswith("#"):
            continue
        a, s, n = line.rstrip("\n").split("\t")
        funcs[int(a, 16)] = (int(s), n)
    lib = {a for a, (_, n) in funcs.items() if not n.startswith(("FUN_", "thunk_"))}

    names = all_names()
    state = {}
    for _, text in sources():
        for kind, a in ANNOT.findall(text):
            a = int(a, 16)
            if state.get(a) != MATCHED:
                state[a] = STUB if kind == "STUB" else MATCHED
    # SIZES corrects FUNCS, from the exe (make refresh):
    #  - a matched function is exactly as long as it compiles to. Ghidra's
    #    size stops early for hundreds of them and is absent for the ones it
    #    never found.
    #  - a stub ghidra never found is measured: linear disassembly up to the
    #    first int3 or the next known start.
    #  - size 0: a start of ghidra's that lies inside a matched function, so
    #    it is no function.
    # It is merge=union (.gitattributes), so an address can appear twice after
    # a merge; the smaller size is taken, which never counts too much.
    annotated = sorted(a for a in state if in_game(a))
    man = manifest_sizes()
    sized = {}
    if refresh:
        import pefile
        from capstone import Cs, CS_ARCH_X86, CS_MODE_32
        sys.path[:0] = [str(Path(__file__).resolve().parent / d) for d in (".", "mapping")]
        import match
        exact = match.matched_sizes()
        md = Cs(CS_ARCH_X86, CS_MODE_32)
        pe = pefile.PE(str(EXE), fast_load=True)
        base = pe.OPTIONAL_HEADER.ImageBase
        starts = sorted(set(funcs) | set(state))
        for a in annotated:
            i = bisect.bisect_right(starts, a)
            if a in exact:
                n = exact[a]
                while i < len(starts) and starts[i] < a + n:
                    if starts[i] in state:
                        print(f"progress: {starts[i]:08x} is annotated inside matched {a:08x} "
                              f"({n} B): it is no function of its own, delete it")
                    else:
                        sized[starts[i]] = 0
                    i += 1
            elif a in funcs:
                continue
            else:
                end = next(hi for lo, hi in GAME if lo <= a < hi)
                if i < len(starts):
                    end = min(end, starts[i])
                body = pe.get_data(a - base, min(end - a, 0x4000))
                n = len(body)
                for ins in md.disasm(body, a):
                    if ins.mnemonic == "int3":
                        n = ins.address - a
                        break
                while n and body[n - 1] in (0xCC, 0x90):
                    n -= 1
            if a not in funcs or funcs[a][0] != n:
                sized[a] = n
        SIZES.write_text("# addr\tsize  (annotated functions whose size ghidra lacks or has wrong; 0: a start of "
                         "ghidra's inside a matched function. make refresh writes this where orig/ has the exe)\n" +
                         "".join(f"{a:08x}\t{sized[a]}\n" for a in sorted(sized)))
    else:
        if SIZES.exists():
            for line in SIZES.read_text().splitlines():
                if line and not line.startswith("#"):
                    a, s = line.split("\t")
                    a, s = int(a, 16), int(s)
                    sized[a] = min(s, sized.get(a, s))
        # annotated since the last refresh and unknown to ghidra: the manifest
        # has every function of the original, generated from the exe, so PRs
        # can't fake it
        recorded = set(sized)
        missing = [a for a in annotated if a not in funcs and not sized.get(a)]
        unsized = [a for a in missing if a not in man]
        if unsized:
            sys.exit(f"progress: {len(unsized)} annotated functions have no size in "
                     f"{SIZES.relative_to(ROOT)} or the manifest (first {unsized[0]:08x}); "
                     "run make refresh where orig/ has the exe and commit it")
        sized.update((a, man[a]) for a in missing)
        # matched since the last refresh: it is at least as long as its
        # shortest manifest entry, and a start of ghidra's inside that is no
        # function
        order = sorted(funcs)
        for a in annotated:
            if state[a] != MATCHED or a in recorded or a not in man:
                continue
            if a not in funcs or man[a] > funcs[a][0]:
                sized[a] = man[a]
            for s in order[bisect.bisect_right(order, a):bisect.bisect_left(order, a + man[a])]:
                if s not in state:
                    sized[s] = 0
    for a, n in sized.items():
        if n:
            if a in state:
                funcs[a] = (n, funcs[a][1] if a in funcs else "FUN_%08x" % a)
        elif a not in state:
            funcs.pop(a, None)
    # ghidra's size can also stop short on a function nobody has matched (a
    # switch's jump table, code its analysis missed): it is at least as long as
    # its shortest manifest entry
    for a, (n, name) in funcs.items():
        if state.get(a) != MATCHED and man.get(a, 0) > n:
            funcs[a] = (man[a], name)
    # ghidra sometimes merged two functions into one entry: cut every function
    # at the next known start (ghidra's or an annotation) so no byte counts twice
    order = sorted(set(funcs) | {a for a in state if in_game(a)})
    for i, a in enumerate(order[:-1]):
        if a in funcs and a + funcs[a][0] > order[i + 1]:
            funcs[a] = (order[i + 1] - a, funcs[a][1])
    for a in funcs:
        if a not in state:
            state[a] = NAMED if a in names else UNKNOWN
    return funcs, lib, names, state


def saga_bodies():
    root = ROOT / "ref/saga/src"
    defs = {}
    if not root.is_dir():
        return defs
    pat = re.compile(r"^[A-Za-z_][\w\s\*&:<>,]*?\b((?:\w+::)?~?\w+)\s*\([^;{]*\)\s*(?:const\s*)?\{", re.M)
    for f in list(root.rglob("*.c")) + list(root.rglob("*.cpp")):
        # saga marks some definitions `static __attribute__((noinline)) void F(`
        text = re.sub(r"__attribute__\s*\(\(.*?\)\)\s*", "", f.read_text(errors="ignore"))
        rel = f.relative_to(root).as_posix()  # not per match: relative_to is slow
        for m in pat.finditer(text):
            defs.setdefault(m.group(1), rel)
    if not defs:
        sys.exit("progress: ref/saga/src exists but no saga definitions were found; "
                 "check the submodule (git submodule update --init) before regenerating")
    return defs


def manifest_sizes():
    """{addr: length} from config/manifest.tsv, the shortest entry per
    address. A function's real size is always one of its address's manifest
    lengths, and nearly always the shortest; otherwise this undercounts,
    never inflates."""
    out = {}
    for line in open(ROOT / "config/manifest.tsv"):
        if line.startswith("#"):
            continue
        a, n = line.split("\t", 2)[:2]
        a, n = int(a, 16), int(n)
        out[a] = min(n, out.get(a, n))
    return out


def msvc_short(sym):
    """An MSVC symbol as our names read: '?Set@Cls@@QAEXH@Z' -> 'Cls::Set',
    '??1Cls@@QAE@XZ' -> 'Cls::~Cls', '_NuStrLen' -> 'NuStrLen'. None for
    operators and other special names."""
    if not sym.startswith("?"):
        return sym.lstrip("_")
    parts = sym[1:].split("@@")[0].split("@")
    if parts[0][:2] in ("?0", "?1"):
        cls = parts[0][2:]
        scope = "::".join(reversed([cls] + parts[1:]))
        return f"{scope}::{'~' if parts[0][1] == '1' else ''}{cls}"
    if parts[0].startswith("?"):
        return None
    return "::".join(reversed(parts))


def saga_pc():
    """{short name: (unit, status, size)} from opensagadev/saga-pc, the TCS PC
    decomp built with our compiler (VC8 SP1, same flags): its matching.json
    lists every function with its source unit and whether it's byte-exact
    there. An exact one is VC8 source for the same engine, often a drop-in."""
    p = Path(os.environ.get("SAGA_PC", ROOT / "ref/saga-pc")) / "matching.json"
    if not p.exists():
        return {}
    out = {}
    for f in json.loads(p.read_text())["functions"]:
        s = msvc_short(f["name"])
        if not s or not f.get("units"):
            continue
        if s not in out or (f["status"] == "exact" and out[s][1] != "exact"):
            out[s] = (f["units"][0], f["status"], f.get("target_size"))
    return out


def anchors():
    out = []
    if LINKMAP.exists():
        for m in re.finditer(r"^\| `([0-9a-f]{8})` \| `([^`]+)`", LINKMAP.read_text(), re.M):
            out.append((int(m.group(1), 16), m.group(2).split("/")[-1]))
    return sorted(out)


def summary(funcs, lib, state):
    game = {a: s for a, (s, _) in funcs.items() if a not in lib}
    total = sum(game.values())
    by = defaultdict(lambda: [0, 0])
    for a, s in game.items():
        by[state[a]][0] += 1
        by[state[a]][1] += s
    pct = 100.0 * by[MATCHED][1] / total if total else 0.0
    return total, by, pct


# --- todo.md: named functions not done yet -----------------------------------
def group_of(name):
    base = name.split("(")[0].strip()
    base = base.split(" ")[-1] if " " in base and "operator" not in base else base
    if "::" in base:
        return base.split("::")[0]
    base = base.lstrip("_")
    if "_" in base:
        return base.split("_")[0]
    m = re.match(r"(Nu[A-Z][a-z0-9]+)", base)
    return m.group(1) if m else None


def todo(funcs, state, names, saga):
    """{group: [(size, addr, name, state, saga body)]}: named functions not done."""
    groups = defaultdict(list)
    anc = anchors()
    for a, (s, _) in funcs.items():
        if state[a] in (NAMED, STUB) and a in names:
            n = names[a]
            short = n.split("(")[0].lstrip("_")
            g = group_of(n)
            if g is None:
                prev = [f for x, f in anc if x <= a]
                g = f"near {prev[-1]}" if prev else "start of .text"
            groups[g].append((s, a, n, state[a], saga.get(short)))
    return groups


def write_todo(out, funcs, state, names, saga, by, pc):
    groups = todo(funcs, state, names, saga)

    def pc_of(n):
        return pc.get(n.split("(")[0].lstrip("_"))
    lines = [
        "# todo",
        "",
        "Generated by `make todo` from `src/`. Only functions whose name is known",
        f"(through saga-pc, or by hand) are listed; the other {by[UNKNOWN][0]:,} are in",
        "`config/functions.tsv`.",
        "",
        "Smallest first inside each group. **saga-pc** = opensagadev/saga-pc (TCS PC,",
        "same compiler and flags) has it under `ref/saga-pc/`; *exact* there means",
        "VC8 source for the same engine, so try it first. **saga** = opensagadev/saga",
        "(TCS Android) has a body under `ref/saga/src/` (a starting point, not VC8).",
        "**stub** = written but not byte-identical yet. **hint** = the name is",
        "saga-pc's own guess: check the code agrees; fix it in `config/confirmed.txt`",
        "or `config/rejected.txt`.",
        "",
    ]
    def exact(items):
        return sum(1 for x in items if (pc_of(x[2]) or (0, ""))[1] == "exact")
    order = sorted(groups.items(), key=lambda kv: (-exact(kv[1]), -sum(1 for x in kv[1] if x[4]), kv[0].lower()))
    lines.append("| group | todo | exact in saga-pc | with saga body |")
    lines.append("|---|---|---|---|")
    for g, items in order:
        slug = re.sub(r"[^a-z0-9 _-]", "", g.lower()).replace(" ", "-")
        lines.append(f"| [{g}](#{slug}) | {len(items)} | {exact(items)} | {sum(1 for x in items if x[4])} |")
    lines.append("")
    for g, items in order:
        lines.append(f"## {g}")
        lines.append("")
        for s, a, n, st, sg in sorted(items):
            tags = []
            if st == STUB:
                tags.append("**stub**")
            if METHOD.get(a) in WEAK:
                tags.append(f"**hint** name ({METHOD[a]})")
            p = pc_of(n)
            if p:
                tags.append(f"**saga-pc** {'*exact*' if p[1] == 'exact' else p[1]} `{p[0]}`")
            if sg:
                tags.append(f"**saga** `{sg}`")
            lines.append(f"- [ ] `{a:08x}` {s} B `{n}`" + ("  " + " · ".join(tags) if tags else ""))
        lines.append("")
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("\n".join(lines))


# --- fuzzy % for stubs (annotated/fuzzy.py) ---------------------------------------
# Computing them needs the exe and VC8, so make refresh records them in FUZZY
# with the sha1 of the stub's source file; every other run only trusts a score
# whose file is unchanged. FUZZY is merge=union like SIZES.
def stub_files():
    return {int(a, 16): f for f, text in sources() for kind, a in ANNOT.findall(text) if kind == "STUB"}


def refresh_fuzzy(funcs):
    sys.path[:0] = [str(Path(__file__).resolve().parent / d) for d in (".", "mapping")]
    import decomp  # noqa: F401  (puts the shared tools on the path)
    from annotated.fuzzy import stub_scores
    scores = stub_scores(lambda a: funcs[a][0] if a in funcs else None)
    files, sha = stub_files(), {}
    rows = []
    for a in sorted(scores):
        if a in files:
            f = files[a]
            sha.setdefault(f, hashlib.sha1((ROOT / f).read_bytes()).hexdigest())
            rows.append(f"{a:08x}\t{scores[a]}\t{f}\t{sha[f]}\n")
    FUZZY.write_text("# addr\tpct\tfile\tsha1 of file  (stub scores; make refresh writes this "
                     "where orig/ has the exe and VC8)\n" + "".join(rows))


def fuzzy_scores(stale=False):
    """{addr: %} for stubs whose source file is as it was when they were
    scored. stale=True: {addr: (%, fresh)}, also the scores whose file has
    changed since (another function in it, usually: still a fair guess)."""
    if not FUZZY.exists():
        return {}
    files, sha, out = stub_files(), {}, {}
    for line in FUZZY.read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        a, p, f, h = line.split("\t")
        a = int(a, 16)
        if files.get(a) != f:
            continue
        if f not in sha:
            sha[f] = hashlib.sha1((ROOT / f).read_bytes()).hexdigest()
        if stale:
            if a not in out or sha[f] == h:
                out[a] = (float(p), sha[f] == h)
        elif sha[f] == h:
            out[a] = float(p)
    return out


# --- the whole exe: link.tsv --------------------------------------------------
LINK = ROOT / "config/link.tsv"


def exe_bytes(by):
    """(bytes of LEGOIndy.exe that come out of src/, its size). Game code is
    counted now, the rest is as of the last make refresh."""
    done = size = 0
    for line in LINK.read_text().splitlines():
        kind, *row = line.split("\t")
        if kind == "bytes" and row[0] != ".bss":  # zeroed globals take no room in the file
            n = int(row[2])
            size += n
            done += min(by[MATCHED][1], n) if row[:2] == [".text", "game"] else int(row[3])
    return done, size


# --- the numbers in README.md ---------------------------------------------------
README = ROOT / "README.md"
SHARED = ROOT / "tools/decomp-tools"  # its report/badges.py draws the badges


def readme_files(funcs, lib, by, total, pct):
    """{path in the repository: text} of everything that shows the numbers."""
    from report import badges
    functions = sum(1 for a in funcs if a not in lib)
    named = by[NAMED][0]
    done, size = exe_bytes(by)
    shown = [badges.percent("exact", "exact match", pct),
             badges.count("functions", "functions matched", by[MATCHED][0], functions)]
    block = f"""{badges.images(shown)} [![build](https://img.shields.io/github/actions/workflow/status/opensagadev/lij1/check.yml?branch=main&style=for-the-badge&label=build)](https://github.com/opensagadev/lij1/actions/workflows/check.yml)

<details>
<summary>What the numbers mean, and more detail</summary>

- **Exact match**: {by[MATCHED][1]:,} of {total:,} bytes of game code sit in functions that compile to the
  original's exact bytes. One differing instruction and the whole function does not count.
- **Functions matched**: by count, {by[MATCHED][0]:,} of {functions:,} game functions. Statically linked libraries are
  not counted.
- {by[STUB][0]:,} more are written but not exact (stubs), {named:,} are not written but have a name, and
  {by[UNKNOWN][0]:,} have no name yet.
- Of the whole `LEGOIndy.exe`, {done:,} of {size:,} bytes ({100 * done / size:.2f}%) come out of `src/`.
- What each number counts exactly: [docs/manifest.md](docs/manifest.md#what-is-counted).

</details>
"""
    return {"README.md": badges.replace(README.read_text(), "progress", block), **badges.files(shown)}


def main(argv):
    if "--functions" in argv:
        refresh_functions(argv[argv.index("--functions") + 1])
        return
    refresh = "--refresh" in argv
    if refresh and not EXE.exists():
        sys.exit(f"progress: --refresh measures the original; {EXE} is missing")
    funcs, lib, names, state = load(refresh=refresh)
    total, by, pct = summary(funcs, lib, state)
    print(f"{by[MATCHED][0]} functions matched, {by[MATCHED][1]:,} / {total:,} bytes of game code "
          f"({pct:.2f}%); {by[STUB][0]} stubs; {by[NAMED][0]} named todo; {by[UNKNOWN][0]} unnamed todo.")
    done, size = exe_bytes(by)
    print(f"LEGOIndy.exe: {done:,} / {size:,} bytes come out of src/ ({100 * done / size:.2f}%).")
    outside = sorted(a for a in state if a not in funcs)
    if outside:
        print(f"NOT COUNTED: {len(outside)} annotated functions outside the game code this counts "
              f"(GAME in tools/progress.py), first {outside[0]:08x}.")
    if refresh:
        refresh_fuzzy(funcs)
    stubs = [a for a, s in state.items() if s == STUB]
    if stubs:
        scored = fuzzy_scores(stale=True)
        current = sum(1 for a in stubs if scored.get(a, (0, False))[1])
        never = sum(1 for a in stubs if a not in scored)
        print(f"stub scores: {current} current, {len(stubs) - current - never} from before their file last "
              f"changed, {never} never scored (make refresh, where orig/ has the exe).")
    if "--todo" in argv:
        out = ROOT / "build/todo.md"
        write_todo(out, funcs, state, names, saga_bodies(), by, saga_pc())
        print(f"todo: {out.relative_to(ROOT)}")
    if "--readme" in argv or "--check" in argv:
        if not (SHARED / "report").is_dir():
            sys.exit("progress: tools/decomp-tools is empty: run git submodule update --init tools/decomp-tools")
        sys.path.append(str(SHARED))
        from report import badges
        files = readme_files(funcs, lib, by, total, pct)
        if "--check" in argv:
            if stale := badges.stale(ROOT, files):
                sys.exit(f"progress: {', '.join(stale)} not up to date: run make proof and commit what it wrote")
            return
        for name in badges.write(ROOT, files):
            print(f"wrote {name}")


if __name__ == "__main__":
    main(sys.argv[1:])

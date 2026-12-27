#!/usr/bin/env python3
"""Port one saga-pc source file: every function in it that compiles to our original's bytes.

    tools/mapping/port.py src/nu2api/numath_includes.cpp        the path below ref/saga-pc
    tools/mapping/port.py --replace src/nu2api/PCInput.cpp      when src/ has the file already
    tools/mapping/port.py --list                                what each file would give

Pairs the file's functions with LIJ1 addresses (`tools/decomp.py sagapc_match` finds the
byte matches): unique matches first, then the ones that repeat, by their place between two
paired neighbours, since the linker keeps a file's order. Then writes src/ with

  - the paired functions, each with its row in config/symbols.csv
  - the helpers they need to compile to the same bytes, marked as unpaired
  - the types and globals those use; a global gets a row with the address the original's
    operands agree on
  - the headers, copied from saga-pc where src/ has none. Their layouts are saga-pc's:
    only a member that a matched function uses is proven for LIJ1

A static function that only an unported one refers to would not be emitted: it loses its `static`,
which leaves its bytes alone. A function that is not exact in the new file is left out. --replace takes the addresses the
old file has as certain, carries over the functions the port lacks, keeps the old text in
build/port/ and lists as LOST what it could not carry: put those back by hand. A function of this
file that sits in another file of src/ moves here. --without ADDR,ADDR leaves pairings out that
turned out wrong. Run make match and make check afterwards: they also check what every
relocation points at.
"""
import argparse, bisect, json, os, re, shutil, subprocess, sys, time
from collections import Counter, defaultdict
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parents[1] / d) for d in (".", "mapping")]
import manifest, match, progress  # noqa: E401,E402
from annotated import marked, matching, sagapc_match  # noqa: E402

ROOT, SAGA = match.ROOT, sagapc_match.SAGA
HITS = Path(os.environ.get("HITS", match.BUILD / "sagapc-hits.tsv"))
DONOR = os.environ.get("DONOR", "saga-pc")  # with SAGA_PC and HITS: another project laid out like it
QUOTED = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)
UNPAIRED = "// Not paired with a LIJ1 address: the functions here need it.\n"
short = sagapc_match.short


def hits():
    """{unit: {function: [(address, length, unique)]}}"""
    if not HITS.exists():
        subprocess.run([sys.executable, str(ROOT / "tools/decomp.py"), "sagapc_match", "-o", str(HITS)], check=True)
    out = defaultdict(lambda: defaultdict(list))
    for line in open(HITS):
        if not line.startswith("#"):
            a, n, kind, _, unit, name, _, unique, agree, _ = line.rstrip("\n").split("\t")
            if kind != "library" and agree == "yes":
                out[unit][name].append((int(a, 16), int(n), unique == "yes"))
    return out


def rising(items):
    """The heaviest subsequence of [(order, address, weight)] whose addresses rise."""
    items = sorted(items)
    best = []  # (weight so far, previous index)
    for i, (_, a, w) in enumerate(items):
        prev = max(((best[j][0], j) for j in range(i) if items[j][1] < a), default=(0, None))
        best.append((prev[0] + w, prev[1]))
    out, i = [], max(range(len(best)), key=lambda k: best[k][0], default=None)
    while i is not None:
        out.append(items[i])
        i = best[i][1]
    return out[::-1]


def pair(found, taken, known={}):
    """{function: address} for one file. known: {short name: address} already proven."""
    order = {}
    pc = json.loads((SAGA / "matching.json").read_text())["functions"]
    dem = match.demangle([f["symbol"] for f in pc])
    for f in pc:
        if f.get("address"):
            order[dem.get(f["symbol"], f["symbol"])] = int(f["address"], 16)
    lo, hi = manifest.reloccheck.ILT_LO, manifest.reloccheck.ILT_HI
    spots = {n: [(a, size, u) for a, size, u in at if a not in taken and not lo <= a < hi]
             for n, at in found.items() if n in order}
    name_at = {order[n]: n for n in spots}  # two names on one address: the linker folded them
    spots = {n: spots[n] for n in name_at.values()}
    name_at.update({order[n]: n for n in found if n in order and short(n) in known})
    sure = {n: known[short(n)] for n in order if short(n) in known and n in found}
    chain = rising([(order[n], a, size) for n, at in spots.items() for a, size, u in at if u and n not in sure]
                   + [(order[n], a, 100000) for n, a in sure.items()])
    done = {name_at[o]: a for o, a, _ in chain}
    while True:
        keys = sorted((order[n], a) for n, a in done.items())
        gaps = defaultdict(list)
        for n, at in spots.items():
            if n in done or not at:
                continue
            i = bisect.bisect(keys, (order[n], 0))
            if 0 < i < len(keys):  # only between two that are certain
                here = sorted(a for a, _, _ in at if keys[i - 1][1] < a < keys[i][1])
                if here:
                    gaps[i, tuple(here)].append(n)
        new = {}
        for (_, here), names in gaps.items():
            if len(here) == len(names):  # as many copies as places: in order
                new.update(zip(sorted(names, key=order.get), here))
        used = Counter(new.values())
        new = {n: a for n, a in new.items() if used[a] == 1}
        if not new:
            return done
        merged = rising([(order[n], a, 1000 if n in done else 1) for n, a in {**done, **new}.items()])
        new = {name_at[o]: a for o, a, _ in merged}
        if new.keys() == done.keys():
            return done
        done = new


# PAIRS names a JSON file with a pairing decided beforehand: {"units": {file: {address: function}}},
# and in "from" the donor's file for each file that is only a part of one.
PAIRS = json.loads(Path(os.environ["PAIRS"]).read_text()) if os.environ.get("PAIRS") else {}
SPLIT = PAIRS.get("from", {})

# --- the source file, in top-level pieces -----------------------------------------
COMMENTS = re.compile(r'("(?:\\.|[^"\\\n])*")|//[^\n]*|/\*.*?\*/', re.S)
LEAD = re.compile(r"\A(?:\s|//[^\n]*\n|/\*.*?\*/)*", re.S)  # what stands above a declaration


def bare(text):
    """The code without its comments."""
    return COMMENTS.sub(lambda m: m[1] or " ", text).strip()


class Piece:
    def __init__(self, text):
        self.text = text
        self.code = bare(text)
        self.kind, self.name = "other", None
        c = match.DECLSPEC.sub(" ", self.code)
        head = re.split(r"[{=;]", c, maxsplit=1)[0]
        pointer = re.match(r"[^()]*\(\s*(?:__\w+\s*)?\*\s*(?:const\s+|volatile\s+)?(\w+)\s*(?:\[[^\]]*\]\s*)*\)\s*\(", head)
        if self.code.startswith("#"):
            self.kind = "cpp"
        elif re.match(r"(typedef|struct|union|enum|class|namespace(?=\s+\w))\b[^()=;]*\{", c) or c.startswith("typedef"):
            self.kind = "type"
            m = re.search(r"(\w+)\s*(?:\[[^\]]*\])*\s*;\s*$", c) if c.startswith("typedef") else re.match(r"\w+\s+(\w+)", c)
            self.name = m and m[1]
            # an enum is needed for its constants as well
            self.names = set(re.findall(r"\w+", c if re.match(r"(?:typedef\s+)?enum\b", c) else head)) | {self.name}
        elif c.endswith("}") and "(" in head:
            m = match.IDENT.search(head)
            self.kind, self.name = "function", m and re.sub(r"\s+", "", m[1])
        elif pointer and c.endswith(";"):
            self.kind, self.name = "variable", pointer[1]
        elif c.endswith(";") and "(" in head and "=" not in c:
            m = match.IDENT.search(head)
            self.kind, self.name = "prototype", m and m[1]
        elif c.endswith(";"):
            m = re.search(r"([\w:]+)\s*(?:\[[^\]]*\]\s*)*$", head.strip()) or re.search(r"\(\s*\*\s*(\w+)", head)
            self.kind, self.name = "variable", m and m[1]
        self.static = bool(re.match(r"(?:static|inline|__inline|__forceinline|template)\b", c))
        self.words = set(re.findall(r"[A-Za-z_]\w*", re.sub(r'"(?:\\.|[^"\\])*"', '""', self.code)))


def pieces(text):
    """The file cut into top-level declarations, each with the comments above it."""
    out, start, i, depth, n = [], 0, 0, 0, len(text)
    fresh = True  # nothing but blanks and comments since start
    while i < n:
        c = text[i]
        if text.startswith("//", i):
            i = text.find("\n", i) if "\n" in text[i:] else n
            continue
        if text.startswith("/*", i):
            i = text.index("*/", i) + 2
            continue
        if c in "\"'":
            i += 1
            while text[i] != c:
                i += 2 if text[i] == "\\" else 1
            i += 1
            fresh = False
            continue
        if c == "#" and depth == 0 and fresh:
            end = i
            while True:
                end = text.find("\n", end)
                end = n if end < 0 else end
                if end == n or text[end - 1] != "\\":
                    break
                end += 1
            out.append(Piece(text[start:end + 1]))
            start = i = end + 1
            continue
        if depth == 0 and (c == "}" or c == "{" and re.fullmatch(r'extern\s*"C"|namespace', bare(text[start:i]))):
            out.append(Piece(text[start:i + 1]))  # extern "C" { and its }: what is between them is cut up too
            start = i = i + 1
            fresh = True
            continue
        if c in "{(":
            depth += 1
        elif c in "})":
            depth -= 1
        done = depth == 0 and (c == ";" or c == "}" and re.match(r"\s*(?!\s*[;,=\w*])", text[i + 1:i + 200] + "\n")
                               and not re.match(r"\s*(?:;|\w+\s*(?:;|\[|=|,))", text[i + 1:i + 200]))
        if depth == 0 and c == ")" and re.fullmatch(r"[A-Z][A-Z0-9_]+\s*\(.*", bare(text[start:i]), re.S) and text[i + 1:i + 2] in ("\n", ""):
            done = True  # a macro call with no semicolon
        if depth == 0 and c == "}" and not done:  # `} Name;` ends a type; `}` + a new line ends a function
            code = bare(text[start:i])
            head = re.split(r"[{=]", match.DECLSPEC.sub(" ", re.sub(r"operator\s*\W+?\s*\(", "operator(", code)), maxsplit=1)
            table = len(head) > 1 and re.search(r"\(\s*\*\s*\w+\s*\[[^\]]*\]\s*\)", head[0])  # of function pointers
            if "(" in head[0] and not table and not code.startswith("typedef"):
                done = True
        if not c.isspace():
            fresh = False
        i += 1
        if done:
            end = text.find("\n", i)  # a comment behind it on the line
            end = n if end < 0 else end
            if re.fullmatch(r"[ \t]*(//.*)?", text[i:end]):
                i = min(end + 1, n)
            out.append(Piece(text[start:i]))
            start, fresh = i, True
    if text[start:].strip():
        out.append(Piece(text[start:]))
    return out


# --- writing it -------------------------------------------------------------------
class Port:
    def __init__(self, unit, pairs):
        self.unit, self.pairs = unit, pairs
        self.around = set()  # kept though nothing here calls it: surround()
        self.out = ROOT / unit
        self.parts = pieces((SAGA / SPLIT.get(unit, unit)).read_text())
        self.funcs = defaultdict(list)
        for kind in ("function", "prototype"):  # a prototype: this file's copy of a static in a header
            for p in self.parts:
                if p.kind == kind and p.name and (kind == "function" or p.static and not self.funcs[p.name]):
                    self.funcs[p.name].append(p)
        self.addr = {}  # piece -> address
        for symbol, a in pairs.items():
            plain = re.match(r"[^(]*?(\w+)\(", symbol)  # short() drops a leading _, which may be part of the name
            here = self.funcs.get(short(symbol), []) or self.funcs.get(plain and plain[1], [])
            if len(here) > 1:  # overloads
                sig = match.params_of(symbol[symbol.index("("):]) if "(" in symbol else None
                here = [p for p in here if sig is not None
                        and [n for _, n in match.params_of(p.code[p.code.index("("):])] == [n for _, n in sig]
                        and len(match.params_of(p.code[p.code.index("("):])) == len(sig)]
            if len(here) == 1 and "__asm" in here[0].words:
                print(f"  {a:08x} {symbol}: inline assembly, left out")
            elif len(here) == 1:
                self.addr[here[0]] = a
            else:
                print(f"  {a:08x} {symbol}: {len(here)} definitions in the file, left out")
        self.symbol = {short(s): s for s in pairs}
        self.man = manifest.load()
        self.dropped_includes = set()
        self.missing = set()  # names the compiler asked for: used through a header only
        self.globals = {}
        self.open = set()  # names of functions written without their `static`

    def need(self, without=()):
        """The pieces to keep: paired functions, what they call here, and the types and data of both."""
        keep = set(self.addr)
        defs = defaultdict(list)
        for p in self.parts:
            if p.kind == "cpp":
                macro = re.match(r"#\s*define\s+(\w+)", p.code)
                if macro:
                    # A used macro can call a helper absent from the caller's text.
                    defs[macro[1]].append(p)
            elif p.kind in ("function", "variable", "prototype") and p.name:
                defs[p.name.split("::")[-1]].append(p)
            elif p.kind == "type":
                for n in p.names:
                    defs[n].append(p)
        todo = list(keep) + [p for p in self.parts if p.kind == "other"]  # those are always written
        ops = [p for p in self.parts if p.kind in ("function", "prototype") and "operator" in p.words
               and p not in keep and p not in without]  # no call names them
        ops += [p for p in self.around if p not in keep and p not in without]
        todo += ops
        keep.update(ops)
        for w in self.missing:
            todo += [d for d in defs.get(w, ()) if d not in keep]
            keep.update(defs.get(w, ()))
        while todo:
            p = todo.pop()
            for w in p.words:
                for d in defs.get(w, ()):
                    if d not in keep and d not in without:
                        keep.add(d)
                        todo.append(d)
        return keep

    def text(self, keep):
        out = [f"// {self.unit[4:]}: ported from {DONOR} (tools/mapping/port.py).\n"]
        for p in self.parts:
            if p.kind == "cpp":
                m = QUOTED.search(p.text)
                if not (m and m[1] in self.dropped_includes):
                    out.append(p.text)
            elif p.kind == "other" and p.code:
                out.append(p.text)
            elif p in keep:
                body = p.text.lstrip("\n")
                if p.name in self.open and p.kind in ("function", "prototype"):
                    k = LEAD.match(body).end()
                    body = body[:k] + re.sub(r"\Astatic\s+", "", body[k:])
                gap = "\n" if p.kind != "variable" or p.text.startswith("\n\n") else ""
                at = LEAD.match(body).end()
                note = ""
                if p.kind == "function" and p not in self.addr and "__asm" in p.words:
                    body = re.sub(r"\s*\{.*", ";\n", body[at:], flags=re.S)  # no asm in src/: only say that it exists
                    out.append(gap + re.sub(r"\Astatic\s+", "", body))
                    continue
                if p in self.addr:
                    note = f"// FUNCTION: {match.MODULE} 0x{self.addr[p]:08x}\n"
                elif p.kind == "function":
                    note = UNPAIRED
                elif p.name in self.globals:
                    note = f"// GLOBAL: {match.MODULE} 0x{self.globals[p.name]:08x}\n"
                out.append(gap + body[:at] + note + body[at:])
        return "".join(out)

    def included(self, text, copy=False):
        """The headers the text includes, and theirs, as paths in src/. copy: from saga-pc where
        src/ has none, noted in self.new."""
        here = Path(self.unit[4:]).parent
        todo, seen = [(here, h) for h in QUOTED.findall(text)], set()
        while todo:
            folder, h = todo.pop()
            for rel in (folder / h, Path(h)):  # beside the file that includes it, then from src/
                rel = Path(os.path.normpath(rel))
                to, frm = match.SRC / rel, SAGA / "src" / rel
                if to.exists() or frm.exists():
                    break
            else:
                continue
            if to in seen:
                continue
            if not to.exists():
                if not copy:
                    continue
                to.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(frm, to)
                self.new.append(to)
            seen.add(to)
            todo += [(rel.parent, x) for x in QUOTED.findall(to.read_text(errors="replace"))]
        return seen

    def measure(self, keep):
        """(pieces whose function is not exact, None) or (None, the compiler's complaint)."""
        text = self.text(keep)
        self.included(text, copy=True)
        self.out.parent.mkdir(parents=True, exist_ok=True)
        self.out.write_text(text)
        matching._names = None
        obj, err = match.build(self.out)
        if err:
            return None, "\n".join(l for l in err.splitlines() if "error" in l)[:1500] or err[:1500]
        funcs = match.functions_in_obj(obj)
        bad, unseen = [], set()
        self.seen = defaultdict(set)
        for p, a in self.addr.items():
            try:
                (code, relocs), _ = match.find(funcs, p.name, match.params_of(p.code[p.code.index("("):]))
            except LookupError:
                bad.append(p)
                if p.kind == "function" and re.match(r"static\s", p.code) and p.name not in self.open:
                    unseen.add(p.name)
                continue
            if manifest.check(self.man[a], code, relocs) is not None:
                bad.append(p)
                continue
            _, _, values = self.man[a][len(code)]
            for off, value in values.items():
                if relocs.get(off):
                    target = value - int.from_bytes(code[off:off + 4], "little")
                    name = re.search(r"([\w:]+)(?:\[.*)?$", relocs[off])
                    if name:
                        self.seen[name[1]].add(target & 0xffffffff)
        if unseen:
            self.open |= unseen
            return self.measure(keep)
        return bad, None

    def drop(self, items, gone, keep):
        """Add to `gone` every item the file is exact without: all at once, else half by half,
        until the time in self.until: what is left then stays."""
        if not items or time.time() > self.until:
            return
        gone.update(items)
        was = set(self.open)
        bad, err = self.measure(keep())
        if not bad and not err:
            return
        gone.difference_update(items)
        self.open = was  # a trial that failed may have opened statics
        if len(items) > 1:
            self.drop(items[:len(items) // 2], gone, keep)
            self.drop(items[len(items) // 2:], gone, keep)

    def carry(self, old, a, name):
        """Put the old file's function at address a into the new one, with what it needs. True if it is exact there."""
        before = self.out.read_text()
        parts = pieces(old)
        mark = f"0x{a:08x}"
        fn = next((p for p in parts if p.kind == "function" and mark in p.text), None)
        if not fn:
            return False
        need, todo = [], [fn]
        while todo:
            words = todo.pop().words
            for q in parts:
                if q.name in words and q is not fn and q not in need and q.kind in ("variable", "type", "prototype", "function"):
                    need.append(q)
                    todo.append(q)
        have = {q.name for q in pieces(before)}
        new = [q for q in parts if q in need and q.name not in have]
        for extra in ([], [q for q in new if q.kind != "type"], new):
            now = pieces(before)
            at = next((i for i, q in enumerate(now) if (m := match.ANNOT.search(q.text)) and int(m[1], 16) > a), len(now))
            while at < len(now) and at and now[at - 1].code == 'extern "C" {':
                at -= 1
            depth = sum((q.code == 'extern "C" {') - (q.code == "}") for q in now[:at])
            put = "\n" + "".join(q.text.strip("\n") + "\n\n" for q in extra) + fn.text.strip("\n") + "\n\n"
            if depth and 'extern "C"' not in fn.code:
                continue
            self.out.write_text("".join(q.text for q in now[:at]) + put + "".join(q.text for q in now[at:]))
            obj, err = match.build(self.out)
            if not err:
                funcs = match.functions_in_obj(obj)
                fine = True
                for b, n in match.commented(self.out):
                    try:
                        sig = next((s for x, s in match.parse_annotations(self.out.read_text(), False)[1] if x == b), None)
                        (code, relocs), _ = match.find(funcs, n, sig)
                        fine &= manifest.check(self.man[b], code, relocs) is None
                    except LookupError:
                        fine = False
                if fine:
                    return True
        self.out.write_text(before)
        return False

    def surround(self, bad):
        """What VC8 makes of a function can depend on others in the file it does not even call.
        Try with the whole file; keep of the rest what the bytes need. The functions still not exact."""
        core, was = self.need(), set(self.open)
        self.around = {p for p in self.parts if p.kind in ("function", "prototype", "variable", "type")
                       and p not in core and "__asm" not in p.words}
        self.open = set()  # with its callers here a static is compiled, and VC8 may pass it arguments in registers
        worse, err = self.measure(self.need())
        if err or len(worse) >= len(bad):
            self.around, self.open = set(), was
            return bad
        held = {p: self.addr.pop(p) for p in worse}
        gone = set()
        self.until = time.time() + 240
        self.drop([p for p in self.parts if p in self.around], gone, lambda: self.need(gone))
        self.around -= gone
        won = sum(max(self.man[self.addr[p]]) for p in bad if p in self.addr)
        self.addr.update(held)
        if sum(len(p.text) for p in self.need() - core) > 40 * won:  # not worth that much copied text
            self.around, self.open = set(), was
            return bad
        return worse

    def run(self):
        self.new = []
        looked = False
        while True:
            keep = self.need()
            bad, err = self.measure(keep)
            if err:
                asked = set(re.findall(r"error C(?:2027|2065|2061|3861|2079|2146)[^']*'(\w+)'", err)) - self.missing
                self.missing |= asked
                if self.need() != keep:
                    continue
                print(err)
                sys.exit(f"port: {self.unit} does not compile; it is left as written, fix it by hand")
            if bad and not looked:
                looked = True
                bad = self.surround(bad)
                if not bad:
                    continue
            if not bad:
                break
            for p in bad:
                print(f"  {self.addr.pop(p):08x} {p.name}: not exact in our file, left out")
        # helpers other files can own only stay when the bytes need them here
        self.without = set()
        extra = [p for p in self.parts if p in keep and p.kind == "function" and p not in self.addr and not p.static]
        was = set(self.open)
        self.until = time.time() + 180
        self.drop(extra, self.without, lambda: self.need(self.without))
        self.until = time.time() + 60
        self.drop(list(dict.fromkeys(QUOTED.findall("".join(p.text for p in self.parts if p.kind == "cpp")))),
                  self.dropped_includes, lambda: self.need(self.without))
        keep = self.need(self.without)
        bad, err = self.measure(keep)
        if bad or err:
            print("  trimming was not stable: every helper and include kept", (err or "")[:300])
            self.without, self.dropped_includes, self.open = set(), set(), was
            keep = self.need()
            bad, err = self.measure(keep)
        assert not bad and not err, err or [p.name for p in bad]
        for p in keep:
            at = self.seen.get(p.name, ()) if p.kind == "variable" else ()
            if len(at) == 1:
                self.globals[p.name] = next(iter(at))
            elif at:
                print(f"  {p.name}: the original has it at {', '.join(f'{a:08x}' for a in sorted(at))}")
        text = self.text(keep)
        self.out.write_text(text)
        used = self.included(text)
        for h in self.new:  # copied for an include that turned out to be unneeded
            if h not in used:
                h.unlink()
        helpers = [p.name for p in keep if p.kind == "function" and p not in self.addr]
        size = sum(max(n for n in self.man[a]) for a in self.addr.values())
        print(f"{self.unit}: {len(self.addr)} functions (about {size:,} B), {len(helpers)} unpaired helpers, "
              f"{len(self.globals)} globals placed, {sum(h.exists() for h in self.new)} headers copied")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("unit", nargs="?")
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--replace", action="store_true")
    ap.add_argument("--without", default="")
    args = ap.parse_args()
    state = progress.load()[3]
    taken = {a for a, s in state.items() if s == progress.MATCHED}
    found = hits()
    if args.list or not args.unit:
        rows = []
        for unit, at in found.items():
            size = {n: s for n, spots in at.items() for _, s, _ in spots}
            got = pair(at, taken)
            rows.append((sum(size[n] for n in got), len(got), unit, (ROOT / unit).exists()))
        for size, n, unit, have in sorted(rows, reverse=True):
            if n:
                print(f"{size:8,} B {n:5}  {unit}{'  (src/ has the file)' if have else ''}")
        print(f"{sum(r[0] for r in rows):8,} B {sum(r[1] for r in rows):5}  in all")
        return
    old = [f for f in {(ROOT / args.unit).with_suffix(s) for s in (".c", ".cpp")} if f.exists()]
    if old and not args.replace:
        sys.exit(f"port: src/ has {old[0].relative_to(ROOT)}: --replace")
    known = {name: a for f in old for a, name in match.annotations(f)}
    # functions of this file that src/ has elsewhere
    units = defaultdict(set)
    for f in json.loads((SAGA / "matching.json").read_text())["functions"]:
        units[f["name"]].update(f["units"])
    away, there = {}, {}
    for f in () if PAIRS else manifest.reloccheck.sources():
        if f not in old and "lib" not in f.parts:
            for a, name in match.annotations(f):
                if units.get(name) == {args.unit} and name not in known:
                    away[name] = (a, f)
                elif DONOR != "saga-pc":
                    there[a] = f
    texts = [marked.read(f) for f in old]
    for f in old:
        keep = match.BUILD / "port" / f.relative_to(match.SRC)
        keep.parent.mkdir(parents=True, exist_ok=True)
        shutil.move(f, keep)
        if PAIRS:
            known, away = {}, {}
        print(f"old file: {keep.relative_to(ROOT)}")
    sure = {**{n: a for n, (a, _) in away.items()}, **known}
    pairs = pair(found[SPLIT.get(args.unit, args.unit)], taken - set(sure.values()) - set(there), sure)
    if PAIRS:  # decided already
        fixed = PAIRS["units"].get(args.unit, {})
        pairs, there = {n: int(a, 16) for a, n in fixed.items()}, {}
    wrong = {int(x, 16) for x in args.without.split(",") if x}
    port = Port(args.unit, {n: a for n, a in pairs.items() if a not in wrong})
    port.run()
    ours = set(port.addr.values())
    for name, a in sorted(known.items(), key=lambda x: x[1]):
        if a not in ours:
            if any(port.carry(text, a, name) for text in texts):
                print(f"  carried {a:08x} {name}")
            else:
                print(f"  LOST {a:08x} {name}: in the old file, not in the new one")
    text = port.out.read_text()
    marked.write(port.out, text)
    for name, (a, f) in away.items():
        if a in ours:
            leave(f, a)
            print(f"  moved {a:08x} {name} from {f.relative_to(ROOT)}")
    for a, f in there.items():
        if a in ours:
            leave(f, a)
            print(f"  replaced {a:08x} in {f.relative_to(ROOT)}")
    for a in marked.record(port.out, text):
        print(f"  {a:08x}: not in the object, so it has no row in the symbol file")


def leave(f, a):
    """Take the function at address a out of f, with what only it used."""
    parts = [p for p in pieces(marked.read(f)) if not (p.kind == "function" and f"0x{a:08x}" in p.text)]
    while True:
        idle = [p for p in parts if p.name and (p.kind in ("variable", "prototype", "type") or p.kind == "function" and "0x" not in p.text)
                and not any(p.name in q.words for q in parts if q is not p)]
        if not idle:
            break
        parts = [p for p in parts if p not in idle]
    if any(p.kind == "function" for p in parts):
        marked.write(f, "".join(p.text for p in parts))
    else:
        f.unlink()


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""The shared decomp tools for this repository: tools/decomp.py TOOL ARGUMENTS...

    tools/decomp.py whyline 0x0041de50       # address or name of a // FUNCTION: or // STUB:
    tools/decomp.py TOOL --help

The tools are in the submodule tools/decomp-tools. Lij1 is all they have to know about this repository. The scripts
beside this one get them with `import decomp` first, then `from vc8 import ...`; Original and the helpers above it
are theirs too.
"""
import collections
import functools
import os
import re
import struct
import sys
from pathlib import Path

import pefile

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE / d) for d in (".", "matching", "mapping", "decomp-tools")]
if not (HERE / "decomp-tools/vc8").is_dir():
    sys.exit("tools/decomp-tools is empty: run git submodule update --init tools/decomp-tools")
import coff  # noqa: E402
import manifest  # noqa: E402
import match  # noqa: E402
import reloccheck  # noqa: E402
import vc8  # noqa: E402
from vc8 import diffclass, project  # noqa: E402

# the environment variables that say where a part of the toolchain is, and its folder without them
KITS = {"WINSDK6": "toolchain/msvc8/PlatformSDK", "VC8": "toolchain/msvc8", "DXSDK": "toolchain/dxsdk"}

PAD = b"\xcc\x90"


def instructions(code, addr, relocs=None, names=None):
    """[diffclass.Instruction], addresses blanked; relocs given = our object, else the original."""
    return shown(match.insns(code, addr, len(code), relocs=relocs, names=names), addr)


@functools.lru_cache(1 << 16)
def _decode(code, addr):
    i = next(match.MD.disasm(code, addr))
    return i.mnemonic, i.op_str


def shown(insns, addr):
    """instructions() of a list from match.insns()."""
    out = []
    for ins in insns:
        mnemonic, operands = _decode(ins["norm"], ins["addr"])
        operands = "ADDR" if mnemonic == "call" and ins["masked"] else operands
        out.append(diffclass.Instruction(ins["addr"] - addr, mnemonic, operands, ins["text"]))
    return out


def targets(argv):
    """[(source, addr, name, is stub)] the selectors name; none given: every STUB."""
    only, names = match.parse_selectors(argv)
    out = []
    for src in sorted([*match.SRC.rglob("*.c"), *match.SRC.rglob("*.cpp")]):
        for stub in (False, True):
            for a, n in match.annotations(src, stubs=stub):
                if a in only or n in names or n.split("::")[-1] in names or (stub and not only and not names):
                    out.append((src, a, n, stub))
    return out


class Original:
    def __init__(self):
        self.pe = pefile.PE(str(match.EXE), fast_load=True)
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.sizes = match.orig_sizes()
        self.ends = manifest.load()
        self.names = match.load_names()

    def size(self, addr, ours=0):
        """functions.tsv's size; without one, the manifest's candidate end nearest `ours` bytes."""
        if addr in self.sizes:
            return self.sizes[addr]
        return min(self.ends.get(addr) or [ours], key=lambda n: abs(n - ours))

    @functools.lru_cache(64)
    def target(self, addr, size):
        """(match.insns() of the original's `size` bytes at addr, instructions() of them without padding)"""
        raw = self.pe.get_data(addr - self.base, size)
        return (match.insns(raw, addr, size, names=self.names), instructions(raw.rstrip(PAD), addr, names=self.names))

    def exact(self, addr, code, relocs):
        """Byte-exact as `make match` judges it?"""
        size = self.size(addr, len(code))
        raw = self.pe.get_data(addr - self.base, max(size, len(code)))
        return (match.mask(code, relocs) == match.mask(raw[:len(code)], relocs)
                and not raw[len(code):size].strip(PAD))

    def sides(self, addr, code, relocs):
        """(original instructions, ours, byte-exact as `make match` judges it)."""
        return (self.target(addr, self.size(addr, len(code)))[1], instructions(code, addr, relocs=relocs),
                self.exact(addr, code, relocs))


def linker_name(obj, key):
    """The symbol match.functions_in_obj() demangled to `key`: the listing's PROC name."""
    symbols = [s.name for s in match.coff.parse(obj).symbols if s.type == 32 and s.section_idx > 0]
    demangled = match.demangle(symbols)
    return next(s for s in symbols if demangled.get(s, s) == key)


def hints(target, addr, code, relocs, names):
    """[(text, offset in ours or None)] for float constants and calls to annotated
    functions that only one side has. `target` is the original's bytes, `relocs`
    ours as match.find returns them."""
    exe = reloccheck.Exe()
    rdata = next(s for s in exe.pe.sections if s.Name.startswith(b".rdata"))
    lo = exe.base + rdata.VirtualAddress
    known = set(names.values())
    consts, calls, where = ({}, {}), (collections.Counter(), collections.Counter()), {}
    for side, data in enumerate((target, code)):
        for i in match.MD.disasm(data, addr):
            off = i.address - addr
            sym = next((v for k, v in relocs.items() if off <= k < off + i.size), None) if side else None
            if i.mnemonic in ("call", "jmp"):
                if not side and i.operands[0].type == match.X86_OP_IMM:
                    sym = names.get(exe.thunk(i.operands[0].imm))
                elif sym and (hexed := re.search(r"(?:FUN|Unk|DAT)_?0*([4-9a-f][0-9a-f]{5})(?!\w)", sym)):
                    sym = names.get(int(hexed[1], 16), sym)  # a local alias of an annotated address
                if sym in known:
                    calls[side][sym] += 1
                    where.setdefault(sym, off if side else None)
            elif i.mnemonic.startswith("f"):
                raw = None
                if sym and sym.startswith("real@"):
                    raw = bytes.fromhex(sym[5:])[::-1]
                elif not side:
                    for o in i.operands:
                        if o.type == match.X86_OP_MEM and not (o.mem.base or o.mem.index) \
                                and lo <= o.mem.disp < lo + rdata.Misc_VirtualSize:
                            raw = exe.read(o.mem.disp, o.size)
                if raw and len(raw) in (4, 8):
                    consts[side].setdefault(raw, off if side else None)
    only = [[v for v in consts[side] if v not in consts[1 - side]] for side in (0, 1)]
    lost = [calls[side] - calls[1 - side] for side in (0, 1)]
    out = []
    for side, who in enumerate(("original", "ours")):
        # a constant or callee missing on one side alone is often just a name we
        # can't resolve (an extern const, a folded function): report swaps only
        if only[0] and only[1]:
            for raw in only[side]:
                value = struct.unpack("<f" if len(raw) == 4 else "<d", raw)[0]
                out.append((f"only {who} reads {'float' if len(raw) == 4 else 'double'} {value!r}", consts[side][raw]))
        if lost[0] and lost[1]:
            for name, k in lost[side].items():
                out.append((f"{who} calls {name} {k} more time(s)", where[name]))
    return out


class Lij1(project.Game):
    root = match.ROOT
    build = match.BUILD

    @functools.cached_property
    def original(self):
        return Original()

    def analysis_flags(self):
        """compile_flags.txt, paths made absolute.

        The toolchain is the one tools/match.py uses: without its headers clang leaves every
        statement with an unknown name (`NULL`) out of the tree, and a rewrite then deletes it.
        For the same reason clang is told to accept what VC8 accepts where a flag can do that."""
        out = []
        for f in (self.root / "compile_flags.txt").read_text().split():
            for name, folder in KITS.items():
                if f.startswith(folder + "/"):
                    f = str(Path(os.environ.get(name, self.root / folder)) / f.removeprefix(folder + "/"))
                    break
            if f != "/TP":
                out.append(f)
        return out + [f"/I{self.root / 'src'}"]

    def analysis_language(self, unit):
        """The language by suffix, the file's directory on the include path."""
        if str(unit).endswith(".c"):
            out = ["/TC", "-Wno-implicit-function-declaration"]
        else:
            out = ["/TP", "/EHsc", "-Wno-c++11-narrowing", "-Wno-address-of-temporary"]
        return out + [f"/I{(self.root / unit).resolve().parent}"]

    def functions(self, selectors, unit=None):
        out = []
        for src, addr, name, _ in targets(selectors):
            try:
                symbol = reloccheck.TU(src, match.compile_tu(src)).symbol(addr, name).name
            except (LookupError, SystemExit):  # still in #if 0, or the file does not compile: object() or compare() says so
                symbol = name
            out.append(project.Function(src, addr, symbol, name))
        return out

    def compiler(self, unit):
        return match.VC8 / "bin"

    def command(self, unit, *options, compiler=None):
        return match.cl_command(unit, *options, compiler=compiler)

    def environment(self):
        tmp = self.root / "build/tmp"
        tmp.mkdir(parents=True, exist_ok=True)
        return dict(os.environ, TMPDIR=str(tmp))

    def windows(self, path):
        return f"Z:{path}"

    def object(self, function):
        try:
            return match.compile_tu(function.unit)
        except SystemExit:
            return None

    def _code(self, function, obj):
        return match.find(match.functions_in_obj(obj), function.name, match.SIG.get((function.unit, function.address)))[0]

    def _bytes(self, function, ours):
        size = self.original.size(function.address, ours)
        return self.original.pe.get_data(function.address - self.original.base, size)

    def compare(self, function, obj):
        code, relocs = self._code(function, obj)
        target, base, exact = self.original.sides(function.address, code, relocs)
        return project.Comparison(target, base, exact, self.original.size(function.address, len(code)), tuple(relocs))

    def frame(self, function, obj):
        tu = reloccheck.TU(function.unit, obj)
        record = tu.symbol(function.address, function.name)
        section = tu.secs[record.section_idx - 1]
        code, callees = bytearray(section.content[record.value:]), {}
        for reloc in section.relocations:
            at = reloc.address - record.value
            if not 0 <= at <= len(code) - 4:
                continue
            if reloc.type == coff.REL32:  # a stand-in address per callee
                stand_in = 0x0F000000 + 16 * len(callees)
                callees[stand_in] = reloc.symbol.name
                struct.pack_into("<i", code, at, stand_in - (function.address + at + 4))
            elif reloc.type == coff.DIR32 and reloc.symbol.section_idx == record.section_idx:  # a jump table
                addend = struct.unpack_from("<I", code, at)[0]
                struct.pack_into("<I", code, at, function.address + reloc.symbol.value - record.value + addend)
        names = {a: mangled for s in reloccheck.sources() if match.annotations(s) and match.obj_path(s).exists()
                 for a, _, mangled in reloccheck.TU(s, match.obj_path(s)).mangled()}
        return project.Frame(bytes(code), self._bytes(function, len(code)).rstrip(PAD), callees.get, names.get)

    def hints(self, function, obj):
        code, relocs = self._code(function, obj)
        return hints(self._bytes(function, len(code)), function.address, code, relocs, self.original.names)

    def variants(self, function, given):
        import spell
        _, texts, said = spell.variants(given, function.unit.read_text(encoding="latin-1"), function.address)

        def score(text):
            def judge(obj):
                got = spell.score((function.unit, function.address, function.name, text, obj))
                return "EXACT" if got.get("exact") else got.get("score", got.get("error"))
            return judge
        return [(said(pick), text, score(text)) for text, pick in sorted(texts.items(), key=lambda i: any(i[1]))]


GAME = Lij1()
project.setup(GAME)

if __name__ == "__main__":
    sys.exit(vc8.run(GAME))

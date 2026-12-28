"""Shared core: paths, PE reading, x86 normalisation, VC6 compile + reloc-masked compare."""
import functools
import hashlib
import os
import pickle
import re
import struct
import subprocess
import sys
import threading
import time
import zlib

import capstone

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import objfn  # noqa: E402  (copied from the Rayman 2 decomp)

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
# Machine paths live in <repo>/local.json (gitignored; see local.json.example).
_LOCAL = os.path.join(ROOT, "local.json")
LOCAL = __import__("json").load(open(_LOCAL)) if os.path.exists(_LOCAL) else {}
R2 = LOCAL.get("r2_repo", "")  # Rayman 2 decomp checkout: sibling source (index building only)

EXE = os.path.join(ROOT, "retail", "PC", "Rayman3.exe")
GAME = os.path.join(ROOT, "Rayman3.exe")  # src/ and include/ of the target
SHIM = os.path.join(ROOT, "tools", "shim")  # C99 stdint.h/intrin.h shims for VC6
CC_INCLUDE = [os.path.join(GAME, "include"), os.path.join(GAME, "src"), SHIM]  # public, then private headers
CC_DEFS = ["/Dinline=__inline", "/DWIN32"]

# Rayman3.exe Rich header (same as Rayman3.exe): c2 13.00.9044 (VC6 SP5 + Processor Pack), LINK 6.00.8447.
VC6 = LOCAL.get("vc6", "")  # Visual C++ 6.0 SP5 + Processor Pack root (holds VC98/ and Common/)
VC6_BIN = [os.path.join(VC6, "VC98", "Bin"), os.path.join(VC6, "Common", "MSDev98", "Bin")]
CC_FLAGS = ["/nologo", "/c"] + os.environ.get("R3_CC_FLAGS", "/O2 /Gy").split()  # see docs/toolchain.md


# ---------------------------------------------------------------- PE
class PE:
    def __init__(self, path):
        self.path = path
        self.data = open(path, "rb").read()
        d = self.data
        pe = struct.unpack_from("<I", d, 0x3C)[0]
        nsec = struct.unpack_from("<H", d, pe + 6)[0]
        opt = pe + 24
        self.base = struct.unpack_from("<I", d, opt + 28)[0]
        self.image_size = struct.unpack_from("<I", d, opt + 56)[0]
        so = opt + struct.unpack_from("<H", d, pe + 20)[0]
        self.sections = []
        for i in range(nsec):
            name = d[so + 40 * i:so + 40 * i + 8].rstrip(b"\0").decode("latin1")
            vs, va, rs, ro = struct.unpack_from("<IIII", d, so + 40 * i + 8)
            ch = struct.unpack_from("<I", d, so + 40 * i + 36)[0]
            self.sections.append((name, self.base + va, max(vs, rs), ro, rs, ch))

    def section_of(self, va):
        for s in self.sections:
            if s[1] <= va < s[1] + s[2]:
                return s
        return None

    def is_code(self, va):
        s = self.section_of(va)
        return bool(s and s[5] & 0x20000000)

    def read(self, va, n):
        s = self.section_of(va)
        if not s:
            return b"\0" * n
        off = va - s[1]
        raw = self.data[s[3] + off:s[3] + min(off + n, s[4])] if off < s[4] else b""
        return raw + b"\0" * (n - len(raw))  # .bss tail

    def cstring(self, va):
        b = self.read(va, 96)
        end = b.find(b"\0")
        if end < 4:
            return None
        s = b[:end]
        if all(32 <= c < 127 or c in (9, 10, 13) for c in s):
            return s.decode("latin1")
        return None


# ---------------------------------------------------------------- x86 normalisation
_cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
_cs.detail = True
_X86_OP_REG, _X86_OP_IMM, _X86_OP_MEM = 1, 2, 3


# members Rayman 3 renamed (its own records, from the PS2 build's debug info)
_R3_MEMBERS = [(r"(?<!uDummy)(->|\.)\s*(uParam|uId)\b", r"\1uDummy.\2"), (r"(->\s*)uwForcedFrame\b", r"\1xForcedFrame"),
               (r"(->\s*)uwCurrentFrame\b", r"\1xCurrentFrame"), (r"(->\s*)sLastFrame\b", r"\1xLastFrame"),
               (r"(->\s*)hMorphList\b", r"\1hMorphChannelList")]


def r3_members(text, volume="Collide"):
    """A sibling's C with the member names Rayman 3 has; `volume`: which of its two volumes hBoundingVolume is."""
    for rx, to in _R3_MEMBERS + [(r"((?:->|,)\s*)hBoundingVolume\b", r"\1h%sBoundingVolume" % volume)]:
        text = re.sub(rx, to, text)
    return text


def normalise(pe, va, code):
    """Compiler-tolerant view of one function.

    Returns (tokens, features, calls): tokens = mnemonic+operand-kinds per instruction;
    features = set of strings / float constants / large immediates it references;
    calls = direct call targets in call order.
    """
    toks, feats, calls = [], set(), []
    lo, hi = pe.base, pe.base + pe.image_size
    for ins in _cs.disasm(code, va):
        kinds = ""
        for op in ins.operands:
            if op.type == _X86_OP_REG:
                kinds += "r"
            elif op.type == _X86_OP_IMM:
                v = op.imm & 0xFFFFFFFF
                if ins.group(capstone.CS_GRP_CALL):
                    calls.append(v)
                    kinds += "c"
                    continue
                if ins.group(capstone.CS_GRP_JUMP):
                    kinds += "j"
                    continue
                if lo <= v < hi:
                    kinds += "a"
                    _addr_feature(pe, v, 4, feats)
                else:
                    kinds += "i"
                    if 0x100 <= v <= 0xFFFFFF00:
                        feats.add("k:%x" % v)
            elif op.type == _X86_OP_MEM:
                d = op.mem.disp & 0xFFFFFFFF
                if op.mem.base == 0 and op.mem.index == 0 and lo <= d < hi:
                    kinds += "A"
                    _addr_feature(pe, d, op.size, feats)
                elif op.mem.index != 0 and lo <= d < hi:
                    kinds += "T"  # table / array of globals
                else:
                    kinds += "m"
        toks.append(ins.mnemonic + "_" + kinds)
    return toks, feats, calls


def _addr_feature(pe, va, size, feats):
    if pe.is_code(va):
        return
    s = pe.cstring(va)
    if s:
        feats.add("s:" + s[:48])
        return
    if size == 4:
        f = struct.unpack("<f", pe.read(va, 4))[0]
        if f == f and f != 0 and 1e-6 < abs(f) < 1e7:
            feats.add("f:%.6g" % f)
    elif size == 8:
        f = struct.unpack("<d", pe.read(va, 8))[0]
        if f == f and f != 0 and 1e-9 < abs(f) < 1e9:
            feats.add("f:%.6g" % f)


def shingles(tokens, n=3):
    if len(tokens) < n:
        return {zlib.crc32("|".join(tokens).encode())}
    return {zlib.crc32("|".join(tokens[i:i + n]).encode()) for i in range(len(tokens) - n + 1)}


# ---------------------------------------------------------------- VC6 compile + compare
CACHE = os.path.join(ROOT, "build", "cache", "obj")  # compile_c results by input hash; R3_NO_CACHE=1 bypasses it
CACHE_DAYS = 14  # entries unused this long are dropped (prune_cache)
_INCLUDE = re.compile(rb'^[ \t]*#[ \t]*include[ \t]*(?:"([^"\n]+)"|<([^>\n]+)>|([^\s"<][^\n]*))', re.M)
_scans = {}  # path -> (mtime_ns, size, sha1, include names), names None when one is a macro


def _scan(path):
    st = os.stat(path)
    hit = _scans.get(path)
    if hit and hit[:2] == (st.st_mtime_ns, st.st_size):
        return hit
    data = open(path, "rb").read()
    found = _INCLUDE.findall(data)
    names = None if any(m for _q, _a, m in found) else sorted({(q or a).decode("latin1") for q, a, _m in found})
    _scans[path] = hit = (st.st_mtime_ns, st.st_size, hashlib.sha1(data).hexdigest(), names)
    return hit


_dirs = {}  # path -> (mtime_ns, lower-case names); a directory's mtime moves when a name in it comes or goes


def _listing(path, listed):
    """The lower-case names in a directory (none if there is no such directory). `listed`: those this compile
    has checked already."""
    names = listed.get(path)
    if names is None:
        try:
            m = os.stat(path).st_mtime_ns
            if _dirs.get(path, (None,))[0] != m:
                _dirs[path] = (m, frozenset(x.lower() for x in os.listdir(path)))
            names = _dirs[path][1]
        except OSError:
            names = frozenset()
        listed[path] = names
    return names


@functools.lru_cache(maxsize=None)
def _parts(name):
    """An include name as (leading "..", lower-case path parts)."""
    parts = os.path.normpath(name).lower().split(os.sep)
    return parts.count(".."), tuple(p for p in parts if p != "..")


def _present(base, names, listed):
    """The files under `base` that the include names (_parts) name."""
    first = {}
    for up, parts in names:
        d = os.path.normpath(os.path.join(base, *[".."] * up)) if up else base
        first.setdefault(d, {}).setdefault(parts[0], []).append(parts)
    out = []
    for d, by in first.items():
        for head in by.keys() & _listing(d, listed):
            path = d + os.sep + head
            out += [path for parts in by[head] if len(parts) == 1 and os.path.isfile(path)]
            rest = [(0, parts[1:]) for parts in by[head] if len(parts) > 1]
            if rest:
                out += _present(path, rest, listed)
    return out


def _compile_key(src, flags, dirs):
    """Hash of all a compile reads: flags, source, and every file an #include (taken or not) could name in the
    include path or in the directory of a file already reached. A header added in front of another changes it
    too. None when an #include names a macro: such a file is always compiled."""
    h = hashlib.sha1(repr((os.path.abspath(src), flags, dirs, _toolchain())).encode())
    dirs = [os.path.normcase(d) for d in dirs]
    seen, todo, near, names, listed = set(), [os.path.normcase(os.path.abspath(src))], [], set(), {}
    while todo:
        path = todo.pop()
        if path in seen:
            continue
        seen.add(path)
        incs = _scan(path)[3]
        if incs is None:
            return None
        d = os.path.dirname(path)
        fresh = {_parts(n) for n in incs} - names
        if d not in near:
            near.append(d)
            todo += _present(d, names, listed)
        names |= fresh
        if fresh:
            for base in near + dirs:
                todo += _present(base, fresh, listed)
    for path in sorted(seen):
        h.update(("%s %s\n" % (path, _scan(path)[2])).encode())
    return h.hexdigest()


@functools.lru_cache(maxsize=1)
def _toolchain():
    return [(f, os.path.getsize(p), os.stat(p).st_mtime_ns) for f in ("CL.EXE", "C1.DLL", "c2.dll")
            for p in [os.path.join(VC6_BIN[0], f)]]


def prune_cache():
    """Drop cache entries no compile has used for CACHE_DAYS."""
    old = time.time() - CACHE_DAYS * 86400
    for dp, _dn, fn in os.walk(CACHE):
        for f in fn:
            p = os.path.join(dp, f)
            try:
                if os.path.getmtime(p) < old:
                    os.remove(p)
            except FileNotFoundError:      # another run writes or prunes the same folder
                pass


def sym_name(sym):
    """obj symbol -> the ledger's name: `_foo`, `_foo@8`, `@foo@4` -> foo; a C++ name (`?f_vRun@CFoo@@QAEXXZ`)
    stays decorated, for it alone tells a class's functions and overloads apart."""
    sym = str(sym)
    return sym if sym.startswith("?") else sym.lstrip("_@").split("@", 1)[0]


# The C++ behaves like two projects (inferred from the code, no build file survives): the engine's own sound files,
# and its effects, listed here, have exception frames, -GX; the sound library usnd has none and calls the tree helpers out of line, -MT.
SND_R3 = {"%s.cpp" % n for n in """snd3d sndactor sndcJingle sndcextraeventactor sndclinkactor sndclinkcallbackresobj
    sndclinkcallbackresobjcont sndclinkmicro sndclinkmicrocont sndclinktypeactor sndclinktypeactorcont
    snddatadirectory sndcdatadirectory sndcbankdesc sndcbankdesccont sndctextfilesrc sndldbin sndcsoundsemaphore sndcsoundsemaphorecont sndmicro sndpostponedplay sndslider sndswitch sndvolume AGO3""".split()}


# the one file of the sound library that retail has without optimisation (inline functions expanded all the same)
SND_NO_OPT = {"sndcpcstaticsample.cpp"}


def compile_c(src, outdir, extra=(), include=()):
    """Compile `src` with Rayman 3's compiler; return (obj_path, stderr+stdout tail) - obj None on error.
    The result comes from build/cache when nothing the compile reads has changed."""
    if src.lower().endswith(".cpp"):
        extra = list(extra) + (["-GX"] if os.path.basename(src) in SND_R3 else ["-MT"])
        if os.path.basename(src) in SND_NO_OPT:
            extra += ["-Od", "-Ob1", "-Oi"]
    dirs = [os.path.abspath(d) for d in list(include) + [os.path.join(VC6, "VC98", "Include")]]
    key = None if os.environ.get("R3_NO_CACHE") else _compile_key(src, CC_FLAGS + list(extra), dirs)
    if key is None:
        return _run_cl(src, outdir, extra, include)
    obj = os.path.join(outdir, os.path.splitext(os.path.basename(src))[0] + ".obj")
    entry = os.path.join(CACHE, key[:2], key)
    if os.path.exists(entry):
        with open(entry, "rb") as f:
            ok, log, code = pickle.load(f)
        os.utime(entry)
        if ok:
            os.makedirs(outdir, exist_ok=True)
            with open(obj, "wb") as f:
                f.write(code)
        return (obj if ok else None), log
    got, log = _run_cl(src, outdir, extra, include)
    # a failure is kept only when it is the source's own (the compiler said so), not a crash or a busy file
    if got or re.search(r"\berror C(?!1033|1083|1090|1060|1001)\d{4}", log):
        os.makedirs(os.path.dirname(entry), exist_ok=True)
        tmp = "%s.%d.%d" % (entry, os.getpid(), threading.get_ident())
        with open(tmp, "wb") as f:
            pickle.dump((bool(got), log, open(got, "rb").read() if got else b""), f)
        try:
            os.replace(tmp, entry)
        except PermissionError:  # another process is reading the same entry: it holds the same result
            os.remove(tmp)
    return got, log


def _run_cl(src, outdir, extra, include):
    os.makedirs(outdir, exist_ok=True)
    env = dict(os.environ)
    env["PATH"] = os.pathsep.join(VC6_BIN + [env.get("PATH", "")])
    env["INCLUDE"] = ";".join(list(include) + [os.path.join(VC6, "VC98", "Include")])
    obj = os.path.join(outdir, os.path.splitext(os.path.basename(src))[0] + ".obj")
    cmd = [os.path.join(VC6_BIN[0], "CL.EXE")] + CC_FLAGS + list(extra) + ["/Fo" + obj, src]
    p = subprocess.run(cmd, env=env, capture_output=True, text=True, errors="replace")
    ok = p.returncode == 0 and os.path.exists(obj)
    return (obj if ok else None), p.stdout + p.stderr


class Target(str):
    """The symbol a relocation names; `call`: the relocation is relative (a call or jump), not an address."""
    call = False


def is_call(code, off, sym=None):
    """Is the relocation at `off` a call or jump? Its type says so; without it (a name read from a database) the byte before
    does, less the instructions that end in that byte otherwise (sub ecx, imm32 and mov [ebp-18h], imm32)."""
    if isinstance(sym, Target):
        return sym.call
    return off >= 1 and code[off - 1] in (0xE8, 0xE9) and code[max(off - 2, 0):off] != b"\x81\xe9" and \
        code[max(off - 3, 0):off] != b"\xc7\x45\xe8"


def _target(r):
    t = Target(r["target"])
    t.call = r["type"] == 0x14
    return t


def obj_functions(obj):
    """{c_name: (code_bytes, reloc_offsets, [(off, target_sym)])} for every defined function."""
    out = {}
    coff = objfn._read_coff(obj)
    for s in coff[2]:
        if s["sclass"] in (2, 3) and s["secnum"] > 0 and s["typ"] == 0x20:  # external or static
            try:
                raw, relocs, _sec = objfn.extract(obj, s["name"], coff)
            except (ValueError, StopIteration):
                continue
            name = sym_name(s["name"])
            end = max([len(raw.rstrip(b"\x90\xcc"))] + [r["off"] + 4 for r in relocs])
            raw = raw[:end]  # drop /Gy alignment padding
            out[name] = (raw, [r["off"] for r in relocs], [(r["off"], _target(r)) for r in relocs])
    return out


_REAL = re.compile(r"__real@(?:4@)?([0-9a-f]{8}|[0-9a-f]{16})$")


_STRING = re.compile(r"_?\?\?_C@_0(\d|[A-P]+@)[A-P]+@(.*)$", re.S)
_STRING_CHAR = re.compile(r"\?\$([A-P])([A-P])|\?(\d)|\?([A-Za-z])|(.)", re.S)


@functools.lru_cache(maxsize=None)
def _string_of(sym):
    """(length, first characters) of the string literal VC6 named `sym` (??_C@_0<length><hash>@<text>), or None."""
    m = _STRING.match(sym)
    if not m:
        return None
    size = m.group(1)
    size = int(size) + 1 if size.isdigit() else functools.reduce(lambda n, c: n * 16 + ord(c) - 65, size[:-1], 0)
    text = bytearray()
    for hi, lo, digit, high, char in _STRING_CHAR.findall(re.sub(r"@.*$", "", m.group(2), flags=re.S)):
        if hi:
            text.append((ord(hi) - 65) * 16 + ord(lo) - 65)
        elif digit:
            text += b",/\\:. \n\t'-"[int(digit):int(digit) + 1]
        else:
            text.append(ord(high) + 128 if high else ord(char))
    return size, bytes(text[:size])


def _string_differs(pe, code, exe, off, sym):
    """The exe's operand does not address the text of the string literal `sym`."""
    want = _string_of(sym)
    if not want:
        return False
    size, text = want
    at = int.from_bytes(exe[off:off + 4], "little") - int.from_bytes(code[off:off + 4], "little")
    try:
        held = pe.read(at, size)
    except Exception:  # no address of the image
        return True
    return held[:len(text)] != text or held[-1:] != b"\0" or (b"\0" not in text[:-1] and held.find(b"\0") != size - 1)


def _real_differs(pe, exe, off, sym):
    """A `__real@` float/double constant operand: does the exe's operand at `off` point to another value?"""
    m = _REAL.match(sym)
    if not m:
        return False
    want = bytes.fromhex(m.group(1))[::-1]
    try:
        return pe.read(struct.unpack_from("<I", exe, off)[0], len(want)) != want
    except Exception:
        return True


GLOBALS = os.path.join(ROOT, "docs", "globals.json")  # {obj symbol: exe address}, written by the match step
_globals = None


def globals_map():
    global _globals
    if _globals is None:
        import json
        _globals = {s: int(a, 16) for s, a in json.load(open(GLOBALS)).items()} if os.path.exists(GLOBALS) else {}
    return _globals


def data_base(code, exe, off):
    """The symbol address an absolute relocation at `off` resolves to in the exe: the exe's operand less
    our addend (a member or element offset, kept in the obj's relocation field)."""
    return (struct.unpack_from("<I", exe, off)[0] - struct.unpack_from("<i", code, off)[0]) & 0xFFFFFFFF


def _global_differs(code, exe, off, sym, bases):
    """A global of known exe address (`bases`): does the exe operand, less our member offset, name another
    address? (A member at another offset than ours, or a function alike but for the global it reads.)"""
    want = bases.get(sym)
    return want is not None and not is_call(code, off, sym) and data_base(code, exe, off) != want


def masked_diff(code, relocs, pe, va, targets=(), bases=None):
    """Count differing bytes between obj code (relocation fields masked) and the exe at `va`.
    `targets` ((offset, symbol) of the relocations): a float constant or string the exe operand does not hold, or a
    global (`bases`, default docs/globals.json) the operand does not address at our member offset, counts its
    4 bytes as differing, so swapped constants, globals and struct members are not EXACT."""
    exe = pe.read(va, len(code))
    bases = globals_map() if bases is None else bases
    mask = set()
    for off in relocs:
        mask.update(range(off, off + 4))
    d = sum(1 for i, (a, b) in enumerate(zip(code, exe)) if i not in mask and a != b)
    return d + _base_split(code, exe, targets) + sum(
        4 for off, sym in targets if off + 4 <= len(exe) and
        (_real_differs(pe, exe, off, str(sym)) or _string_differs(pe, code, exe, off, str(sym))
         or _global_differs(code, exe, off, sym, bases)))


def _base_split(code, exe, targets):
    """Every absolute relocation to one symbol must name one exe base (the exe operand less our addend):
    members or elements at other distances from each other than ours (a struct member moved, an array bound
    off by one) split the base. Counts 4 for each relocation outside the most common base of its symbol."""
    by_sym = {}
    for off, sym in targets:
        if off + 4 <= len(exe) and not is_call(code, off, sym):
            by_sym.setdefault(str(sym), []).append(data_base(code, exe, off))
    n = 0
    for b in by_sym.values():
        n += 4 * (len(b) - max(b.count(x) for x in set(b)))
    return n


def _disasm(code, va, masked):
    out = []
    for ins in _cs.disasm(code, va):
        off = ins.address - va
        text = "%s %s" % (ins.mnemonic, ins.op_str)
        if any(off + k in masked for k in range(ins.size)):
            text = ins.mnemonic + " <reloc>"
        out.append((off, text))
    return out


def asm_diff(code, relocs, pe, va):
    """Aligned instruction diff, ours vs the exe at `va`: [(side '-'|'+', offset, text)], relocations masked."""
    import difflib
    masked = {o + k for o in relocs for k in range(4)}
    ours = _disasm(code, va, masked)
    theirs = [t for t in _disasm(pe.read(va, len(code) + 32), va, masked) if t[0] < len(code)]
    sm = difflib.SequenceMatcher(None, [t[1] for t in ours], [t[1] for t in theirs], autojunk=False)
    out = []
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op != "equal":
            out += [("-", o, t) for o, t in ours[i1:i2]] + [("+", o, t) for o, t in theirs[j1:j2]]
    return out


def diff_hint(code, relocs, pe, va, n=2):
    """The first differing instructions, one line: 'ours: a | b  retail: c | d'."""
    d = asm_diff(code, relocs, pe, va)
    ours = [t for s, _o, t in d if s == "-"][:n]
    theirs = [t for s, _o, t in d if s == "+"][:n]
    return "ours: %s  retail: %s" % (" | ".join(ours) or "-", " | ".join(theirs) or "-")


# ---------------------------------------------------------------- C body extraction
_DEF = re.compile(r"^[A-Za-z_][\w \t\*\(\),]*?\b(\w+)\s*\([^;]*\)\s*$")


_DEF_BRACE = re.compile(r"^(?!typedef|struct|union|enum|extern)[A-Za-z_][\w \t\*]*?\b(\w+)\s*\([^;{}]*\)\s*\{\s*(?:/\*.*)?$")


def c_functions(path):
    """Yield (name, start_line, end_line) for top-level function definitions (column-0 braces)."""
    try:
        lines = open(path, encoding="latin1").read().split("\n")
    except OSError:
        return
    i, n = 0, len(lines)
    while i < n:
        if lines[i].startswith("{"):
            # walk back over the (possibly multi-line, possibly K&R) declarator
            j, head = i - 1, ""
            while j >= 0 and j > i - 24 and lines[j].strip() and not lines[j].rstrip().endswith((";", "}")) \
                    and not lines[j].startswith("#") and not lines[j].strip().startswith(("/*", "*", "//")):
                head = lines[j].strip() + " " + head
                j -= 1
            head = re.sub(r"/\*.*?(\*/|$)|//.*", " ", head)
            m = re.search(r"\b(\w+)\s*\(", head)
            k = i + 1  # function bodies close with a column-0 brace (CPA and R2 style)
            while k < n and not lines[k].startswith("}"):
                k += 1
            if m and m.group(1) not in ("if", "while", "for", "switch", "return", "sizeof"):
                yield m.group(1), j + 2, k + 1
            i = k + 1
        elif _DEF_BRACE.match(lines[i]):  # CPA also writes `type name (args){` on one line
            k = i + 1
            while k < n and not lines[k].startswith("}"):
                k += 1
            name = _DEF_BRACE.match(lines[i]).group(1)
            if name not in ("if", "while", "for", "switch", "return", "sizeof") and k < n:
                yield name, i + 1, k + 1
            i = k + 1
        else:
            i += 1


def read_lines(path, a, b):
    return "\n".join(open(path, encoding="latin1").read().split("\n")[a - 1:b])


# ---------------------------------------------------------------- measurement (one path for every tool)
def retail_target(code, pe, va, off, sym=None):
    """The exe address the relocation at `off` of `code`, matched at `va`, names: a call's target or an operand's base."""
    exe = pe.read(va, off + 4)
    if is_call(code, off, sym):
        return (va + off + 4 + struct.unpack_from("<i", exe, off)[0]) & 0xFFFFFFFF
    return data_base(code, exe, off)


def measure_tu(src, want, pe=None, defs=(), inc=(), hints=None, targets=None):
    """Compile `src` once and byte-check each {name: va} in `want` against Rayman3.exe.

    Returns ({name: (verdict, diffs, length)}, compiler_log). verdict: EXACT | DIFF | NOSYM | CCERR.
    `hints` (a dict) receives diff_hint() for each DIFF, `targets` {symbol: exe address} for each EXACT.
    """
    import tempfile
    pe = pe or PE(EXE)
    with tempfile.TemporaryDirectory() as tmp:
        obj, log = compile_c(os.path.abspath(src), tmp, CC_DEFS + list(defs), list(inc) + CC_INCLUDE)
        if not obj:
            return {n: ("CCERR", None, None) for n in want}, log
        fns = obj_functions(obj)
    out = {}
    for name, va in want.items():
        f = fns.get(sym_name(name))
        if not f:
            out[name] = ("NOSYM", None, None)
            continue
        d = masked_diff(f[0], f[1], pe, va, f[2])
        out[name] = ("EXACT" if d == 0 else "DIFF", d, len(f[0]))
        if d and hints is not None:
            hints[name] = diff_hint(f[0], f[1], pe, va)
        if d == 0 and targets is not None:
            targets[name] = {sym_name(sym): retail_target(f[0], pe, va, off, sym) for off, sym in f[2]}
    return out, log


def first_error(log):
    for ln in log.split("\n"):
        if " error " in ln or "fatal error" in ln:
            return ln.split("\\")[-1].strip()[:200]
    return log.strip().split("\n")[-1][:200]

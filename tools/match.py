#!/usr/bin/env python3
"""Byte-match one function of our C against Rayman3.exe (VC6 SP5+PP, relocations masked).

  python tools/match.py SYM --addr 0x00401234 --src src/IPT/IPT_Main.c [--flags "-O2 -Gy"] [-q]

Exit 0 EXACT, 1 differs, 2 error. Without -q a differing function prints an aligned
instruction diff (relocated operands masked on both sides).
"""
import argparse
import os
import sys
import tempfile

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "lib"))
import core  # noqa: E402



def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("sym")
    ap.add_argument("--addr", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("--flags", help="replace the default -O2 -Gy")
    ap.add_argument("-I", dest="inc", action="append", default=[], help="extra include dir")
    ap.add_argument("-D", dest="defs", action="append", default=[], help="extra define")
    ap.add_argument("-q", action="store_true")
    a = ap.parse_args()
    if a.flags:
        core.CC_FLAGS[2:] = a.flags.split()
    va = int(a.addr, 16)
    with tempfile.TemporaryDirectory() as tmp:
        obj, log = core.compile_c(os.path.abspath(a.src), tmp, core.CC_DEFS + ["/D" + d for d in a.defs],
                                  a.inc + core.CC_INCLUDE)
        if not obj:
            print(log.strip())
            sys.exit(2)
        fns = core.obj_functions(obj)
    name = a.sym.lstrip("_@").split("@", 1)[0]
    if name not in fns:
        print("symbol %s not in obj (have %d functions)" % (name, len(fns)))
        sys.exit(2)
    code, relocs, targets = fns[name]
    pe = core.PE(core.EXE)
    diffs = core.masked_diff(code, relocs, pe, va, targets)
    print("%s %08X len=%d relocs=%d diffs=%d -> %s" % (name, va, len(code), len(relocs), diffs,
                                                       "EXACT" if diffs == 0 else "DIFF"))
    if diffs and not a.q:
        for side, off, text in core.asm_diff(code, relocs, pe, va):
            print("  %s %04x %-36s %s" % (side, off, text, "ours" if side == "-" else "retail"))
    sys.exit(0 if diffs == 0 else 1)


if __name__ == "__main__":
    main()

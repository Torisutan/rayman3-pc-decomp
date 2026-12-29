# Building and checking

Requirements
- Your own `Rayman3.exe` (PC, GOG build, MD5 `319d6bb9d352fb9f1b33a4cdc8e5c03d`) at `retail/PC/Rayman3.exe`.
- Visual C++ 6.0 SP5 with the Processor Pack (C2 13.00.9044). Copy `local.json.example` to
  `local.json` and set `vc6` to the folder holding `VC98/` and `Common/`.
- Python 3 with `capstone` (`pip install capstone`).

Commands
- `python tools/check.py` compiles every source file once and compares each function in
  `docs/ledger.json` with your exe (relocated operands masked). It prints one line per
  function that is not as recorded and exits 1 if any EXACT function no longer matches.
- `python tools/match.py SYM --addr 0x... --src Rayman3.exe/src/MOD/File.c` checks one function and
  prints an aligned instruction diff when it differs.

Compiler flags: `/c /O2 /Gy /Dinline=__inline /DWIN32 /W1`, include path
`Rayman3.exe/include;Rayman3.exe/src;tools/shim`.

## Linking a whole program

`Rayman3.exe/src` holds byte-exact functions only, so it does not link alone. `drafts/src` holds the rest:

- A file in `drafts/src` replaces the file of the same path in `Rayman3.exe/src`; one without a counterpart is added.
  Compile it with the same include path, plus the folder of the file it replaces. `.cpp` files need `/GX` or `/MT` as in
  `tools/lib/core.py`.
- Most of these files repeat the exact functions and add the ones that are **not byte-exact**: the same logic as far as known,
  but a fault in a linked program is most likely there. Known to differ: `GLI_vResetVertexColorsForIPO` has an empty body, where
  the game walks the elements and calls an empty function for each; `FUN_00491eb0` is plain C where the game has MMX assembler.
- `drafts/src/folded` holds functions the retail linker merged with equal ones, so that the exe shows them under one address
  only. Each body is either byte-exact at that address or calls the function that stands there.

Libraries (`docs/library.json` gives library and object file of each library function in the exe):

| Library | Version |
|---|---|
| C runtime | `LIBCMT.LIB` of Visual C++ 6.0, and `OLDNAMES.LIB` for `itoa`, `strupr`, `stricmp`, `fileno` |
| Direct3D, DirectInput, DirectSound | import libraries, `dxguid.lib` and `d3dx8.lib` of the DirectX 8.1 SDK |
| Bink | the game's `binkw32.dll`; make an import library from its exports |
| libpng, zlib | 1.0.9, 1.1.3 |
| IJG jpeg | 6b |
| maplay (MPEG audio) | 1.90, `mp1A_src`; the game's own `Ibitstream` and `Obuffer` (`SND/maplay.hpp`) replace the library's. Its `header.cpp` still calls `Ibitstream::file_size() const`, which the game's class lacks and never needs: take those two functions out or add a stub |
| Windows | `user32 gdi32 advapi32 kernel32 shell32 winmm shlwapi uuid` |

Checked on 2026-12-30: this tree and these libraries link with LINK 6.00 without an unresolved symbol. That program has not been run.

Not here: the resources of the exe (icon, dialogs, version).

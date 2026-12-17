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

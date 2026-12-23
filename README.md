# rayman3-pc-decomp

A decompilation of the PC version of **Rayman 3: Hoodlum Havoc** (`Rayman3.exe`, GOG build,
MD5 `319d6bb9d352fb9f1b33a4cdc8e5c03d`). The goal is C source that rebuilds a **byte-identical**
`Rayman3.exe` with the original toolchain (Visual C++ 6.0 SP5 + Processor Pack, LINK 6.00.8447,
`-O2 -Gy`), written the way the engine's own source was written: CPA module layout, CPA names,
public headers per module with an umbrella header, private headers beside the sources.

## Status

**`Rayman3.exe`**: 5905 functions in `.text` (1,238,655 bytes, statically linked C runtime included). **1494 are byte-exact** (10.76% of the code); 131 more compile to the right length but differ.

| Module | Byte-exact | Exact bytes |
|---|---:|---:|
| AI | 477 | 49,888 |
| GAM | 499 | 35,536 |
| Ago | 56 | 9,032 |
| COL | 39 | 6,377 |
| MEC | 47 | 5,158 |
| GEO | 40 | 4,834 |
| Ipt | 70 | 3,041 |
| HMU | 34 | 2,256 |
| SPO | 32 | 2,130 |
| Tmr | 10 | 1,972 |
| SCT | 29 | 1,826 |
| GLI | 28 | 1,809 |
| TXT | 18 | 1,573 |
| Ino | 12 | 1,276 |
| FIL | 6 | 1,131 |
| IPO | 7 | 861 |
| SAI | 14 | 725 |
| ISI | 8 | 631 |
| Erm | 5 | 559 |
| PLD | 13 | 477 |
| MOR | 5 | 425 |
| GMT | 14 | 324 |
| RND | 4 | 321 |
| Mat | 3 | 278 |
| MMG | 6 | 253 |
| MNC | 5 | 244 |
| MTH | 2 | 135 |
| SHW | 4 | 111 |
| fmn | 2 | 47 |
| DPT | 2 | 40 |
| rm3 | 2 | 36 |
| VIG | 1 | 34 |

_Generated on 2026-12-23._

Progress is also published as an objdiff report (`docs/progress/report.json`) for
[recomp.fyi](https://recomp.fyi).

## How it works

- Rayman 3 runs on Ubisoft's CPA / OpenSpace engine (the Rayman 2 and Rayman M engine, one generation
  later). The Rayman 3 PS2 decompilation ([ray3](https://github.com/LawlessCowboy/ray3)) holds the same
  game's C, with real names and struct layouts from its debug information.
- That C is turned into PC source mechanically: the PS2-only parts (vector-unit code, PS2 alignment)
  are left out or packed as the PC build packs them, its per-file type dumps are folded into shared
  CPA-style headers, and each file is compiled with the retail compiler.
- Every function is compared byte for byte with the same function in your `Rayman3.exe`, with
  relocated operands (calls, globals) masked. Only byte-exact function bodies are kept;
  `docs/ledger.json` lists them.
- Nothing from the game is stored here: the tools read your own copy of the executable.

## Building and checking

See [BUILDING.md](BUILDING.md). In short: put your own `Rayman3.exe` in `retail/PC/`, point
`local.json` at a Visual C++ 6.0 SP5 + Processor Pack install, then

```
python tools/check.py                       # re-measure every function in docs/ledger.json
python tools/match.py SYM --addr 0x00401234 --src Rayman3.exe/src/MOD/File.c
```

This repository is generated from the working tree by an export; progress lands here with each sync.

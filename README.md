# rayman3-pc-decomp

A decompilation of the PC version of **Rayman 3: Hoodlum Havoc** (`Rayman3.exe`, GOG build,
MD5 `319d6bb9d352fb9f1b33a4cdc8e5c03d`). The goal is C source that rebuilds a **byte-identical**
`Rayman3.exe` with the original toolchain (Visual C++ 6.0 SP5 + Processor Pack, LINK 6.00.8447,
`-O2 -Gy`), written the way the engine's own source was written: CPA module layout, CPA names,
public headers per module with an umbrella header, private headers beside the sources.

## Status

**`Rayman3.exe`**: 5711 functions of the game in `.text` (1,131,219 bytes). **4946 are byte-exact** (73.90% of the code); 12 more compile to the right length but differ.

Not counted: 418,124 bytes of third-party code linked into the exe (Visual C++ runtime, Direct3D 8.1 utility library, libpng 1.0.9, zlib 1.1.3, IJG jpeg 6b, the MPEG audio decoder of maplay 1.90), matched against builds of those libraries, not decompiled.

| Module | Byte-exact | Exact bytes |
|---|---:|---:|
| AI | 964 | 220,086 |
| GAM | 1025 | 144,875 |
| SND | 1274 | 137,933 |
| Ago | 227 | 71,678 |
| GLI | 446 | 65,990 |
| MEC | 102 | 40,697 |
| COL | 90 | 29,862 |
| Mat | 44 | 19,503 |
| Ipt | 173 | 15,380 |
| Ino | 60 | 12,206 |
| FIL | 50 | 11,686 |
| GEO | 59 | 9,680 |
| TXT | 29 | 7,423 |
| SPO | 49 | 6,459 |
| SCT | 43 | 4,757 |
| MMG | 22 | 4,209 |
| MOR | 16 | 3,868 |
| IPO | 19 | 3,234 |
| MNC | 10 | 3,157 |
| VID | 23 | 2,767 |
| SHW | 9 | 2,699 |
| VIG | 15 | 2,403 |
| Tmr | 16 | 2,401 |
| HMU | 34 | 2,256 |
| rm3 | 30 | 2,038 |
| PLD | 27 | 1,972 |
| SAI | 21 | 1,765 |
| ISI | 12 | 1,190 |
| Erm | 9 | 1,069 |
| RAY | 4 | 858 |
| DPT | 16 | 497 |
| MTH | 4 | 353 |
| GMT | 16 | 348 |
| RND | 4 | 321 |
| PIC | 1 | 259 |
| PCS | 1 | 72 |
| fmn | 2 | 47 |

_Generated on 2026-12-25._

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

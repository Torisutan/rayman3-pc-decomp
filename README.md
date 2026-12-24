# rayman3-pc-decomp

A decompilation of the PC version of **Rayman 3: Hoodlum Havoc** (`Rayman3.exe`, GOG build,
MD5 `319d6bb9d352fb9f1b33a4cdc8e5c03d`). The goal is C source that rebuilds a **byte-identical**
`Rayman3.exe` with the original toolchain (Visual C++ 6.0 SP5 + Processor Pack, LINK 6.00.8447,
`-O2 -Gy`), written the way the engine's own source was written: CPA module layout, CPA names,
public headers per module with an umbrella header, private headers beside the sources.

## Status

**`Rayman3.exe`**: 5559 functions of the game in `.text` (1,082,993 bytes). **4029 are byte-exact** (48.89% of the code); 59 more compile to the right length but differ.

Not counted: 418,124 bytes of third-party code linked into the exe (Visual C++ runtime, Direct3D 8.1 utility library, libpng 1.0.9, zlib 1.1.3, IJG jpeg 6b, the MPEG audio decoder of maplay 1.90), matched against builds of those libraries, not decompiled.

| Module | Byte-exact | Exact bytes |
|---|---:|---:|
| SND | 1271 | 137,567 |
| AI | 659 | 99,459 |
| GAM | 766 | 66,400 |
| GLI | 373 | 53,871 |
| MEC | 96 | 35,560 |
| COL | 83 | 24,631 |
| Mat | 39 | 18,275 |
| Ago | 93 | 18,123 |
| Ipt | 171 | 15,002 |
| Ino | 60 | 12,206 |
| FIL | 51 | 11,725 |
| GEO | 54 | 9,051 |
| SPO | 46 | 5,837 |
| TXT | 22 | 3,486 |
| SCT | 31 | 2,531 |
| Tmr | 16 | 2,401 |
| HMU | 34 | 2,256 |
| rm3 | 30 | 2,038 |
| PLD | 25 | 1,815 |
| MMG | 12 | 1,297 |
| IPO | 7 | 861 |
| SAI | 17 | 816 |
| ISI | 10 | 793 |
| Erm | 5 | 559 |
| MOR | 7 | 556 |
| VID | 8 | 462 |
| VIG | 8 | 436 |
| MTH | 4 | 353 |
| GMT | 14 | 324 |
| RND | 4 | 321 |
| MNC | 4 | 228 |
| SHW | 5 | 151 |
| fmn | 2 | 47 |
| DPT | 2 | 40 |

_Generated on 2026-12-24._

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

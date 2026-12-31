# rayman3-pc-decomp

A decompilation of the PC version of **Rayman 3: Hoodlum Havoc** (`Rayman3.exe`, GOG build,
MD5 `319d6bb9d352fb9f1b33a4cdc8e5c03d`). The goal is C source that rebuilds a **byte-identical**
`Rayman3.exe` with the original toolchain (Visual C++ 6.0 SP5 + Processor Pack, LINK 6.00.8447,
`-O2 -Gy`), written the way the engine's own source was written: CPA module layout, CPA names,
public headers per module with an umbrella header, private headers beside the sources.

**SDL port:** [rayman3-pc-sdl](https://github.com/Torisutan/rayman3-pc-sdl), the platform independent port based on this decompilation.

## Status

**`Rayman3.exe`**: 5836 functions of the game in `.text` (1,185,898 bytes). **5627 are byte-exact** (95.00% of the code); 0 more compile to the right length but differ.

Not counted: 421,214 bytes of third-party code linked into the exe (Visual C++ runtime, Direct3D 8.1 utility library, libpng 1.0.9, zlib 1.1.3, IJG jpeg 6b, the MPEG audio decoder of maplay 1.90), matched against builds of those libraries, not decompiled.

| Module | Byte-exact | Exact bytes |
|---|---:|---:|
| AI | 1029 | 260,118 |
| SND | 1574 | 171,746 |
| GAM | 1076 | 171,033 |
| GLI | 580 | 164,842 |
| Ago | 291 | 102,735 |
| MEC | 116 | 68,710 |
| COL | 92 | 32,493 |
| Mat | 48 | 22,271 |
| Ipt | 176 | 17,362 |
| FIL | 53 | 13,861 |
| Ino | 64 | 13,021 |
| GEO | 61 | 12,326 |
| SPO | 58 | 9,382 |
| SCT | 47 | 9,322 |
| TXT | 32 | 9,287 |
| PLD | 34 | 7,248 |
| MOR | 19 | 5,333 |
| MMG | 21 | 4,160 |
| IPO | 20 | 3,557 |
| ISI | 16 | 3,164 |
| MNC | 10 | 3,157 |
| HMU | 36 | 2,805 |
| VID | 23 | 2,767 |
| SHW | 8 | 2,673 |
| rm3 | 31 | 2,466 |
| VIG | 17 | 2,463 |
| Tmr | 16 | 2,401 |
| SAI | 21 | 1,765 |
| RAY | 5 | 1,140 |
| Erm | 9 | 1,069 |
| DPT | 16 | 497 |
| MTH | 4 | 353 |
| GMT | 16 | 348 |
| RND | 4 | 321 |
| PIC | 1 | 259 |
| PCS | 1 | 72 |
| fmn | 2 | 47 |

_Generated on 2026-12-30._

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

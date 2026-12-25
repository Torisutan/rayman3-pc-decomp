# rayman3-pc-decomp

A decompilation of the PC version of **Rayman 3: Hoodlum Havoc** (`Rayman3.exe`, GOG build,
MD5 `319d6bb9d352fb9f1b33a4cdc8e5c03d`). The goal is C source that rebuilds a **byte-identical**
`Rayman3.exe` with the original toolchain (Visual C++ 6.0 SP5 + Processor Pack, LINK 6.00.8447,
`-O2 -Gy`), written the way the engine's own source was written: CPA module layout, CPA names,
public headers per module with an umbrella header, private headers beside the sources.

## Status

**`Rayman3.exe`**: 5637 functions of the game in `.text` (1,104,506 bytes). **4616 are byte-exact** (63.45% of the code); 45 more compile to the right length but differ.

Not counted: 418,124 bytes of third-party code linked into the exe (Visual C++ runtime, Direct3D 8.1 utility library, libpng 1.0.9, zlib 1.1.3, IJG jpeg 6b, the MPEG audio decoder of maplay 1.90), matched against builds of those libraries, not decompiled.

| Module | Byte-exact | Exact bytes |
|---|---:|---:|
| AI | 834 | 160,287 |
| SND | 1274 | 137,933 |
| GAM | 995 | 136,986 |
| GLI | 377 | 54,434 |
| MEC | 98 | 40,431 |
| Ago | 202 | 36,929 |
| COL | 89 | 29,390 |
| Mat | 40 | 18,295 |
| Ipt | 171 | 15,002 |
| Ino | 60 | 12,206 |
| FIL | 49 | 11,547 |
| GEO | 57 | 9,514 |
| SPO | 47 | 5,889 |
| SCT | 39 | 3,712 |
| TXT | 23 | 3,513 |
| MNC | 10 | 3,157 |
| SHW | 8 | 2,578 |
| Tmr | 16 | 2,401 |
| HMU | 34 | 2,256 |
| rm3 | 30 | 2,038 |
| PLD | 26 | 1,952 |
| MMG | 16 | 1,506 |
| ISI | 12 | 1,190 |
| VID | 11 | 1,015 |
| IPO | 8 | 868 |
| RAY | 4 | 858 |
| MOR | 10 | 839 |
| VIG | 11 | 828 |
| SAI | 17 | 816 |
| Erm | 5 | 559 |
| DPT | 16 | 497 |
| MTH | 4 | 353 |
| GMT | 16 | 348 |
| RND | 4 | 321 |
| PIC | 1 | 259 |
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

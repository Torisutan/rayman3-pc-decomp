# rayman3-pc-decomp

A decompilation of the PC version of **Rayman 3: Hoodlum Havoc** (`Rayman3.exe`, GOG build,
MD5 `319d6bb9d352fb9f1b33a4cdc8e5c03d`). The goal is C source that rebuilds a **byte-identical**
`Rayman3.exe` with the original toolchain (Visual C++ 6.0 SP5 + Processor Pack, LINK 6.00.8447,
`-O2 -Gy`), written the way the engine's own source was written: CPA module layout, CPA names,
public headers per module with an umbrella header, private headers beside the sources.

## Status

**`Rayman3.exe`**: 5430 functions in `.text` (1,198,469 bytes, statically linked C runtime included). **654 are byte-exact** (4.14% of the code); 148 more compile to the right length but differ.

| Module | Byte-exact | Exact bytes |
|---|---:|---:|
| GAM | 276 | 17,523 |
| AI | 112 | 10,006 |
| Ago | 26 | 3,985 |
| GEO | 21 | 3,187 |
| COL | 21 | 2,313 |
| HMU | 30 | 2,184 |
| Ipt | 39 | 1,695 |
| MEC | 17 | 1,419 |
| TXT | 16 | 1,384 |
| SCT | 23 | 1,352 |
| SPO | 20 | 1,263 |
| IPO | 5 | 845 |
| SAI | 11 | 642 |
| RND | 3 | 279 |
| Erm | 2 | 253 |
| MNC | 5 | 244 |
| GMT | 10 | 241 |
| MOR | 3 | 180 |
| ISI | 4 | 172 |
| Mat | 2 | 137 |
| PLD | 2 | 116 |
| SHW | 3 | 73 |
| Tmr | 1 | 43 |
| DPT | 1 | 34 |
| fmn | 1 | 20 |

_Generated on 2026-12-18._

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

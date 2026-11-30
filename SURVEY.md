# NG -- static survey

Static sweep of the unseeded disassembly (analyze coverage + bottleneck
grep per bank .s). Base first, Redux compared after.

## 2026-11-30 -- first sweep (both ROMs ROM-PARITY-OK)

Unseeded analyze coverage (code pct, harvest entries):
- b0 0.0% (no entries, data bank)
- b1 0.0% (no entries, data bank)
- b2 0.0% (no entries, data bank)
- b3 2.9% (7 entries)
- b4 13.8% (24 entries)
- b5 4.2% (15 entries)
- b6 4.3% (11 entries)
- b7 54.9% (harvest + fixed refs + vectors)
Redux identical shape (same coverage, 4-byte diff only).

Static grep (base auto .s):
- b0/b1/b2 ind-jmp=0 mmc1-writes=0 jsr=0 (data)
- b3 ind-jmp=0 mmc1-writes=0 jsr=1
- b4 ind-jmp=0 mmc1-writes=0 jsr=85
- b5 ind-jmp=0 mmc1-writes=0 jsr=11
- b6 ind-jmp=0 mmc1-writes=0 jsr=12
- b7 ind-jmp=0 mmc1-writes=10 jsr=223
No computed jmp in discovered code yet -- dispatch model TBD (fixed-bank
helpers + RTS discipline expected; mine from tracer edges).

Boot tracer (ngtrace, 300f, no tape):
- reset FFDA, 2575388 insns, 297 NMIs, 11733 mmc_writes, final C031/bank7
- edge total 15068: JSR b4 3043 / b5 2559 / b6 402 / b3 297 / b1 20;
  JMP b5 2841 / b4 80 / b6 216; JMP-ind b5 569 / b6 3;
  RTS-mismatch b5 1577 / b4 989 (dispatch tails?); NMI 297; MMC 1749
  (banks 3/4/5/6 + b1 E819 x20; no b0/b2)
- live JSR targets (47 uniq): b4 8000/80BE/817D/8181/8192/81AA/81CF/...
  b5 8013/80A8/80D6/8193/BFB3, b6 8157/8166/818E/81A4/..., fixed C028/E819
  + b3 8000 x297 (per-frame driver?), b1 E819 x20
- mmc only 1/3/4/5/6 (no 0/2/7-fixed); banks 0-2 never mapped in boot

Read: mapper control lives in fixed bank 7 (STA BFFF/DFxx serial idiom,
per RE notes 9 textbook runs). No SRAM traffic expected (no battery).
Lift starts at banks 3/4/5/6/7 + fixed; banks 0-2 mined on first touch.

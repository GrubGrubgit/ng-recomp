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

## 2026-11-30 -- pilot lift + parity (HANDOFF.md has the full story)

Seeded analyze coverage (tentries landed, base / redux):
- b0 0.0% / 0.0% (data)  b1 0.0% / 0.0% (data)  b2 0.0% / 0.0% (data)
- b3 5.7% (931B: trap-mined 80F4..84D7 set + 8000/83CB/83E6/84C3/84D7)
- b4 13.8% (2254B: harvest JSR targets 8000/80BE/... live in boot+start)
- b5 4.2% (695B + 8003/8006 vec)  b6 4.3% (703B + 8000)  b7 56.5% (9253B, fixed bank)
- Redux identical shape (4 data bytes move no code; same tentries).

Tracer (ngtrace, 1500f start tape 0 0 / 200 8): 1495 NMIs, ends b5 $80CD (gameplay). Per-frame driver b3 8000 (JSR x297 in boot); $00F6 sound/slot vec fan at b3 837A->(00F6) with one-level-unwind targets (RTS-mismatch ty4 edges, all landing 82D9); trampolines BFB3/L8312 + twins (5,0x80A8),(6,0x818E) consuming PLA/PLA+JMP-ind; main parks in b4 L823B/L8250/L8255 vblank spins, NMI handler runs the frame.

Lift: TRAMPOLINE_TAILCALLS + always-win + $2002-pure-read + DMA+512. Engine: boot 65 NMIs / start 1507 NMIs, traps=0. Parity: VRAM 0 everywhere (boot, 1500 start walls, Redux A/B). Known-benign: sample-phase S/stack diffs; NMI-S-DRIFT chain F7->2B (legit surgery, 1:1 modeled); $0600/sound-slot scheduling divergence (video-clean, APU-needs-cycle-exactness).

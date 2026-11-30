# NG (USA) -- static recompilation repo

Portable higher-level (C) recompilation of NG (USA, NES, MMC1, no battery).
Input: the verified disassembly in ../ng-disasm (plus ../work/roms-new assets).
No ROMs or copyrighted bytes are committed here -- only original code.

Single lift + 4 tweak flags cover both base + Redux v1.0 (Redux is a 4-byte
tuning hack, not a ROM variant; Redux ROM stays A/B parity ground truth):
- b0 B56B enemy_damage[bird] 3->1
- b7 E1A3 hurt knockback speed_x 1->0
- b7 EEF5 drift_speed 00.80->01.80
- b7 E3D8 area wrap-back LDX 10->12

Status (2026-11-30, scaffold): disasm ROM-PARITY-OK both variants, boot
tracer green (300f, 297 NMIs, fixed C031). Lift starts at banks 4/5/6/7
(boot-live) + fixed vectors; banks 0-2 are data (no code in unseeded
rebuild, no boot JSRs).

Layout (mirrors z2-recomp):
- tools/lift/mkpilot.sh -- full lift (to be ported from z2; MMC1 no-SRAM
  runtime, NMI F91A, no trampoline expected yet).
- gen/bank*.c -- committed lifted C (primary rebuilds without lifting).
- build/engine/combined.c -- committed linked TU (force-added).
- tapes/ng_*.tape -- regression tapes.
- tools/engine/parity_check.py -- engine vs tracer snap compare.
- HANDOFF.md -- lift history, entry points, VEC/ADDRMAP, smoke (at handoff).

Build (once mkpilot lands):
  cd tools/lift && sh mkpilot.sh

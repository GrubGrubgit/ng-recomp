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

Status (2026-11-30, flags + mash mining done -- see HANDOFF.md)

- Disasm ROM-PARITY-OK both variants (9/9 banks + full ROM; seeded code: b0-2 0.0%, b3 5.7%, b4 13.8%, b5 4.2%, b6 4.3%, b7 56.5%).
- Lift banks 3+4+5+6+7 -> C (mkpilot.sh): addrmap 795/795, 0 diagnostics; engine traps=0 on boot (67 NMIs), Start tape (1507 NMIs), mash/mash2 tapes (3200 NMIs). Tweak flags: --redux/--base/--bird=N/--knock=N/--drift=N/--wrap=N (auto-detect from ROM by default).
- Parity vs tracer (wall W <-> frame W+1), dense: boot vram 0; start base+redux 1507/1507 walls vram 0; mash 2347/2347 walls vram 0 (tracer 20M-insn cap). Tweak sites verified by construction + neutrality, not yet executed (no hit-taking gameplay tape yet); base==redux snaps on all current tapes. RAM diffs are sample-phase (stack depth) + sound-slot scratch (see HANDOFF.md).
- Layout: tools/lift/mkpilot.sh (MMC1 no-SRAM runtime, NMI F91A), gen/bank*.c (reserved for committed C, empty), tools/engine/parity_check.py, HANDOFF.md (history/entries/VEC/smoke), tapes/ng_*.tape.

Build: cd tools/lift && sh mkpilot.sh

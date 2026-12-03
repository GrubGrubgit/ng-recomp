# NG data-table RE (pack/editor side)

Static + census ground truth for future frontend pack modules
(ngstats/ngrooms/ngchr/ngsongs). No engine behavior change; this file
is notes only. Census method: throwaway winlog harness (RD/WR to
0x8000-0xBFFF + SRAM + completed MMC register writes), t20 12000
walls (room 0 full + room-1 entry), traps=0. Counts below are that run.

## 1. Bank access map (distinct cells / total hits, 12k walls)

- bank0: 598 / 27392 (data tables; per-frame poll cluster + stats)
- bank1: 672 / 33688 (hot base table + area blocks)
- bank2: 984 / 799950 (room data; hottest bank by far)
- bank3: 1450 / 89850 (code bank; sound tables 0x3661+; see 2.7)
- bank4: 206 / 659 | bank5: 84 / 22096 | bank6: 708 / 1720
- bank7: 139 / 577358 (fixed; dispatch core, few cells, ultra-hot)
- sram(8): 36 / 198 (only 0x7FD6-0x7FFF, max 14 hits: near-unused)

## 2. Verified tables (ROM offsets are file offsets, headerless base)

### D1. Enemy damage table: bank0 +0x3560, 50 bytes, kind-indexed

- Bytes 0x3560-0x3591: kinds 00-43 deal 01/02/03; bytes 0x358C-0x3591
  (kinds 44-49) read 0xFF = unused (those LC195 entries ARE the boxer
  action routines, never table-looked-up). Exactly 50 = kinds 00-49.
- PROOF: Redux bird byte at CPU 0xB56B (= bank off 0x356B, index 0x0B)
  reads 03 base / 01 redux. Barbarian kind 0x17 -> 0x3577 = 02, matches
  the 2-damage room-1 intro kill (hp02 -> dead). Boxer kind00 = 01.
- Pack shape: ngstats.js damage[50], overlay patch {prg0, 0x3560+i, byte}.
  Same mechanism as the Redux tune itself (1-byte overlay).

### D2. Adjacent stat block: bank0 +0x3530-0x355F (semantics OPEN)

- 48 bytes, mostly 00: sparse 02 at 0x353E; 10s at 0x3547-49/4D/51/53;
  20 at 0x354F-50; 80 at 0x3552-53; ff ff ff ff at 0x355C-5F.
- Singleton read addrs in range (12k run): 3530(41) 3533-34 3539 3543
  3560 3563-64 3569 3573. Absolute reads, not indexed sweeps.
- CLOSED 2026-12-03: per-kind MAX HP, kind-indexed kinds 00-47
  (48 bytes; kinds 44-47 = FF unused, never spawn; kinds 48-49 have
  no entry). Proof: (1) all 17 bank7 spawn sites do A=table[$B530+Y]
  (Y=kind) -> WR $0490+X (slot HP); (2) sword hits run b7_LDEB3
  (SBC #$01 on $0490+X, store) with death on borrow (b7_entry_DF3A);
  (3) b7_entry_D492 tiers behavior/score on HP thresholds 10/5;
  (4) live spawn watch (tools/ng-hpwatch.mjs) on stage 1-1: kinds
  03/09/04/13 spawn with HP 0 and die on first hit. Hits-to-kill =
  HP+1. Values: mostly 0 (1-hit: boxer, bird 0x0B); 02 at kind 0x0E;
  0x10 at 17/18/19/1B/1E/24/25/26/28/2B (barbarian 0x17 = 16);
  0x20 at 1F/20/2A; 0x80 at 21/22 (boss-tier, 129 hits).
  Related: $B560+Y (D1) is subtracted from player HP $65 on contact
  (b7_LE188); $B400+Y (bank0 +0x3400, D5 region) is a per-kind
  defense/threshold in hit resolution (b7_LDE9E) alongside $8A.
  Pack shape: ngstats.js hp[48] + overlay patch, same as damage;
  ngeditor.js edits both tables (hp input hidden for kinds 48-49).

### D3. Room pointer tables: bank2, 0x200 stride per room

- Room 0 table at +0x0000 (80 ptrs LE, 0x8DD4 0x8DE1 0x8DEE ... climbing to
  0x927F); room 1 table at +0x0200 (0x97FA 0x97FE 0x9802 ... 0x99C5).
- Same table shape, different pool base: per-room record pools.
- Second pair: +0x0400 / +0x0500 blocks mirror the same way (counts match
  room pair: 2330/4560/1100/1976/3566/1746 ...). Likely headers or
  spawn-list heads for the same two rooms.
- Singletons +0x0600-0x06DF, +0x0700/0760/07C0/0820/0880 (2 hits each),
  +0x08E0-0x090E, +0x0B52-0x0BC7 (45+60 cells, 18k+63k hits): area
  headers / checkpoint / exit data. 0x0B8C-0x0BC7 is the hottest data
  region in bank2 (63k).
- Pack shape: ngrooms.js room = {tableBase, poolBase, nPtr, records}.
  Table bounds + pool span are exact; record layout is D4.

### D4. Room record samples (format OPEN, type-tagged)

- Room0 pool 0x0DD4: 04 c2 f8 e8 c0 00 e8 ca f8 f8 c8 00 f8 |
  04 c2 f8 e8 c0 00 e8 ce f8 f8 cc 00 f8 | 05 c2 f9 e8 c4 01 e8 ...
  First bytes 04/04/05/02... look like record-type tags, ~13B stride
  with per-record variant bytes at fixed positions.
- Room1 pool 0x17FA: 02 02 03 03 02 02 ... tiny values, 00 separators
  every ~12B. Different record mix (intro gauntlet vs room-0 field).
- Next: correlate record bytes with observed spawn scrolls (boxer 04xx,
  bird zones, barbarian 8880) to split fields (x/y/kind/params).

### D5. Bank0 poll cluster +0x3300-0x3420 (actor/area scan, per-frame)

- 0x3305-0x3307: 7608 hits. 0x3315-0x331D (9 cells): 7880 hits.
  0x3300-0x3302: 3471. Over 12000 walls: read ~2 of 3 frames.
- Values at 0x3300: 0a 0a 14 0a 0a 10 10 0a 14 14 ... (nibbles 0a/0c/14/16).
- Scattered singletons 0x3340-0x341D + 0x3400-0x341D cluster (245/68/192/114).
- Best model: per-slot or per-kind scan stride (compare BM slot fan).
  OPEN: map slot index -> cell via PC-logged census.

### D6. Bank1 regions

- +0x0000-0x0053 (84 cells, 15180 hits): hottest per-frame table.
- +0x00A8-0x011B (116 cells, 6808), +0x0134-0x015F (44, 1388).
- +0x2000-0x20C7 (200 cells, 6072), +0x3000-0x3031 (50, 3036),
  +0x340A-0x347D (116, 282). Small runs +0x0080-0x00A3, +0x0120-0x016B.
- OPEN: function split (base table vs area blocks).

### D7. Bank0 head tables (OPEN)

- +0x0000-0x0191: 402 contiguous cells, 4392 hits. +0x2430-0x2493:
  100 cells, 3108 hits. Sparse singles +0x2C30-0x3200 (one hit each,
  area-entry reads), +0x3000-0x310B twin 12B blocks, +0x3FE0.

### D8. Bank7 dispatch core (code-adjacent hot reads)

- CPU 0xE66F-0xE676 (off 0x266F+): 22k-58k hits/cell. Bytes: a0 00 b1 13
  85 82 c8 b1 13 85 83 c8 84 81 60 ... = (zp),Y pointer chase + bit
  table 01 02 04 08 10 20 40 80. Per-frame actor scan core (E251/E243
  neighborhood). Not editor data, but the consumer of D1-D6.
- 0x2782 (35062), 0x27D4 (26809), 0x2122/0x2129 (16k/14k): same family.

### D9. Mapper timeline (118020 completions, 12k walls)

- Per-frame PRG dance 3/4/5/6 (transient per-frame mappings FA13/D8E8/etc).
- CHR: 0 boot -> 16 title -> 27 game. CHR2 flickers 1<->16 every wall
  from wall 654 (two writers per frame: NMI vs main path, OPEN).
- Pack shape: ngchr.js needs CHR bank roles per area + flicker owner.
  PC-logged MMC census is the next step (one extra column).

### D10. SRAM: near-unused in ROM; pack save = BM-current exact-state SRAM

- Only CPU 0x7FD6-0x7FFF touched (36 cells, 1-14 hits each over 12k).
- No file-select/battery system in the ROM: game-over reloads lives02 + Start-gate.
- Save slots = BM-current exact-state system, NOT replay-anchored shell slots: in-engine SRAM (E1-style 8x freeze blobs, SAVE_MAGIC/VERSION, ram/vram/pal/oam/wram8K/apu_ring, sticky across boot, thaw gated on wait-loop) + shell IDB persistence (entrance keys) + optional battery WRAM export (Mesen .sav compatible). BM moved past replay-only to real SRAM + true snapshot; NG follows that path. Confirmed easy (mechanism already proven in BM).

## 3. Pack module plan (frontend patterns to follow)

- ngstats.js: damage table DONE (D1); hp flags OPEN (D2).
- ngrooms.js: room table bounds DONE (D3); record decode OPEN (D4).
- ngchr.js: bank roles per area OPEN (D9); CHR is plain 2bpp.
- ngsongs.js: song table + stage map OPEN, no census yet.
- Cutscene scripts: NO BM/FQ/JTS precedent; novel; lowest priority.
- Generic layers reuse untouched: builder, overlay, ips, store.

## 4. Open questions in order

1. D2 semantics: kill-count per kind (engine A-B, not tapes).
2. D4 record fields: spawn-scroll correlation + one PC-logged run.
3. D9 flicker owner: PC column on MMC census.
4. Song table: 00F6 census per stage + static pointer pass.
5. Stage-2+ tables: needs lives01+ room-1 exit in the ENGINE.
6. D5/D6/D7 split: PC-logged census, one run.

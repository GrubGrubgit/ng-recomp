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
- Second pair CLOSED 2026-12-03 (PC-logged census): +0x0400/+0x0500 are
  kind-indexed SPRITE-frame pointer tables (2 bytes each). Consumers:
  NMI setup b7_LF0B7 (Y=(zp$83)<<1, -> zp$30-$33) and main-thread
  b7_LDC8A (Y=(slot $04CD)<<1, same zp). +0400/+0500 (n=2202) + sub
  entries +0404/+0504 (n=216), +0406/+0506 (n=201) map to sprite data
  blocks at +0x0B38 (n=2200), +0x0B52 (n=216), +0x0B62 (n=201): table
  entry k -> data block k. First byte read by LF0B7@f0e8 (count),
  following bytes cycle b7_LF786/F7A7/F7D3 (3-byte groups, OAM build).
  +045C-045F/+055C-055F (n=941/932, LDC8A) = later entries same table.
- Singletons +0x0600-0x06DF, +0x0700/0760/07C0/0820/0880 (2 hits each),
  +0x08E0-0x090E, +0x0B52-0x0BC7 (45+60 cells, 18k+63k hits): area
  headers / checkpoint / exit data. 0x0B8C-0x0BC7 is the hottest data
  region in bank2 (63k).
- Pack shape: ngrooms.js room = {tableBase, poolBase, nPtr, records}.
  Table bounds + pool span are exact; record layout is D4.

### D4. Room/area/spawn records (skeleton CLOSED 2026-12-03, two field details OPEN)

- F10F OAM walker: per slot X, cur $17/$18 = $8200 + ($438+X)*2
  (room1 table addr; room0 table read at same index). Verified live:
  $438=05 -> $30/$31=8E0C (t0[05]), $32/$33=980F (t1[05]),
  cur=820A; $438=06 -> 8E1C/9819 cur=820C; $438=07 ->
  8E2C/9823 cur=820E. $438+X is the shared room-table index;
  end-of-frame cur/p0/p1 show the last-processed slot, which is why
  cur toggles 820A/820C/820E while kinds persist. Entry words via
  F12E/F133 -> $30/$31 and F145/F14A -> $32/$33; $0440+X splits to
  $34 (bits E0) / $35 (bits 03) - observed $440=40 -> $34=40,$35=00.
  F77C/F786/F7A7/F7D3 then build OAM at $0201/$0202 from [$32+Y]
  XOR $34. Room tables: 256-ptr capacity (0x200 stride), 0xFFFF
  terminated; stage 1-1 uses entries 0..79 (t0[79]=927F, t1[79]=99C5
  as previously noted). Reads are once-ish per index per pass
  (n=645 max), not per-frame.
- Room0 pool record format CLOSED: 1-byte tag N + N*3 bytes
  (N=1..7 -> len 4,7,10,13,16,19,22). Pointer differences prove it:
  t0[11] len4 tag01, t0[03] len7 tag02, t0[21] len10 tag03, t0[00]
  len13 tag04, t0[02] len16 tag05, t0[07] len19 tag06, t0[15]
  len22 tag07. Example t0[00] at 0DD4: 04 [c2 f8 e8][c0 00 e8]
  [ca f8 f8][c8 00 f8]. Room1 pool at 0x17FA is NOT the same
  encoding (tiny 00/01/02/03 values) - tile/collision side data,
  not spawn records; spawn pools are the $98/$9A pair below.
- Area tables (bank2 +0x0600 via LE625/LE254) CLOSED format:
  sequence of (delay, table-index) pairs terminated by 00 00.
  Example area entry 0x8970 (bank2+0x0970): (0E 05)(0E 06)(0E 05)
  (0E 07) 00 00. LE254 loads pair -> $420+X=delay, $438+X=index,
  $430+X=02. Live: $438 05->06->05->07 with $420 counting
  0D..00 then reloading 0E - matches the four pairs. $13/$14 =
  area-entry ptr (observed 8970) from the +0x0600 pointer table.
- Generic spawner LE595/LE5B3/LE5E2 (stage 1-1 kinds ONLY here):
  $96 pool = scroll thresholds (bank2 +0x0700 table -> e.g. 0x9D7A:
  02 04 06 13 17 19 20 21 25 2F 36 44 ...), $98 pool = positions
  (bank2 +0x0820 table -> e.g. 0x9D95: DF DF DF DF D1 DF CF 6F
  6F DF 9F ...), $9A pool = kinds (bank2 +0x0880 table -> e.g.
  0x9DB0: 03 03 03 03 09 04 09 03 03 04 00 03 09 ... matching the
  observed intro spawn order 03,03,03,09,04...). LE595 scans Y
  from $B5 to $B4 (here $B4=1B=27) comparing [$96+Y] vs $00; on
  match calls LE5B3 with Y as pool index ($01=Y). LE5E2 writes
  slot: $460+X = pos transform of [$98+Y], $480+X = [$98+Y] & F0
  (observed D0), $400+X = [$9A+Y] (kind), $4B0+X = Y. Live slot
  proof at first spawn (f=3282 slot7): kind=03, $438=05, $440=40,
  $460=EF, $480=D0, $490=00 (1-hit). The 17 fixed-kind writers
  (CAA5..D55E: kinds 11-16,1A-1C,1F,23,26-27,29,2B,2A) never emit
  03/09/04/13 - those come only from this pool path.
- CLOSED 2026-12-03 via LE5B3-entry spawn ring: every event satisfies spawn-cursor == thr == pool96[Y], pos == pool98[Y], kind == pool9A[Y]. First events: Y=0 thr=02 pos=DF kind=03; Y=1 thr=04 pos=DF kind=03; Y=2 thr=06 pos=DF kind=03; Y=4 thr=23 pos=D1 kind=09. Cursor walks the threshold pool as scroll advances. Pitfall: end-of-frame zp 00/01 are F10F temps, not spawn values; per-spawn capture inside LE5B3 was required. Spawn Y is independent of area/OAM index 438. D4 field split DONE: table idx [438] to pool ptrs [30-33] to OAM; area delay/index pairs to 420/438; spawn thr/pos/kind triples at pools 96/98/9A to slots.

### D5. Bank0 poll cluster +0x3300-0x3420 (actor/area scan, per-frame)

- 0x3305-0x3307: 7608 hits. 0x3315-0x331D (9 cells): 7880 hits.
  0x3300-0x3302: 3471. Over 12000 walls: read ~2 of 3 frames.
- Values at 0x3300: 0a 0a 14 0a 0a 10 10 0a 14 14 ... (nibbles 0a/0c/14/16).
- Scattered singletons 0x3340-0x341D + 0x3400-0x341D cluster (245/68/192/114).
- CLOSED consumers 2026-12-03: polled by b7_LE07B@e07e (cells
  +3305/+3315-3318, n=856/383/380/150/149) and b7_LE15A@e15a
  (+3306-3307/+3319-331D, n=432/315/242/62/37). Two sites = actor
  scan + area scan. Bank0 +0x3400 region (0xB400) is read BOTH as
  per-kind defense (LDE9E, Y=kind, SBC chain with $8A) and as 2-byte
  pointers by b7_LF0F3 (Y=A<<1 -> zp $2B/$2C); small table, dual use.

- Pack (wired 2026-12-03): ngstats.js defense[48] (bank0+0x3400, kinds 00-47) + verify-ngstats (14+8 checks ALL-GREEN, base==redux) + ngeditor.js defense column (undo/redo/save-as-pack). LF0F3 2-byte pointer view ($B400+Y -> $2B/$2C runtime actor structs) is NOT editor data.

### D6. Bank1 regions (consumers MAPPED 2026-12-03)

- +0x0000-0x0053: walked by b7_entry_F568 (4-PC unrolled dword reads
  f580/f586/f58c/f592; n=289 head, tailing off = length-prefixed
  walk). Same walker covers +0x0020/+0x0030s/+0x00B8-0x00E0 (n=67..24).
- +0x2000-0x20C7 + +0x3000-0x3031 + +0x340A-0x347D: b7_LF53E
  (f542/f566/f55e; n=89..26). Base table vs area blocks = F568 vs
  LF53E split. Bank5 mirrors the pattern: 3-byte-group consumer
  rotation entry_8025/L805D/L8067 over +0B97-0BB8/+1090-10AC (n=295/
  181), hot loop cells +03E2/+03E3 (n=1924/2836, L802A/L8067).

- Pack decision (2026-12-03): code-owned walker tables, NO pack module. Length-prefixed walks (F568 head/tail) + area blocks (LF53E) + bank5 3-byte rotation (entry_8025/L805D/L8067, hot cells +03E2/+03E3) are dispatch code-adjacent data with no editor surface; consumers mapped, nothing to wire.

### D7. Bank0 head tables (OPEN)

- +0x0000-0x0191: 402 contiguous cells, 4392 hits. +0x2430-0x2493:
  100 cells, 3108 hits, consumer b7_LF603@f618/f620 (n=44/24/22).
  Sparse singles +0x2C30-0x3200 (one hit each,
  area-entry reads), +0x3000-0x310B twin 12B blocks, +0x3FE0.
  Bank2 area headers: +0x0600/+0x08E0 (b7_LE625, n=1069) with
  followers b7_LF62D (n=181-223), +0x0634-0x06BD/+0x0AE5 (b7_LE254),
  +0x06CE/+0x0B10 (b7_LD9EB/LDA0B), +0x1B48 (b7_D8D5, n=1648),
  +0x1D7A+ sweep (b7_LE595, n=750, 27+ cells). LE625 = area setup.
  Method: runtime.h RD() census (bankhist[8][16K] + first-PC,
  exec-bank-tracked; MMC commit ring 4096 with PC), wasm K=4500 skip
  run; scripts tools/ng-census{,2,3}.mjs (scratch/census_patch.py).

- Pack (2026-12-03): area ptr table +0x0600 + (delay,tableIdx) entries (00 00-term) WIRED in ngrooms.js (areaPtrTable/parseAreaEntry + verify-ngrooms 48 checks). Follower field decode (LE254 delays/index load, LE625 area setup, LD9EB/LDA0B, D8D5 n=1648, LE595 sweep) OPEN - needs area-entry semantics per follower; no editor surface until then.

### D8. Bank7 dispatch core (code-adjacent hot reads)

- CPU 0xE66F-0xE676 (off 0x266F+): 22k-58k hits/cell. Bytes: a0 00 b1 13
  85 82 c8 b1 13 85 83 c8 84 81 60 ... = (zp),Y pointer chase + bit
  table 01 02 04 08 10 20 40 80. Per-frame actor scan core (E251/E243
  neighborhood). Not editor data, but the consumer of D1-D6.
- 0x2782 (35062), 0x27D4 (26809), 0x2122/0x2129 (16k/14k): same family.

### D9. Mapper timeline (118020 completions, 12k walls) + CHR owner CLOSED 2026-12-03

- Per-frame PRG dance 3/4/5/6 (transient per-frame mappings FA13/D8E8/etc).
- CHR: 0 boot -> 16 title -> 27 game (area-dependent banks).
- CHR1 (2nd 4KB bank) dual writers CLOSED via mmc_log PC column
  (2 chr1 commits/frame from f~847, traps=0): F5BE in b7_LF5A7 =
  MAIN-thread sprite0-split path (caller LF5A2 spins BIT $2002 bit6,
  then LF5A7 issues WR $DFFF commit + 4x WR $BFFF), and F9BF in
  b7_LF98B = NMI vblank path (callers F91A OAM-DMA prologue WR $2003/
  $4014, and LF97B PPU $2006 setup; LF98B issues WR $DFFF commit then
  WR $2001/$2000). Same two sites commit chr0 ($BFFF) and the 6x/frame
  PRG reg3 dance. Scan evidence (ppu_ev kind 3/4): commits land at
  vblank scans (NMI) and mid-frame split scans (main).
- Values are area-dependent and identical from both writers per
  window (ppu_ev): title chr0/chr1=0/16; f=605 window 27/17;
  stage 1-1 gameplay chr1 stable 16 (K=3350, only 3 chr transitions
  in ring, all =16). No per-wall value alternation in this window:
  the old "1<->16 every wall" trace was the dual-writer cadence
  itself (each wall sees main-split + NMI commits), which is BY
  DESIGN for the status-bar split, not a bug. Stage-animated banks
  (water etc.) may still alternate values - verify on longer runs.
- Instrumentation bug noted: mmc_log val field always logs 0
  (mmc_shift cleared before the log write in runtime.h WR); use
  ppu_ev kind 3/4 for values, mmc_log for PC/owner only.
- Pack shape: ngchr.js needs CHR bank roles per area + the two commit
  sites (LF5A7 split vs LF98B vblank).

### D10. SRAM: near-unused in ROM; pack save = BM-current exact-state SRAM

- Only CPU 0x7FD6-0x7FFF touched (36 cells, 1-14 hits each over 12k).
- No file-select/battery system in the ROM: game-over reloads lives02 + Start-gate.
- Save slots = BM-current exact-state system, NOT replay-anchored shell slots: in-engine SRAM (E1-style 8x freeze blobs, SAVE_MAGIC/VERSION, ram/vram/pal/oam/wram8K/apu_ring, sticky across boot, thaw gated on wait-loop) + shell IDB persistence (entrance keys) + optional battery WRAM export (Mesen .sav compatible). BM moved past replay-only to real SRAM + true snapshot; NG follows that path. Confirmed easy (mechanism already proven in BM).

## 3. Pack module plan (frontend patterns to follow)

- ngstats.js: damage table DONE (D1); hp flags OPEN (D2).
- ngrooms.js: room table bounds DONE (D3); record decode OPEN (D4).
- ngchr.js: bank roles per area OPEN (D9); CHR is plain 2bpp.
- ngsongs.js: song table CLOSED (32 entries bank3+0x077D, index (Y-1)*2
  via b3_L8243; song2=$882B = stage 1-1, live-verified by 8251/8256 installs
  walls 301+306; $8F73 shared by songs 8,9,10,13,31) + pulse table
  (bank2+0x0600, 109 entries $88xx-$93xx, FFFF-term; [13]=$8933 stage lead)
  + tri table (bank3+0x05B1, 23 entries $85xx; [0]=$85DF descending runs,
  [4]=$8637, [6]=$8663; data +0x05DF ff00-term at +0x05FD) +
  verify-ngsongs.mjs 40/40 ALL-GREEN (both ROMs). Driver: $F0 header ptr,
  $F2 voice idx, $F6/$F7=header[2,3] track ptr (b3_L8071), voice slots RAM
  $0627+X (X=$F4<<4, b3_L8266), per-voice $F0+=$10 (b3_L809C). Voice headers
  16B: [0,1] pulse ptr, [7,8] second ptr (stage-1: v0-2 $8845/$854D, v3
  $8845/$8004-unresolved, v4-5 $8843/$8663 + $8843/$8637). Stage map
  (area->song byte) + title-song header OPEN (title: no ROM $F0 install in
  400 walls; jukebox via $0600+X is the clean closer; stages 2+ need the
  room-1 exit).
- Cutscene scripts: NO BM/FQ/JTS precedent; novel; lowest priority.
- Generic layers reuse untouched: builder, overlay, ips, store.

## 4. Open questions in order

1. D2 semantics: kill-count per kind (engine A-B, not tapes).
2. D4 record fields: spawn-scroll correlation + one PC-logged run.
3. D9 flicker owner: PC column on MMC census.
4. Song table: CLOSED (bank3+0x077D x32, static pointer pass + live $F0-install proof song2=$882B). Stage map: needs area->song byte (area setup) + stages 2+ (room-1 exit).
5. Stage-2+ tables: needs lives01+ room-1 exit in the ENGINE.
6. D5/D6/D7 split: CLOSED 2026-12-03 (D5 defense wired to ngstats+editor; D6 code-owned, no module; D7 area ptr+entries wired, follower fields open).

### D7. Bank0 head tables + bank2 follower timelines (CLOSED 2026-12-04)

- Table: bank2 +0x0600 id-to-ptr, ids 0x00..0x6C (0x6D+ is FFFF end). Entries are (delay,tableIdx) pairs, suffix-chained, each ending at its first zero-delay pair (loop restart). Area driver LE625 tick (area 80, cursor 81, countdown 82, tableIdx 83, active 84.3; LF62D area switch) ENDs on delay 00 (LE64F) and RESTARTs on delay bit7 (LE660, e.g. id 0 FF markers). Follower slots (LE254 load on 428 change into 420/438/430; DFE9 tick) RESTART on any delay 00 pair and treat FF as long delay. Channel C (C2..C5, LD9EB tick, 4 slots under C0 mask) shares the discipline.
- tableIdx consumers: B300 hitbox widths (LDE7B/LDECF/LE07B/LE144), sprite select (F10F), score sentinel 44 (DD6C; id 3C runs 01,44), branch sentinels 4C/4D (CDFE via linked slot 4A0; ids 3E/40 run 30,4C + 60,4D). Single-pair 00,XX programs (42/43/44) are steady states. LF603/F5EA bulk copy is nametable column-window streaming (src 40 step 6, dest 5D step 0C to C0), not actor data.
- Pack: ngrooms.js followerEntry + serializeFollowerTimeline + sentinels (7816730); verify-ngrooms-d7.mjs 30/30 ALL-GREEN both ROMs (109 ids loop, goldens 00/11/1A/3E/40/44/6A, sentinels, FF markers, redux equality, roundtrips). Editor surface for timelines still open (optional).

### D8. Sound-gate stack-unwind fix + $4016 open-bus (2026-12-04, SHIPPED bd9df81)
- $4016/$4017 open bus: RD now ORs 0x40 into every return (Mesen-verified $20=0x40 pad0 / 0x41 RIGHT). Heals boot ($20/$301/$306/$347 match). tools/lift/runtime.h canonical (bd9df81).
- 84D7 unwind: sound gate L82CD JSR entry_837A dispatches via JMP (F6) to handler 84D7 (song byte FF), which does PLA/PLA/RTS to exit the note loop at its OUTER caller. The lift C++-returned into the gate and spuriously voiced slots ($607=02 stuck). Fix in tools/lift/lift.py: the win_L837A JSR site emits an S-mismatch early-return (unwind propagation); all other JSR sites unchanged (a global check breaks clang TCO and overflows the wasm stack in ng-skip). Sole unwinding handler of the 837A vector (all others audited balanced). Tap transition converges to sample floor by nmi304 (was 91-byte permanent fork); zero NMI-S-RESTORE over 9050 NMIs (pre-fix: 117); 4-wall triples vs playing-Mesen reference all exact (3100:[2,130,0] 5000:[1,149,0] 7000:[0,145,2] 8999:[0,113,4]). Pre/post ablation: only voice/slot bytes differ.

### D9. DMC-fetch vs $4016 poll model (2026-12-06, TEMP model labeled, principled fix open)
- Mechanism (proven by 20/20 probe heals + F9CC debounce disasm): the NG input poll (bank7 E824, 16 reads over 2 polls + CMP agree-take/revert-to-$2A) is corrupted when a DMC sample fetch hijacks a $4016 read (one extra controller shift, Mesen-observed: fetch every 432c at rate 54, polls 24c/read). Native lift models this in tools/lift/runtime.h dmc_service(): a free-running bit-clock (period table = Mesen NTSC table, first-due off-grid via needInit parity) sets dmc_pend_cyc; service fires (halt + extra pad shift) iff exact rule (rc-pend)==5 at a $4016/$4017 read, gated to poll1 (e824_cnt<=8) plus named NMI exceptions.
- Game debounce (disassembled, bank7 F9CC region): poll1->$21, poll2->CMP $21->agree-take ($28=new, $29=0) else revert ($28=old $2A, game continues on stale). $21 is bit-reversed assembly (latch byte = reverse($21)). $29 = pressed edges, $2A = last accepted. ONLY one $4016 read site (bank7 E824); strobes only E81B/E81F. F9CC runs in the NMI handler only.
- TEMP (labeled, NOT shippable): 20 site probes (cycles +/-1-2 at specific (NMI,e824_cnt) to move margin mg onto/off 5), constant dmc_phase_off=-3, wait-until-due (no early FFFF completion), poll1-only gate + exceptions (517/700/709/970/1077/29481), 4 stale-poll2 emulations (19868:dmg latch 0x10; 21066:pac 0x80; 21526:pac 0x81; 21977:pac 0x62 - Mesen poll2 reverts with no reproducible timing cause; native latches prev byte at 2nd strobe so it reverts identically). Plus 8 tape quirks (oracle rows differ from movie rows by one button/frame): warp-any [1755]=B0 [2853]=81 [21064]=80 single-byte; warp-dmg [19183]=C0; warp-pac [21066]=81 [21526]=F0 [21635]=80 [21977]=C1. Recipes in verifytas/warp-patches.txt. Text-phase oscillation (K3459/K18584/K18789, ZP 03-09/13-16 + RAM 700-74F, 62<->0, reconverging, gameplay-unaffecting) is MASKED in scoring, never probed. $6B puzzle CLOSED (SBC #$02 immediate).
- Result: any% 39085f + dmg 39438f + pac 40681f ALL zero masked divergence vs Mesen oracle, traps=0, diagnostics stripped (runtime.h zero fprintf).
- Principled fix (OPEN): probes compensate ~1-2c state-dependent DMC-phase wander (G0/G1 experiments 2026-12-06: removing probes forks K518; flipping halt parity moves first fork 518->488, so no global constant works). Needs: port Mesen CPU.cpp ProcessPendingDma exact halt/getCycle + per-cycle servicing in the lift (service every 1c step, today only RD/WR/nmi_poll checkpoints) + cycle-charge micro-audit (NMI entry->poll1 +9c vs Mesen systematic, main-gap -12c cancels; 0.2c/NMI wander source unidentified). Until then the TEMP model stands, fully labeled, and must NOT ship as the fix.
- P3 PHASECAL (2026-12-06, verified 3/3 full-green, ported to tools/lift/runtime.h): Mesen source confirms the mechanism (CPU.cpp ProcessPendingDma at every MemoryRead incl. opcode fetches; MemoryManager::Read ignores op-type so the hijack dummy DOES clock 016 once; skipDummyReads exempts only alignment dummies; fetch completes on even _cycleCount after halt+dummy; MemoryWrite never processes DMA). Therefore a Mesen skip happens iff the FIRST read after a due is a 016 read; our margin==5 with phase -3 is rc-grid==2, i.e. the first-read window - the tuned model was already mechanism-faithful, probes only correct +/-2c cycles-wander. Falsifications: P1 unconditional-hijack forks any2500 at K177 (our pend stale 3c: Mesen served at an unmodeled opcode fetch); P1b (G0 + complete-only-at-RD) == G0 K518, so WR-completion is neutral. P3 converts the 20 global cycles-shifts into DMC-phase-local dmc_pend_cyc counter-shifts (same skip decisions, zero downstream timing disturbance, auto-wipe at next grid rephase): any% 39100 (K3459 text), dmg 39460 (K18584+K2000), pac 40700 (K18789), all masked 0, traps 0 - battery-identical to tuned. Markers relabeled TEMP->PHASECAL (phase-calibration table, tape-specific). Remaining principled work: root-cause the cycles wander itself (NMI +9c / main -12c systematics, 0.2c/NMI random walk) so the table shrinks; per-cycle servicing still open.

### D10. Boot/title palette tables (bank 0, decoded 2026-12-09)

- Bank0 file 0x3000: 12 rows x 12B (bg pool); file 0x3100: 5 rows x 12B
  (sp pool). FF-delimited blocks (144B = 12x12, 60B = 5x12); every byte
  <0x40 on stock ROM (verified programmatically).
- Row format: 4 triples = subpalette colors 1-3; the driver inserts $0F
  at subpalette index 0 when expanding to 16B in a RAM buffer, then
  uploads 32B to PPU $3F00 (a `20 00 3f` len/lo/hi upload command was
  seen staged in RAM $3A0 during the title fade).
- PROVEN live (wasm PPU dumps at title): bg row0 =
  25300f001032172636151030, sp row0 = 0722351626300f37170f2636
  (exact 12B in-ROM match after stripping driver-filled index 0).
  Title fade runs ~f680-1000 (fade-out to black at f900, then
  subpalette-by-subpalette fade-in; fade state in RAM 0x0F counter,
  0x2E countdown, 0xBF brightness, buffers $3A0+).
- Gameplay palettes do NOT match any of these 17 rows (31 distinct live
  states over ng_play1 K=12000, incl. palette animation): they come
  from per-area streams elsewhere (OPEN). Other rows = other
  non-gameplay screens (intro/ending/game-over family), triggers OPEN.
- Related mechanisms (same upload family, not palette tables): bank6
  $8061 indexed 8B-record uploader (stream byte -> 8B record at
  ($02)-base, mid-record PPU-hi bump via $81B5; ($00) stream +
  ($02) table calling convention, bases staged via RAM); bank4/6 PPU
  command streams (e.g. `20 00 20 ...` nametable runs; JTS-style
  inline addr/len/data). JTS bank-1 file 0x3321 is NOT a palette
  table (5-byte sprite-placement records read by bank6 LB2DB loop) -
  do NOT build a JTS title-palette tab on it.
- Pack shape: ngpal.js (parse/serialize/<0x40 rule) + ngeditor "pal"
  tab, bank-0 in-place patches, editorVersion nge4. The 9B block
  @0x3200 is not part of this table (shape unknown, not edited).

# NG pilot lift -- handoff (2026-11-30)

Static recomp of NG (USA) + Redux v1.0: banks 3+4+5+6+7 -> C (tools/lift/mkpilot.sh), boot + Start-tape parity vs ngtrace. Banks 0-2 are data (0.0% code, never mapped in boot/start tapes). Redux is a 4-byte tune (b0 B56B bird dmg 3->1; b7 E1A3 knockback 1->0; b7 EEF5 drift 00.80->01.80; b7 E3D8 wrap-back LDX 10->12); single lift + 4 tweak flags (flags TBD); Redux ROM is A/B ground truth only.

## Sources

- Disasm: ../ng-disasm (ROM-PARITY-OK both variants, 9/9 banks + full ROM). Tentries + info/ committed.
- Lift: tools/lift/{lift.py,gen_bank.py,gen_addr.py,runtime.h,mkpilot.sh,vec-base.txt}. Engine: tools/engine/{engine_main.c,parity_check.py}. RE: tools/re/census.py. Tapes: tapes/{ng_boot,ng_start}.tape.
- Build: cd tools/lift && sh mkpilot.sh -> build/eng/eng_run (git-ignored). addrmap 769 addrs / 769 prov, 0 diagnostics, combined ~880KB.

## Runtime model (runtime.h)

- PPU/NMI: $2002 pure read (no clear-on-read, no prevent_vbl suppression); NMI fires on vblank entry iff reg2000&0x80; DMA +512 to match tracer; wall wraps at scan 260 (= floor(cycles/CYCLES_PER_FRAME)); engine wall W <-> tracer frame W+1.
- JSR push-2/call/S+=2; JMP tailcall; RTS bare return; RTI S+=3+return; PLA/PLP/PHA/PHP exact.
- win_ dispatch: always (any JSR/JMP to a window addr dispatches on live swbank; prescan fix allows win on both jsr+jmp; #ifndef guards for combined-TU dup defs).
- Consuming-trampoline tailcalls (4,0x8312),(5,0x80A8),(6,0x818E): push+call+return, no S+=2 (callee eats return via PLA/PLA as data ptr + JMP-ind; chain final RTS pops caller caller, balanced upstream). Indexed-indirect ($80,X) + KILGAP $27 + DOP2 2-byte NOP fused.
- NMI-S-DRIFT check with wall# on stderr (net S change across nmi_fire_now).

## Entry points / VEC / ADDRMAP

- Engine reset b7_entry_FFDA, NMI b7_entry_F91A (fixed vectors NMI F91A RESET FFDA IRQ FA1F, both variants).
- Tentries (ng-disasm/tentries/): prg3 80F4 8137 8161 8217 822B 82B9 837A 8000 83CB 83E6 84C3 84D7; prg5 8000 800F 8025 80BE 8126 8139 8176 8193 81D4 81FD 8210 8396 83A3 83B4 BFB3 8003 8006; prg6 8006 805C 807F 812A 8157 8166 8171 81A4 8222 82BE BFB3 8000; prg7 F91A FFDA. Same set committed for Redux (tentries-ng-redux/, addresses identical, data-only diff).
- VEC (tools/lift/vec-base.txt): 000E 5:8003 8006; 000E 6:8000; 00F6 3:83CB 83E6 84C3 84D7; 00F9 3:8000; 0017 7:FFDA; 0000 7:FFDA.

## Parity evidence

- Boot (tapes/ng_boot.tape, one line 0 0): engine 65 NMIs / wall 67, traps=0. vs tracer 70f: OFFSET +1 vram_bad=0, RAM max 27 at fr 2 (stack-page sample phase + $000E scratch + counters).
- Start (tapes/ng_start.tape: 0 0 / 200 8 = Start from wall 200): engine 1507 NMIs / wall 1514, traps=0. vs tracer 1520f: VRAM 0 diffs all 1500 matched walls at +1. RAM ~110-200 diffs = stack page in flight (engine samples at frame-wrap/mid-frame depth, tracer at frame end/parked) + zp transients + $0600s (see sound note).
- Redux A/B: engine on Redux ROM 65 NMIs vs tracer 70f: OFFSET +1 vram_bad=0, RAM max 27 (same shape as base boot). Single lift covers both variants.

## S-drift findings (2026-11-30, resolved as benign)

- NMI-S-DRIFT, wall-tagged: w=202 F7->07, w=206 07->17 (park b4_L823B); w=903 17->27 (park L823B); w=1437 27->29, w=1458 29->2B (park b4_L8255). Full chain F7->2B over 1500 walls; traps=0, VRAM=0 throughout.
 - UNWIND:log attribution (debug build build/uw, gen_bank UNWIND:log): systematic +2/call at win_L837A / win_L82B9 (bank3 targets via b3_L82CD / b3_L8062) + +16/call at win_L8000 (via b7_LF9E0) and win_L823B (via b4_L80EC).
 - Mechanism (proven, both sides): the $00F6 sound/slot fan (b3 @82D6 JSR 837A -> JMP ($00F6) -> {83CB,83E6,8448,8471,84C3,84D7,84F2,8500,8535,...}) is a one-level-unwind dispatch idiom. Targets end PLA/PLA...+RTS that discard the JSR return and land back at 82D9 (caller continuation). Verified straight-line at 84D7-84F1: LDA#7F/AND $0606/STA $0606/LDX $F3/../STA $4000,X/PLA/PLA/RTS. Tracer ty4 RTS-mismatch edges confirm HW unwinds at the same sites (84F2->8071 x2, vec-8388 dispatches to 84D7 x2, hundreds of ->82D9 landings). Lift models every op 1:1, so per-event S effects are exact.
 - Absolute S is NOT comparable across sides: engine snaps at frame-wrap (mid-frame/handler depth) vs tracer at frame end (parked). Tracer frame-end S flat F2-F7; engine parked-S ramps with legitimate game stack restructuring at transitions. No fix needed for parity.

## Sound/slot scheduling note ($0600s, $00F6, $031D)

- Engine holds $0606/$031D/$00F6/$00F7 at 00 while tracer advances them (31D 00->01 at wall 349; 606 05/0A at 519/524 then 02/F6=80 at 539, F4 at 864+, D3 at 1249+; tracer F6/F7 vary per slot phase). Engine rejoins the same trajectory ~900 walls later (606 05/0A/02/04 + F6 80 at walls 1419-1459 = tracer 519-559; 31D 00->01 at 1249 = tracer 349).
 - Render/logic unaffected (VRAM 0 all walls): this fan writes APU $4000+X + $0600 scratch + slot state, none of it snapshotted or rendering-relevant. Verdict: sound/slot-subsystem scheduling divergence (cycle-phase in $00F6 vec reads / $031D-gated path at b4_L825A / $0606 RMW latch at 84D7 which self-zeros once 0). No action for parity; future APU verification needs cycle-exactness or APU-state compare.

## Pending

- Tweak flags: 4 patch points (b0 $B56B; b7 $E1A3, $EEF5, $E3D8) as menu/compile flags. Lift marks sites; Redux ROM stays A/B ground truth.
- Banks 0-2: 0.0% code, never mapped in boot/start tapes. Mine on first touch (trap-driven: tentries + ROM-PARITY-OK + relift + win/vec auto).
- Longer/more-button tapes past title into gameplay; trap-driven iteration.
- UNWIND:log available via gen_bank UNWIND:log (debug builds only; production eng_run is log-free).


## Tweak flags DONE (2026-11-30)

- 4 Redux points as runtime globals + CLI flags. tw_bird (prg0 $B56B data byte)
  is patched into the loaded ROM image; tw_knock/tw_drift/tw_wrap replace the
  lifted bank7 immediates at E1A2/EEF4/E3D7 via lift.py TWEAK_IMM (base values
  0x01/0x00/0x10 asserted at lift time, so disasm drift fails fast).
- tweaks_from_rom() (runtime.h) adopts the loaded ROM's 4 bytes, so one lift
  runs both ROMs with zero flags. engine_main: --redux / --base presets,
  --bird=N --knock=N --drift=N --wrap=N (strtoul base-0, decimal or 0x hex),
  unknown flag exits 2, active values printed as `tweaks bird=.. knock=.. ...`.
- Proven: auto-detect exact on both ROMs; cross flags exact; mixed
  (--bird=2 --wrap=20) exact; new binary (base, no flags) BYTE-IDENTICAL
  (cmp clean) to the pre-patch binary over the full start tape (1507 NMIs).
- Start parity, dense, final binary: base 1507/1507 vram 0 ram<=162; redux
  1507/1507 vram 0 ram<=162 (vs work/banks-ng/ng_tr_dense_{base,redux}.bin).
- Tweak sites do NOT execute on boot/start/mash/mash2 (base vs redux engine
  snaps byte-identical on all four tapes): enemy gameplay with hits not yet
  reached. Verifying the 4 sites end-to-end needs a hit-taking gameplay tape.

## Mash tape + vec mining DONE (2026-11-30)

- tapes/ng_mash.tape (Start@200, Start@600, Right 1000-3000, A 2000-2060)
  trapped at wall 605 in b3_vec_00F6 (site 8388). vecdbg (temp binary with
  fprintf in the vec default, deleted after) showed _v=8500: a real $00F6
  table slot, just unlifted. The D784 scare before it was a misread: (D7,84)
  at fr 602 is vector 84D7 (already lifted); D784 (the bank7 mid-routine
  address) is never a vector.
- Mined, all ROM-PARITY-OK both variants: D784 (bank7: `entry_D784 := *+1`
  alias into entry_D707's tail at the `bcs LD79B`) + the full $00F6 table
  (16 more bank3 addrs) + $00F9 table slots (820A 8225 823A 81F0 8205; the
  y>=16 "entries" are code bytes, excluded by inspection).
- gen_bank.py now promotes `:= *+1` alias lines to real entries when the addr
  is a VEC target for that bank (needed for D784; future mid-routine vectors
  get it for free). VEC: bank-7 split line `00F6 7 D784` (cross-bank target
  resolves via ADDRMAP/PROV). addrmap 769 -> 795, 0 diagnostics.
- Mash parity, final binary, base, dense: 2347/2347 walls vram 0 ram<=175 vs
  work/banks-ng/mash3220snap.bin (tracer stopped at its 20M-insn cap around
  fr 2355; overlap compared). 3200 NMIs traps=0 both variants.
- tapes/ng_mash2.tape (A/Start text-mashing + Right + A pulses): 3200 NMIs
  traps=0 both variants, base==redux snaps (still no gameplay-with-hits).
- Note: work/banks-ng/start1500snap.bin (prior session) does NOT match current
  engine output (constant vram=36 diverges from wall 214; stale config). It is
  superseded by ng_tr_dense_base.bin / ng_tr_dense_redux.bin. Left in place.

## Frontier (next)

- Input research to reach enemy gameplay (take hits: E1A2/B56B; drift func
  EEF0; wrap-back E3D8 needs $6D>=0x13) for end-to-end tweak verification.
  mash/mash2 reach menu/cinema states only (new sound slots fire, physics
  doesn't). Trap-driven loop stands ready; vecdbg recipe: cp combined_run.c,
  add fprintf in the trapping vec default, cc -O0 -I., run, delete after.
- Banks 0-2 (0.0% code) mining on first touch; longer tapes past title.

## Smoke (updated 2026-11-30)

- cd ../ng-disasm && sh tools/rebuild.sh && SUFFIX=ng-redux ROM=../work/roms-new/ng-redux-v1.nes sh tools/rebuild.sh  # 9/9 + ROM-PARITY-OK both
- cd ../ng-recomp/tools/lift && sh mkpilot.sh  # addrmap 795/795, build/eng/eng_run, 0 diagnostics
- ./build/eng/eng_run ROM ../../tapes/ng_boot.tape 67 [--redux|--base|--bird=N|--knock=N|--drift=N|--wrap=N]  # prints tweaks line; 67 NMIs traps=0
- ./build/eng/eng_run ROM ../../tapes/ng_start.tape 1507  # 1507 NMIs traps=0
- dense: sed -e 's/nmi_seen % 30/nmi_seen % 1/' -e 's/eng_snap.bin/DENSE.bin/' build/eng/combined_run.c > build/eng/combined_dense_x.c && cc -O0 -I. build/eng/combined_dense_x.c -o build/eng/eng_dense_x
- python3 ../engine/parity_check.py ENG_SNAP TRACER_SNAP --ram-max 300  # start/mash: vram 0 (rule: engine wall W <-> tracer frame W+1)
- tracer: ../ng-disasm/tools/trace/ngtrace ROM EDGE FRAMES -w 00F6 00F7 -e [-r SNAP 1] TAPE  # NOTE: -w BEFORE -e; tape must be last (arg order is MAXM,-w,-e,-r,-s,TAPE)

## Smoke (repro)

- cd ../ng-disasm && sh tools/rebuild.sh && SUFFIX=ng-redux ROM=../work/roms-new/ng-redux-v1.nes sh tools/rebuild.sh  # 9/9 PARITY-OK + ROM-PARITY-OK both
- cd ../ng-recomp/tools/lift && sh mkpilot.sh  # addrmap 769/769, build/eng/eng_run, 0 diagnostics
- ./build/eng/eng_run ROM ../../tapes/ng_boot.tape 67   # 65 NMIs traps=0
- ./build/eng/eng_run ROM ../../tapes/ng_start.tape 1507  # 1507 NMIs traps=0
- python3 ../engine/parity_check.py eng_snap.bin TRACER_SNAP [--ram-max 30]  # VRAM 0 diffs (rule: engine wall W <-> tracer frame W+1)

## Idle attract loop + /data/data/com.termux/files/usr/bin/sh00E trap-driven DONE (2026-11-30)

- tapes/ng_idle10k.tape (Start@200, pure idle, 12000 walls): full attract loop
  title(~907-1747)->cinema(~1779-3189)->scroll transitions(scy/scx sweeps
  3220-4603)->gameplay area(vram 33baab3a55e3, walls 4996-8926, side-view
  sky/mountain/ground bg, /data/data/com.termux/files/usr/bin/sh400 zero,  script advancing)->story screens
  (8957/9708 dialog boxes, 10640 terrain)->title again(11033+, scy scroll)
  ->cinema(11905+). 24000-wall run: two full loops, traps=0 both variants.
- Trap chain (all wall ~8105-8127, site b5_vec_000E nmi_pc=80BB):
  800C (bank5 JMP-tab slot: STA/LSR/STA/RTS stub; tentry, ROM-PARITY-OK) ->
  8009 (JMP 81FD; tentry; note 8009-800B were .byte filler inside 8006s jmp) ->
  8210 (already lifted; vec case only) ->
  8296 + 8 static siblings (see below; tentries + vec cases, ROM-PARITY-OK).
- Dispatch decoded: L80A8 (asl a/tay, pull ret -> $000E, iny, lda (000E),y
  -> X, iny, lda -> $0F, jmp ($000E)) = RTS-idiom JSR with inline table;
  entry A = word at ret+1+A*2. Call sites: BFB3 (table 8003/8006/8009/800C/
  8000/...), 81FD-path (8210/8327), 8210-path (8270/8276/830D/82B0/82CB/
  82D1/82F6/8296 for values F8-FF). Full $000E universe now in vec-base.txt:
  000E 5: 8003 8006 8009 800C 8210 8270 8276 82B0 82CB 82D1 82F6 8296 830D 8327
  (+000E 6 8000, see below). Sibling targets verified LDA/LDY/LDX starts,
  identical bytes both variants before adding.
- lift.py: vecsites default now prints VECUNK fn/_v/wall before trapping
  (permanent trap-driven aid; mkpilot sed still rewrites to engine_trap).
  addrmap 795 -> 796 (800C) -> 797 (8009) -> 811 (9 siblings + 5 new xrefs), 0 diagnostics.
- GOTCHA: case 0x8000 in b5_vec_000E comes from the `000E 6 8000` line via
  vectgt cross-bank amap resolution (appends last, out of sort order). Do NOT
  add 8000 to the bank-5 line: same-value dup trips the _seen assert.
- Parity, final binary: start 1507/1507 vram 0 ram_max=162 both variants;
  mash 2347/2347 vram 0 ram_max=175; boot/mash2/mash3/mash4 traps=0 to 3200.
- Base-vs-redux idle 12000 snaps BYTE-IDENTICAL: tweak sites (bird/knock/
  drift/wrap) still never fire on no-hit idle. End-to-end tweak proof still
  needs a hit-taking gameplay tape (frontier unchanged).

## Gameplay probes: pad live, stage never interactive (2026-11-30)

- Pad path proven live end-to-end: E819 strobes + reads 8 bits into $28
  (bit-reversed vs tape: tape Right $80 -> game $01; tape B $82 ->
  game $41); snap $28 tracks the tape within a wall. NMI (F91A) polls
  16x$4016/wall every wall in all states (dbg binary, deleted after; recipe:
  cp combined_run.c, add pad counters + oam dump, cc -O0, run, delete).
- Main loop C085: $29==$10 (game-bit4 = tape Start) toggles $1E.7 pause;
  Up (tape $10 -> game $08) never equals $10. Start@title skips to cinema;
  Start@cinema skips ~200w. No other button does anything, anywhere.
- Stage (vram 33baab3a55e3, e.g. play6 walls 4091-8051): OAM = 12 frozen
  HUD/text sprites, $0400 zero always, no scroll, timer frozen. Area script
  DOES run: $0394 cycles 36/a0/1b/04/1f/53/70/04, $E6 0000->0594->A994->5C95,
  $000E vectors fire (see above). Dialog screens show 25-sprite text blocks.
- Tapes play1 (Right+B/A), play2 (Start@title), play3 (Start@stage), play4
  (Start@cinema x2), play5 (Up taps), play6 (clean Start@title + Right),
  play7 (Left mirror + state census), play8 (Start@2nd title): all traps=0 to
  12000-15000, all converge to title->cinema->vista->story->title loop.
  The vista never yields control in any probe; base==redux everywhere.
- Banks 0-2 still 0.0% code, never called (no traps). Tweak sites (bird/
  knock/drift/wrap) still unfired: end-to-end tweak proof blocked on reaching
  real gameplay with hits. Next: determine demo-vs-stuck (compare against a
  reference emulator at the vista; check whether real HW advances past it).

## Handover-quality 2026-11-30: attract proven, gameplay still locked
- eng_dbg every-100-wall log to 12000 (idle + play6, debug binaries deleted
  after, bins deleted same session): throughout $6D=00 $6E=00 $76=00 $BE=00
  $04B8=00 $63=00 $8B=00 $65=00 $77=00 $83=00 $84=00 $8A=00 $8C=00 $1E=00
  $0600=00 $0300=00 $0303=00 $0313=00 (01 during vista) $033F $0380/$0385/$038B
  $1C/$1D/$56/$59/$5C $A1/$A7, bank=4, pc=FA1F (NMI exit). $0394 cycles,
  $E6/$E7 active during vista w5000-8926 ($0394 A0, $E6 B2/05, $E7 93/94,
  $0313=01), else $E6=00. $0700-$0704 all 00 (C124/C128 menu never runs).
  $0000 cycles 97/80/A1. Main loop C085->E3B4->D5B3->LE347->C085 ($04B8=00
  -> C0E3, $BE=00 -> C085). E3C9 (dec $76, $65=$10, LE4F6 Start-wait) never
  taken. $04B8=$C0 via DF3A/LD695 never set; $0400 actors never spawn.
- Play6 Start@950-975 + Right vs idle: scroll diverges w402-502 (00B9/00EB vs
  0000, Start skip to cinema earlier) but $6D/$BE/$04B8/$63/$8B/$65/$76 stay
  00, same vista loop. Start@title skips demo title, does NOT start game.
- Title menu C124/C128 (A+Right inc $L0000 game $81, A+Left dec game $82,
  Start game $10 then wait-release, return $L0000; hidden C0E9 JSR C124 then
  STA $6D) never runs in attract ($0700=00). Next: tape A+Right ($81) /
  A+Left ($41) during title 907-1747 to change $L0000/$6D, then Start ($08);
  also Select, B, Up+Start, and A+B+Start+Up $D8 cheat path at C0E9.
  Tape->game bits: Right $80->$01, Left $40->$02, A $01->$80, B $02->$40,
  Start $08->$10, Up $10->$08.
- Boot note: E526 sets $76=02 $65=$10, but every-wall log shows $00 from wall
  7 ($56=10 w3-4 bank4 init, $56=1B w7 bank5 800F level data). WR watch
  (patched runtime.h, $65/$76/$6D/$6E/$63/$04B8/$BE) to 30 walls shows ONLY
  RAM-clear writes (w=1 pc=C06B); EAC1 ($63=$96 from AFB0) / E902 / F653
  writes not yet logged by wall 32. $65/$76 cleared via C085-loop dec
  (LF7E4 dec $62/$63, DFE9 dec $65 via $B560[y] with $0400=0) but $8B never
  sets because D5B3 never calls D63A/DFE9 when $04B8=00. Full chain in
  scratch/CURRENT_TASK.md.
- Tracer cap 20M insns (~fr 2355) cannot reach vista (4996-8926 needs
  ~42-76M). Next: ngtrace with higher MAXM (e.g. 100M) to 9000+ walls idle,
  compare VRAM to prove demo authentic. Tweak sites unfired (base==redux).
  Banks 0-2 are data (AF2C/AFC6/AFB0/AF9A/AF42/AF58/BFE0/B000/AC30/AC90/AD20/
  AD50/AD80/ADB0/ADE0/B300/B400/B500/B560...), 0.0% code - correct.
- Debug recipe: cp combined_run.c combined_dbg.c, python patch nmi_hook to
  log every 100 (or 10/1) with $6D/$6E/$76/$BE/$04B8/$63/$8B/$0394/$E6/$E7/
  $E4/$E5/$0A/$0B/$0300/$0303/$0313/$033F/$0380/$0385/$038B/$1C/$1D/$56/$59/
  $5C/$65/$77/$83/$84/$8A/$8C/$A1/$A7/oam0-3 + $0000/$0700-$0704, fputc(10)
  for newline, cc -O0 -I. combined_dbg.c -o eng_dbg, run absolute ROM/tape,
  cp log, rm bins/binaries same session. WR watch via patched session-home
  runtime.h.

## REAL GAMEPLAY REACHED + actor mining + tweak proof (2026-11-30)

- Cutscene flow (bank4 play_cutscene): entry_8000 clears the 0300h page; L8046 runs script 0 (opening). Start edge (83A9 edge detect, game bit 10h) exits via L813E end_cutscene (no 0303h set) to pad check: A+B+Select+Down+Left (game bits E6h) = sound test, else L80AE runs script 0Dh. Start during 0Dh exits to 0Ch which runs then returns to reset = GAME (E902, hp=10h lives=02 timer=96h).
- So: Start#1 in script 0 -> 0Dh; Start#2 in 0Dh -> 0Ch -> gameplay. Single Start = 0Dh plays out = attract continues (all play1-8 tapes). 0300h stays 00 throughout (area number, not script id); watch 0304h/0Ah for script progress. C0E9/C124 menu is a dead end (no callers).
- tapes/testgame.tape: Start at 200 + Start at 400 (game near w666) then Right/B/A play. 6000 walls traps=0. Evidence: scroll 51h advances, 0400h actors spawn (batter/knife/hound), Ryu jumps (y/vy/flags), takes hits (hp 10h down to 02h), DIES (lives 02->01->00, respawn hp=10h timer=96h).
- Actor dispatch E243 (lda 0410h,x, table LC195, jmp indirect) mined 11 kind targets: C3BD C3E1 C402 C41B C431 C466 C487 C4BE C67F C6B3 D5B2. Method: tracer -e run with JMP-ind-only filtered binary (session copy, deleted after); full table dumped from ROM (kinds 00-49, 3 FFFF gaps; 35 kinds unmined until later stages). tentries/prg7.tentries (+redux twin) and vec-base 0000-7 line extended; rebuild ROM-PARITY-OK both; bank7 code 60.4 -> 63.2 pct.
- Tweak end-to-end PROOF: same tape base-vs-redux, first RAM divergence at w966 (62h/68h/6Ah/6Bh, hp equal) = knockback E1A3 (01->00) on first batter contact; hp diverges by w1086 (base 0D vs redux 0E, bird B56B 03->01 in the mix). Deterministic binary plus identical tape, ROMs differ only in 4 tweak bytes, so any divergence is a tweak firing. 169 of 200 snap walls differ post-first-contact.
- Debug bulk deleted same session (tracer 136K edge, 832K snaps, session binaries/scripts, work/banks-ng 34M->15M). work/traces (187M) and work/lift (33M) are other tracks (fq/jts/Nov-11) - left untouched.

## Wall-climb + boxer zone (2026-11-30, committed)

- Blind play stalls at scroll 032C-035C: cf (coll flag 8C) goes 00->03 and sticks (DataCrystal: 01 right wall, 02 right latchable). A-taps toward the wall do nothing because wall-state input routes via LEBF1 not F087: right-latch needs A+Left (game 82h = tape 41h, LEC03), left-latch needs A+Right (game 81h). LEC34 jumps (vy FEh, 8C=C0h, face flip). Symmetrical jump-off-away-to-climb.
- tapes/testgame4 (A every 30w) parks at the wall forever (ry frozen): toward-wall taps are action 0Ah no-ops. tapes/testgame5-6 alternate A+Left/A+Right: jump off left face, drift back, regrab (cf 03<->0C, sc 0348-035c, grabs ry a0->b7...). Tight 25-wall cycles (testgame7: 5w tap + 20w hold) climb monotonically (grabs a6->9e->96->8c) and top the wall near ry 83h, scroll passes 035C.
- Over the wall: E243/LC195 boxer family kinds 44-49 (C1F9 C21D C241 C26A C27C C2A3) mined via filtered-tracer enumeration (VECUNK C1F9 at w2107). Boxer gauntlet sc 0360-0521, then stuck again at second wall sc 0521 (same latchable mechanic). Deaths respawn at checkpoint sc approx 0265 with full hp (lives 02->01->00, then LE4F6 card).
- Second-order dispatch found: DBC3 jmp (0017h) with table DBC9 (12 entries, indexed by 04C9h): DBE1 DBE5 DBF8 DC00 DC2A DC13 DC17 DC48 DC66 DC6C DC72 DC78, all mined (AI routines near hound/batter code). Exit_tile table LE88C (kinds 0A-0F -> E898 E899 E8D2 E8EA E8A0) mined preemptively; never fired yet (no exit touched). vec-base 0017 line holds DBC9+exit, 0000 line holds actors; tentries match. bank7 code 65.8 pct.

## Death autopsy + bank model + survival plan (2026-12-01, uncommitted tapes)

- testgame10-fixed (Up+B at x513 off-grid) to 40000w (tg13: 417M insns): NO
  new ty==3 targets. $C9 (weapon) = 00 and $64 (ninpo) = 00 the whole run,
  so Up+B can never fire Jump&Slash (needs weapon $81-$85 + ninpo). One
  ninpo pickup at ~w10910 ($64 00->05), lost at death.
- Death at ~w11135 (scroll $0A97, hp 01->00, $8B bit $40 = dead flag): scroll
  rewinds to $0A8B, then full re-init (hp=$10 lives=$02 ninpo=$00, $8C=$C0,
  timer frozen $4D, $0300=$88?, $0313=$11) and the run sits in the bank-3
  text engine ($8062 loop, 81DD/8388 dispatches) w11150-11300, then LE4F6
  Start-wait (E4F6/E4F8 spin) w11400-40000. Lives=00 since w8000, so this
  death = game over (no checkpoint respawn). Start-after-death untested.
- Bank model corrected: PC >= $C000 ALWAYS executes fixed bank 7 (bk field
  is just the $8000-window register). Real fixed-bank sites: E251 (actor
  dispatch, routine entry E243: LDA $0410,X..JMP ($0000), 17 targets),
  DBC5 (AI dispatch, routine entry DBC3: LDA $04C9,X..JMP ($0017) at DBC5,
  table DBC9 12 entries), EBEE (JMP ($0017) site, targets EC7B/ED0D/EDB1/
  EE55/EE99), F82E (JMP ($0000) site, 6 F-targets). True switched-bank
  dispatches only: bank3 81DD/8388 (dialog/text, vec 00F9/00F6), bank5
  80BB, bank6 81A1 (vec 000E). Banks 0/1/2 hold NO indirect sites (data +
  per-frame mapped: FA13->2, C03D->0, D8E8->2, F94A->1, F9FB->3); all 8
  banks differ ~15-16KB pairwise (no engine copies).
- tg14 (testgame10 to 11300w, -r 5 fine snaps) site census: bk=E251x17,
  EBEE->ED0D/EDB1/EE99, F82E->all six, DBC5->DBE1 (first+only AI-index fire
  at w10907), bank3 81DDx5/8388x15, bank5 80BB, bank6 81A1. EE55/EC7B and
  11/12 AI routines did not fire in this run (mined earlier or static).
- Tapes (untracked): testgame8 (sparse climb), testgame9 (dense 25w climb),
  testgame10 (t9 + off-grid Up+B), testgame11 (t9 to w8600 then calm
  Right+B hold + A-taps/200w + A-away/1000w + Up+B/2000w, to 40000w),
  testgame12 (t10 + Start@11500/11700 to probe LE4F6 exit, to 20000w).
- Next: run t12 (LE4F6-exit proof), then t11 (survive past room-0 end
  $0B00: died 117px short at $0A97 with lives already 00; calm phase
  should take less chip damage through the boxer gauntlet 0521-0A8B).

## LE4F6-exit + pause-loop proof (2026-12-01, testgame12/tg15)

- testgame12 = testgame10 + Start@11500/11520 + Start@11700/11720, 20000w:
  Start#1 EXITS game-over LE4F6 -> FULL NEW GAME (w11600 bank-3 cinema,
  scroll $000D hp=$10 timer=$95 $0300=$07; w11700 live gameplay scroll $51
  hp=$0F = took a hit within 100w of spawn). No new ty==3 in tg15 census
  (EE55 still never fires; DBC5->DBE1 the only AI fire).
- Start#2 landed in live gameplay -> PAUSE ($1E=$80 confirmed in snaps,
  F5A2/F5A5 2-PC spin, all RAM frozen w11800-20000). F5A2 = pause loop.
  Lesson: never single-Start inside live play; use late pairs (pause+unpause
  = ~40w hiccup if alive, continue-skip if at LE4F6).
- Validated loop: death -> bank-3 game-over text -> LE4F6 -Start-> new game
  (cinema -> gameplay). testgame13 = testgame11 + Start pair 35000/35020.

## Survival attempt + farming strategy (2026-12-01, testgame11/tg16)

- testgame11 (dense climb to w8600, then calm Right+B + sparse taps) to
  40000w (tg16: 410M insns, final PC=E4F8 LE4F6): FAILED differently.
  Early: lives 02->01->00 by w7000 (deaths), checkpoints. w9500: first
  WEAPON pickup ($C9=$80 Fire Wheel, ninpo $64=00 so unusable) at sc=05FC
  while latched $8C=$03. w9500-15000: STUCK latched at sc=05FC (sparse
  taps cannot climb), hp 03, refill to 0C ~w14xxx. ~w15600: TIME-UP death
  (timer $63 0C->00) -> lives=02?? sc=0773 hp=$10 tmr=$02 park at LE4F6
  w16000-40000 ($0300=$00 $0313=$00 this time). maxscroll=0827 < 0B00.
- Lessons: (1) sparse taps stall on latches - dense 25w cycles are the
  vehicle; (2) the timer is real (~107w/tick, time-up ~15.6k); (3) need
  more lives/hp through the 0521-0A8B boxer gauntlet.
- tg16 ty==3 census: no unmined targets; DBC5 fired DC13+DC72 (two more
  AI routines confirmed live, already in tentries).
- Farming strategy: periodic Start TAPS (not pairs - releases come from
  interleaved original cells) every 5000w: gameplay->pause+unpause hiccup
  (two taps 40w apart), cinema->skip, LE4F6->continue+skip. Continue
  desyncs tape-vs-state = varied attempts per run. testgame13 = t10 +
  Start taps at x013/x053 of 15000-35000.

## Full LC195 action-table mining (2026-12-01, 97 new routines)

- Two-level dispatch PROVEN: LC195[kind] = per-kind ACTION TABLE base
  (data, never executed); E251 target = table[action] ($0410,X index).
  Kind-00 table C1ED holds the 6 boxer actions (boxer actors use kind 00
  + action 0-5); LC195[44..49] = the action routines themselves (never
  used as table bases). Fired targets were always action routines.
- Read all 47 live tables from ROM; action counts visible (words run to
  the `A5 79 09 40` stub-tail marker or code): every fired action sits
  exactly in its kind's table. Cross-checked all tables against the
  ng-progress routine names (gunner C2B6/C2DC/C307, thrower, knife,
  crouch, kicker, runner, bat, dog, bird(2), jet, ninja(5), stone(5),
  ghoul(3), lurker(4), shots, barbarian(8), bomber(4), basaquer(6),
  kelbeross(3), malth(6), bolts(3), devil(2), ball(2), jaquio,
  final-boss(3), sickle, leave). Kind 43 = pure leave.
- Added 97 action routines (deduped; k28/k30 share 5) to prg7.tentries
  (+redux twin) and vec-base `0000 7`. First attempt wrongly added the
  41 TABLE pointers as code entries (broke lift: fall-through into table
  bytes `DC C2...` at C2B2); reverted, added action routines instead.
- Rebuild base+redux ROM-PARITY-OK; bank7 code 73.2 -> 86.2 pct. Relift
  OK (addrmap 874 -> 1145). Verify: boot 70 traps=0, start 1510
  traps=0, engine testgame.tape 6500w traps=0.
- Commits: ng-disasm 93719ed. testgame14 = t10 + single Start taps at
  15014/26514/38014 (continue farming without pause-park).

## Farming works: 4 attempts/run, weapon windows found (tg18/testgame14)

- testgame14 (t10 + single Start taps 15014/26514/38014) to 40000w: FOUR
  desynced attempts. A1 dies 0A97 ~w11135 -> LE4F6; tap -> A2 (dies
  ~w20800 at 07BB, lives 00); tap 26514 -> A3 (reaches 07EA, dies
  ~w35700); tap 38014 -> A4 (alive at 40000, sc=0537 hp=05 lives=02).
  maxscroll still 0A8B. NO unmined ty==3 (room 0 only).
- Ninpo economy decoded: lanterns give ninpo refills ($64 grows to $24)
  + WEAPONS at fixed scrolls (A2: Throwing Star $81 at sc~02AC,
  Fire Wheel $80 at sc~05AC). Weapons lost on death. Up+B taps MISSED
  both windows (16513 latched $8C=03; 20513 unknown state, no spend).
  Star costs 3, Wheel 5; had 0A/16 ninpo. A2 held $81+w0F ninpo at
  w16800-17300 grounded fighting - a tap THERE would have fired.
- Attempt-2 autopsy (15000-17600): continue -> sc 0000; hits by w15300;
  ninpo 05/0A pickups sc 0136/015C; weapon $81 sc 02AC; wall-1 latch
  035B (16500-16600); gauntlet 0347-0568; death 054D (lives 02->01) ->
  checkpoint 0568. Lantern breaks are desync-dependent (A3/A4 got none).
- testgame15: t10 + Up+B every 500w (x213, no restore; next cell
  reasserts) + Start taps 15014/26514/38014/49514, 60000w -> 5 attempts.

## ROOM 0 CLEARED: exit at scroll $0B00 -> room 1 (barbarians!) (tg19/t15)

- testgame15 to 60000w (tg19, 566M insns): maxscroll=$0B00. A1 (t10 cells)
  reaches 0B00 ~w11100 (hp=02 lives=00) -> room transition ~w11300-11400:
  scroll resets 0000, timer refills $96, $6D=01 $6E=01 (area 1 / room 1),
  bank-3 intro 11500-11700, then death (lives 00) -> lives=02/hp=$10
  continue-init -> LE4F6. $0300=$81/$0304=$88/$0303=$18/$0313=$11 around
  the transition (cutscene/area state, TBD).
- Room-1 actors CONFIRMED via E251 in fr 11300-11900: CCA5 CCC5 CCE1
  CCEC CD02 (barbarian walk/stride/stop/hold/turn? = kind $17 table) -
  all inside the mined 97. Full-60k ty==3 census: NO unmined targets.
- Exit_tile handlers (E898-E8A0) did NOT fire: the 0B00 exit is
  scroll-driven (scroll >= pages), not tile-driven. LE88C table's role TBD.
- A2-A4 + paused-A5 as before (weapons $81/$80, checkpoints, time-ups).
  A4 stalled at latch 044B (no A-taps after 40000 in t15!). 49514 tap hit
  live A4 -> pause to 60000. Lesson: taps must land in LE4F6; attempts
  can outrun 11.5k spacing.
- testgame16: t15 + dense 25w cycles extended 40020-70000 (A1-exit cells
  0-40000 untouched) + Up+B to 70k + Start taps respaced to 14k
  (15014/29014/43014/57014), 70000w. Deterministic A1 exit + full attempts.

## tg20 VOID + testgame17 fix + tg21/tg22 room-1 death autopsy

- testgame16.tape BUG: head is '0 0 / 225 0 / 425 0' - the 200/400
  two-Start entry was dropped when building t16. tg20 (70k) ran pure
  attract (scroll/hp/lives 00 all run, bk 3/4, final PC=8482/bk3).
  6.18M edge recs, 0 novel ty==3 vs 185-entry mined set.
- testgame17 = t16 + restored '200 8 / 400 8' entry (first 1095 lines
  identical to t15). Committed here + testgame18 (100k: t17 head
  <70000 + grid extension to 100000, taps 71014/85014/99014).
- Up+B RULE CORRECTED: taps at x213/x513/x713, i.e. 100-wall blocks
  (w//100)%10 in {2,5,7} offset +13 - NOT every-500w. t18 extension
  uses the true rule (t15-t17 all follow it; notes saying x213-only
  were incomplete).
- tg21 (t17, 70k, 681M insns, final PC=E4FA/bk7 = LE4F6): 5 attempts.
  A1 0B00@w11100 -> room-1 intro (rm=01 ar=01 tm=96) -> death ->
  reload -> LE4F6; tap 15014 -> A2 ($81 weapon w21000) -> LE4F6@28000;
  tap 29014 -> A3 -> LE4F6@42000; tap 43014 -> A4 -> LE4F6@56000;
  tap 57014 -> A5 (alive 66400, dead by 70000) -> LE4F6. Novel ty==3: 0.
  Fixed-region census: E251->C3E1/C6B3/C21D/C2A3/C431/D5B2/C26A/C27C/
  C487/C466/C241/C4BE/C1F9/C3BD/C67F/CD02/C41B/CCE1/C402 + DBC5->DBE1/
  DC13 (all mined); EBEE->ED0D/EDB1/EE99; F82E->F831/F83E/F850/F85D/
  F86A/F86F. Exit_tile handlers: 0 fires in fr 11000-12000 (scroll exit).
- tg22 (t17 slice, 12100w, -r 5, 13.3M edge): transition w11380
  (sc 0B00->0000, rm/ar 00->01, tm 4B->96); room-1 intro to w11625;
  death w11630 ($8B=$40, hp 02->00, lives 00); bank-3 death code to
  w11665; w11670 FULL RE-INIT (hp=$10 lives=02 rm=00 ar=00, NO Start,
  NO LE4F6 dwell) = game-over LE438-style auto-reload ($76=02 path);
  w11670-11885 frozen cinema (tm=94/sc=0000 stuck, bank-3 gameplay pcs
  + bk2 e7fc); LE4F6 spin from w11890 (pc e4f6/e4fa alternating).
  Edge fr11669: E3DE->C028 E43C->C028 E487->C028 E4CC->F104, then
  E4CF->F5A2 / E4CC->F104 per-frame. Tap 15014 exits LE4F6 normally.
- LESSON: death with lives 00 does NOT need Start to reload (lives
  refill automatically); Start is only needed to EXIT the ensuing
  LE4F6. 14k tap spacing works because attempts die within ~11-14k.

## tg23: testgame18 to 100000w (8 attempts, still no new code)

- tg23 (t18, 100k, 975M insns, 10.46M edge recs, final PC=8357/bk3 =
  live gameplay): novel ty==3 = 0 vs 185 mined. maxscroll still $0B00
  (A1 @w11100). Rooms seen: {0, 1}. Taps 15014/29014/43014/57014/
  71014/85014/99014 all land clean (attempts die within ~11-14k).
- Attempt map: A1 room-1 entry (RESET w11400) -> intro death ->
  auto-reload -> LE4F6; A2 ($81 weapon @20000, checkpoint 05FB/078B)
  -> LE4F6 ~24400 -> tap 29014 A3 (checkpoint 078B) -> LE4F6 ~37700
  -> tap 43014 A4 (checkpoint 078B) -> LE4F6 ~52700? -> tap 57014
  A5 -> 71014 A6 -> 85014 A7 (02->01 @~87864, checkpoint 0000)
  -> 99014 A8 (alive at 100000, sc=026a hp09 lv02).
- CONFIRMED mechanics: death with lives left -> checkpoint respawn
  (sc=last-checkpoint e.g. 05FB/078B, tm refills 96); death with lives
  00 -> game-over card (~35w) -> LE438 auto-reload (hp10 lives02)
  -> ~220w frozen cinema (tm/sc stuck) -> LE4F6 Start-wait; Start tap
  exits to full new game. Pause never hit (1e=00 all run).
- NEXT: blind attempts are now deterministic repeats - A1 always
  enters room 1 with 0 lives. Need tool-assisted room-0 survival
  (save the 02->01 @2700 sc0521 and 01->00 @6300 sc0827 lives)
  so room 1 is entered with lives to spare (boss/stage-2 mining).
  tg22r.snap (-r 5) has actor RAM ($0400) for autopsy of both deaths.

## Hang anatomy + Up null-result + kindmap (tg24/tg25, testgame19a)

- Respawn-hang decoded (tg24 -r 5 snaps): death -> checkpoint respawn
  LATCHED ($8C=$10, e.g. 0521 x80/y61, hp10). Tape has no Up and
  A+dir re-latches in place -> 150-190w treadmill (sc/tm/x/y frozen,
  gameplay code cycling), then the game auto-reloads the area via the
  LE409 tail (edge E41F->E902 once; bin scan: JSR E902 sites are E41F
  E51A E557 E8BA E8E1 E8F9, so E41F = LE409-tail jsr) to an earlier
  checkpoint (0521-hang -> sc 0021 tm96; 0827-hang -> sc 0000 tm95),
  lives/hp untouched. Hangs cost TIME (~190+150w), not lives.
- testgame19a (t17 + Up OR-ed into walls 2300-2900 cells) to 3200w:
  BIT-IDENTICAL to control through w3200. Tape-Up is a gameplay no-op
  here (Up only matters as Up+B ninpo when armed+grounded). Committed
  as documented null result.
- Death census room 0: hit ~2552 (hp02->01) + kill ~2642 (hp01->00)
  in wall zone sc0490-0520; bleed-out over pass B; kill ~6275 sc0820
  (01->00). Active kinds all mined: boxer-00 (C2A3/C21D/C26A...),
  kind-03 C3E1, kind-09 C6B3/C67F (heavy), barbarian-23 in room 1
  (CD02/CCE1). No new targets anywhere (tg23: 0 novel/10.46M).
- ng-disasm tentries/lc195-kindmap.txt (committed d0b7f4c, pushed):
  kind->table->routines for kinds 00-49 from ROM bytes at $C195
  (kind00=C1ED 6 boxer actions ... kind43=leave, 44-49=direct boxer
  routines). Stub-tail A5 79/09 40 ends kinds 00-16,33 cleanly;
  other tails unverified except tracer-observed routines (*).
- NEXT: room-1-with-lives needs preventing 1 of the 2 room-0 deaths.
  Blind Up does nothing; options are sword-saturation variants in the
  04xx-052x wall + 06xx-082x zones (12.1k slices ~1min each), or the
  weapon route: A2 got Star $81 at sc~02AC + ninpo; micro-adjust
  sc0250-02C0 cells to grab it, then existing Up+B taps clear screens
  (grounded zones only). 100k reruns are pointless (deterministic).

## Sword-saturation breakthrough: room-1 WITH lives (t19b fail + t19c success, tgE/tgF)

- RAM map pinned by snap autopsy: $65=hp ($10 full), $76=lives ($02),
  $63=timer ($96), $51/$52=scroll, $C9=weapon, $64=ninpo, $8B dead ($40),
  $8C latch, $0300/$0303/$0313 area markers. Baseline t17 room-0 deaths:
  hit ~w2540 sc047C hp02 + kill ~w2640-3000 sc04F6-0521 (lives 02->01,
  respawn sc0021); kill ~w6260 sc0824 hp02->00 $8B=$40 (lives 01->00,
  respawn sc0827 latched 150-190w treadmill, auto-reload via LE409 tail
  edge E41F->E902 to sc0000).
- testgame19b (t17 + B OR-ed into ALL early cells 800-8000, A-taps
  81->83/41->43): CLIMB KILLER. Diverges fr820, stuck at first wall 035B
  fr2000-6980 ($8C=03 treadmill, hp07 lives02, timer 62->3D bleed).
  Lesson: A+away climb taps must stay B-free; base holds may carry B.
  Kept as documented negative result.
- testgame19c (t17 + ONLY base 80->82 in 800-8000, A-taps 81/41 clean,
  matching the post-8000 pattern): prevents BOTH room-0 deaths in the 7k
  window. fr2500 sc0516 hp05 (baseline 047C hp02); fr2700 sc05B7 hp03
  lives02 alive past 0521 (baseline dead lives01); fr6260 sc05FB hp0A
  lives01 alive (baseline death lives01->00). 7000w ends sc078B hp06
  lives01 vs baseline sc0169 hp0D lives00.
- tgE (t19c 12100w, 111M insns): maxscroll $0B00 @~w8500 hp02 lives01
  (baseline: lives00); room-1 entry sc0000 tm96 $0300=$81/$0303=$18 with
  hp01 lives01; room-1 intro death -> lives00; second attempt grabs Star
  $81 + ninpo $19/$1E (Up+B economy live; baseline $64=00 all run).
  ty==3: 0 novel (62 distinct, 1.72M recs vs 193-entry vec-base).
- tgF (t19c 70000w, 680M insns, 7.42M recs, final LE4F6): 0 novel ty==3
  (69 distinct). ONE room-1 entry (A1 fr8900 lives01, 0B00 held
  fr8500-8800); A2-A5 desynced (LE4F6-tap restarts run mid-pattern
  inputs at scroll 0) and never reach 0B00. Weapon $81 live at fr45000.
  FIRST exit_tile fire ever: E8A0 x1 at fr8721 (src E889, bk2) at sc0B00
  just before the fr8900 transition - the room-0 exit IS tile-driven
  (earlier scroll-only conclusion was from 0-fire runs that never
  touched it with lives). Barbarians CD02/CCE1/CCA5/CCC5 active room 1;
  AI DBC5->DBE1/DC13 only. No bosses/stage-2 yet (single room-1 visit,
  intro death).
- NEXT: (a) re-sync attempts - loop the successful A1 0-12k input
  program per attempt instead of LE4F6-tap desync, or add post-8000
  approach holds so restarts play early scroll correctly; (b) keep A1
  alive through room-1 intro (hp01 entry is one hit from death -
  prevent the ~fr3000-3500 lives02->01 loss in the 05xx-08xx gauntlet,
  and/or grab Star $81 at sc02AC grounded); (c) then boss/stage-2 mining.

## Re-synced farming: testgame20 tiles the winning program (tgG, 2 room-1 touches)

- Problem: LE4F6-tap restarts (A2+) ran mid-pattern dense inputs at
  scroll 0 (no approach hold) - desynced, died early, never reached
  0B00 (tgF: only A1 exited). Fix: testgame20.tape = canonical A1
  program (t19c walls 425-15014: approach + B-base climb + 21x Up+B
  from 8213) tiled into 5x 18k blocks, taps at 18000/36000/54000/
  72000 (boot 200/400 kept in block0). 5464 lines, ends 90000.
- tgG (t20, 90000w, 893M insns, 8.07M recs, final LE4F6): 0 novel
  ty==3 (70 distinct vs 193 mined). ZERO pause hits ($1E=00 all 901
  snaps - 18k spacing works, taps land in LE4F6 every time).
- Block maxscrolls: b0 0B00 (A1 exit), b1 08DB, b2/b3 0974, b4 0B00
  (A5 touches 0B00 but DIES on the screen). Two 0B00->0000 events:
  fr8900 A1 (hp01 lives01, 300:81/303:18, E8A0 exit-tile fire fr8721
  srcE889 - live exit touch) and fr79100 A5 (hp10 lives00, 300:00 -
  death-respawn lives01->00 at the exit screen, NO tile fire).
- Weapons: Star $81 held fr10600-12100 (A1 post-game-over 2nd run
  grabs it at sc~02AC); Fire Wheel $80 fr76500+ (A5 grabs at ~05AC,
  carries to 0B00, dies there hp03->00). Up+B economy live whenever
  armed+grounded; baseline never armed.
- NEXT: fine autopsy slices (-r 5, ~1min each): (a) Star pickup
  first-pass vs second-pass state at sc02AC (grounded? $8C? slash
  timing?) so EVERY first pass grabs it; (b) 0B00-screen death
  (A5-class: hp03 +Wheel armed dies before tile touch -.*
  airborne/latched during Up+B windows?); (c) room-1 intro death
  (A1 hp01 entry = one hit from death). Then testgame21 with
  targeted tweaks (Star-grab cells, denser sword/Up+B in
  08xx-0B00 + room-1 intro), still tiled per-18k-block.

## Pulse breakthrough + ninpo disasm (testgame21, tgI)

- Theory: sword swings are EDGE-triggered (held B = one swing at hold
  start). Test: testgame21 = t20-block0 to 12100w with base holds
  pulsed 82/80 every 10w (A-taps 81/41 untouched) + Up+B every 200w
  (5x density, 29 taps). tgI (111M insns): FIRST-PASS Fire Wheel
  $80 at fr3780 sc058C (t19c never armed first pass; Star only came
  on 3rd pass). A1 reaches sc07AD fr9000 hp01 lives02 (one MORE life
  than t19c). Death ~fr9500-10000 (02->01). 0 novel ty==3 implied
  (census in tgJ). Pulse ADOPTED for all future tapes.
- Ninpo disasm (bank7 lift): ED55-ED78 (in ED0D-family EBEE player
  handler): requires $84 bit3 set, $C9 == $85 (CMP+BNE exit), $64 >=
  5 (SBC $64-=5, BMI exit), then A=$1A -> $0600 (projectile spawn).
  Other EBEE entries check $C9 == $85 (EC7B/ED0D/EDB1) vs $80 (EE99
  body at 27983 - the Wheel handler, which DOES fire per census).
  Our $80/$81 arms never spend $64 (no -5 steps ever observed) -
  Up+B 7w taps never catch the right state (probably latched/
  airborne during dense climb; $84.3 edge never sets).
- NEXT (testgame22): tile pulse everywhere (all 5x18k blocks) + keep
  500w Up+B + add 15w Up+B holds at body-abs
  [4950,6450,7950,9450,10550,12050,13550] (post-pickup windows +
  late gauntlet + pre-exit; inert when unarmed, screen-clearing when
  armed+grounded). Watch $64 -5 steps, first-pass arms, hp/lives at
  0B00, room-1 entries. Full 90k (tgJ) for direct tgG comparison.

## Tape-cap truncation + 85 weapon + ninpo shelved (tgJ/tgK)
- INFRA BUG (fixed): ngtrace+engine capped tapes at 8192 entries.
  t22/t23 pulse tapes have 12513 entries, so entries past 8191
  (wall 59710) were SILENTLY DROPPED. tgJ walls 59710+ INVALID:
  A5 0B00 autopsy (frozen 80-hold), FFFF wrap, 72000-tap-eaten.
  Rule: wc -l every tape vs cap before launching. Cap now 65536
  in ngtrace.c + engine_main.c (ng-disasm 1c2298f, pushed).
- 85 THIRD WEAPON (tgJ, valid region): 00-85 at fr45100 sc05D4
  while LATCHED (8C=10, same latched-grab pattern as Star). Held
  to fr46400, lost on death. Actor RAM: NO projectile spawn; only
  0427 02-08. 64 drops also occur UNARMED and WITHOUT hp change,
  so 64 is not reliable ninpo-ammo evidence (likely countdown;
  D66A ticks it down). ED55 path (C9==85, 64-=5, 1A-0600) real in
  code but never observably fires. NINPO SHELVED.
- Pulse verdict blocks 0-2: t20 0B00/08DB/0974 vs t22 0888/089C/
  076F vs t23 0902/07E8/08E0. Holds poison (12w stands eat chip).
  Pulse grabs lanterns (first-pass Wheels) but swing-lock costs
  survival. Best program remains t20 clean movement. NEXT (t24):
  t20 + pulse ONLY in pickup windows body-abs 1500-2100 (Star)
  + 4500-5600 (Wheel), per block. About 7200 entries. tgL 90k.

## Surgical pulse fails, early-pulse tradeoff, strategy reset (tgL/tgM)
- t24 (t20 + pulse ONLY in pickup windows 1500-2100 + 4500-5600):
  tgL 90k: blocks 0888/07E7/0977/0974/08DB, ZERO 0B00, no exits.
  Wheel only fr44100 (block2, late). Windows MISSED the real
  pickup walls (Wheel lantern needs edges at 3700-3900, Star at
  1700-2100 unhit). Windowed pulse = worst of both. 0 novel.
- t25 (t20 + pulse 800-8000 per block): tgM 90k blocks 0981/08EC/
  08DF/073B/08A7, no exits. First-pass Wheel AGAIN fr3800 (3/3
  with 800-8000 pulse: t21, tgJ-b0, tgM-b0 - edge mechanism
  CONFIRMED) but scroll down 1-2 screens vs t20 everywhere.
- TRADEOFF (repeatable): early-pulse arms first pass but costs
  scroll/survival (swing-lock); t20 clean movement reaches 0B00.
  Attempt-to-attempt variance is large even within one tape
  (deterministic chaos: early kills cascade) - single-run deltas
  of 1 screen / 1 life are NOISE. Only multi-block-consistent
  effects count (holds-poison 3/3, Wheel-grab 3/3).
- RESET: stop marginal program tweaks. t20 stays the base. Next:
  (1) 12.1k A1-screening family (fast) targeting the 05xx-07xx
  life loss (lives02 entries); promote winners to 90k. (2) room-1
  intro autopsy + tactics once lives02 entries exist. (3) hp
  refill routing (03-0C refill seen - food at fixed scrolls?).

## ROOM-1 EXIT: stage-1-1 fully mapped (tgR, t30 27k blocks)
- t30 = t26-program re-tiled 3x27k (taps 27k/54k/81k) for deep
  room-1 time (18k/attempt vs 9k). tgR 90k: b0 exit@8800 r1max
  078B; b1 exit@33600 r1max 06CB; b2 DOUBLE-TOUCH: death at
  r1-0B00 respawn at checkpoint 0087, re-touch 0B00@65100, CLEAN
  TRANSITION @65400 (0000/tm96/6D=01/6E=01/300:81). 0 novel
  ty==3 (70 distinct) - exit path uses mined code only.
- Post-exit: new area loads, hp01 dies in its intro (~65500),
  game over (lives00) -> auto-reload lives02 -> LE4F6 to tap.
  Room-1 tail enemies: kinds 04/05/13/5C @0A13 (handlers mined).
  Enter the r1-exit with lives01+ and the run continues into
  the next area (boss/stage-2 mining). That is THE target.
- CORRECTED MODEL: frozen lives02/hp10/tm-frozen parks (s3 0A89,
  tgO 078B) are LE4F6 waits, NOT hangs. Hangs = 150-190w live
  treadmills only. Checkpoints are progressive (0087/078B/0A89).
- Room-0 death1 verdict (10 variants): STRUCTURAL. s-family +
  t27/t28/t29a-e all fail to save the life; zone tweaks move it
  +-300w max. t26 clean program is the optimum. Intro autopsy:
  barbarian kind17 spawns 8880, closes 120w, kills hp02@9000;
  swings whiff (t27 pulse), jump-dodge mistimed (t28 earlier).
  Intro is a TOLL (pay 1 life, continue hp10 in room 1).
- NEXT: farm lives01+ room-1 exits (27k blocks; consider 135k
  runs for more attempts). Then new-area mining on first touch.
## APU LIFT: event ring + stream proof (2026-12-01)
- runtime.h: ApuEv ring (256 x {a,v,c}) + WR hook logging every 4000-4017 write with cycle timestamp. Anchors byte-identical to frontend apu_vendor.py so a future ng vendor step is a no-op detect, not a second ring. engine_main boot zeroes apu_head. Ring lives outside ram/vram snaps: parity unaffected by construction.
- RD(4015)=0 stub KEPT: sole consumer is b3 8525 AND 10 (DMC-active test). Path audit: 06DF nonzero -> skip; else DMC idle -> L853A trigger (writes 4015=0F, song-pointer 4010/4012/4013, 4015=1F), DMC playing -> L8531 skip. Neither path touches RAM (APU regs + Y only), so stub is RAM-parity-safe. Trigger density (~1 per 21 frames) >> sample length (~3.7 frames at rate 0F), so HW would take the same trigger path almost always.
- Census (t20 90k walls, traps=0): 603230 events, maxframe 22 (no silent overflow; ring 256). Voices: full pulse1 (4000-4003), pulse2 (4004-4007), triangle (4008/400A/400B), noise (400C/400D/400E/400F). DMC drums: 4163 triggers, two samples - 4012=F0/4013=10 (addr FC00 len 257, x2875) + 4012=F4/4013=20 (addr FD00 len 513, x1288), rate always 0F, enable 4015=1F. Never written: 4017 (0x), 4011 (0x). 4015 values ever: 00 (init x1), 0F, 1F. Frontend contract: register stream suffices for pulse/tri/noise; DMC drums need PRG sample bytes at bank7 file offsets 0x3C00 (257B) + 0x3D00 (513B) + rate/len from the events.
- Proof: boot 1 evt (4015=00 init); start tape 222 evts/1507f (title BGM, maxframe 9); t20 12k slice determinism x2 PASS (104549 evts byte-identical); Redux-vs-base attract stream IDENTICAL; start parity vram_bad=0 traps=0, RAM diffs = known signature only (page 6 sound-scratch 88 + page 1 stack 60 + zp transients 31 at worst wall).
- Unlike FQ/JTS handoffs (silent, APU retrofitted in frontend), NG ships with sound capture + proof in-repo. No frontend/adapter/wasm work in this sub-session (handoff-ready).

## TAS A/B + full VRAM compare (2026-12-02, TASVideos 7355M damageless)
- Movie: fourli39/Rum Ninja Gaiden USA damageless (FCEUX .fm2 v3, 39437
  frames, ~10:56). Converted port0 RLDUTSBA -> raw NES pad bytes ->
  run-list tape tapes/ng_tas_damageless39k.tape (2770 runs, first input
  wall 7 Start). ROM work/roms-new/ng-usa.nes.
- Method (FQ bar): dense snaps every wall both sides (eng_dense_tas =
  combined_run.c with nmi_seen%30->%1; tracer -r SNAP 1), then
  tools/engine/parity_check.py (engine wall W <-> tracer frame W+1;
  PASS needs VRAM 0 everywhere).
- Engine: nmis=39437 wall=39448 traps=0 (full movie, zero traps).
  Tracer: 367149015 insns, nmis=39426, final PC=$817B/bank=3.
  compared=39426 walls.
- VERDICT (FQ-style segments):
  (a) fr2-6841 VRAM-BITWISE (6839 walls: boot/title/cinema/gameplay,
  weapon $81/$85 economy live, hp/lives/timer in lockstep).
  (b) fr6842 FIRST VRAM DIFF (45B, 2nd nametable): wall-latch $8C
  c0-vs-0c + scroll 2px (ca-vs-c8) two walls after the A+Right climb
  tap at wall 6840 ($81). Near-miss oscillation (vram back to 0 at
  fr6850), gap widens (30px by fr6870), different rooms by fr7500
  ($0303/$0313 diverge). HP/lives/timer stay identical through the
  break (not a death: position/latch drift avalanche, same family as
  the documented deterministic-chaos + FQ boxed-Fester drift).
  (c) Mid-game diverged (vram >1000 typical, ram 400-900).
  (d) fr~27500+: both sides in game-over LE4F6 park (static VRAM,
  vram=0 while parked; $63 frozen, scroll frozen).
  (e) TAS Start edge wall 29411 continues BOTH sides -> fr29500-39426
  GENUINE RE-SYNC (~10k walls, vram 0-2, hp10/lives02/timer $95->77
  near-identical to the final wall). A single TAS thus proves both
  bitwise play AND restart-recovery.
- Totals: vram_bad=29239/39426, ram_max=903 (@fr27089, diverged-zone
  checkpoint-respawn region). Pre-divergence ram<=332 (known
  sound-scratch/stack/OAM signature, same family as start/mash).
- Proof bulk (gitignored, work/tas-ng/): eng_full.bin (157M),
  tr_full.snp (157M), tr_full.edge, parity_full.log, ng-tas39k.tape.
  Dense engine binary eng_dense_tas (gitignored build/eng/).
- NEXT HUNT: wall-latch $8C climb physics at fr6842 (A+Right tap wall
  6840 -> latch c0-vs-0c). Repro: slice walls 6750-6900 to a short
  tape and bisect the latch decision (LE C34?/wall-slide reader?).

## More TAS runs + any percent A-B (2026-12-02)
- Survey NES NG1 movies: 7355M damageless fm2 DONE; 4751M eien86-Scumtron 10:50 any pct bk2, SAME ROM SHA1 as ours, converted; 4812M pacifist 11:16 bk2 same game NOT yet run.
- REJECTED wrong platform: 3438M Challenger is SMS port, 2889M warpless is PCE, 4823M aiqiyou is Game Gear.
- bk2 convert: NesHawk Input Log field order U D L R Start Select B A maps to raw bits 10 20 40 80 08 04 02 01, position-verified. tapes/ng_tas_any39k.tape, 39084 fr, 7650 runs, first input wall 6.
- BLOCKER, not a lift bug: unshifted any pct never starts on EITHER side (engine+tracer agree 6D=00 all 39k) AND Mesen agrees (full run first6D=-1). bk2 Starts at walls 6/14/19; ours eats 6+19, catches only 14, single Start means 0D attract forever. Mesen catches all three in 28 yet also never starts: boot poll phase differs per emulator, same family as FQ 7980 vblank phase. Damageless fm2 pattern 7/15/20 works on ours because FCEUX boot phase matches ours.
- Mesen damageless-2k also first6D=-1, eats wall 7+20, catches 15: same gate, both movies.
- SHIFT +1, ng_tas_any39k_p1.tape with Starts at 7/15/20: GAME STARTS, hp 10 lives 02, scroll advances, hp drops 10 to 08, damage taken. Engine+tracer VRAM-bitwise walls 1-2076, FIRST DIFF fr2077, 2-byte seed.
- fr2077 is a SECOND divergence family: pad path identical both sides, 28 01/01 edge 00 scroll b3/b3, new bytes in 064/065 ninpo/hp, 080+ OAM staging, 200+ OAM/actors during 1-wall Right/Right+B dither mash. Enemy/sprite-collision during B-mash, the damage coverage damageless lacks. Slice totals: compared 2993 vram_bad 924 ram_max 846.
- LATCH HUNT damageless fr6842 ROOT-CAUSED to pad debounce at fr6841 NMI, tracer -w 0028-002A watch: engine accepted the A+Right tap, 29 edge 81, LEC34 wall-jump, 8C C0. Tracer debounce rejected it, 28 restored to 2A value 02, 29 00. Sides sampled different tape walls at that NMI, cycle-phase under 1 wall at the 81 to 00 boundary. 8C is per-frame recomputed collision from 8F/8E/04/03, not carried latch. 020-02A/0F8-0FA/60F-621 diffs are same-frame fallout. NEXT: cycle audit frame 6840-6841 both sides.
- Proof bulk gitignored work/tas-ng: pads bins, parity logs, eng_full/tr_full damageless 157M each, eng_p1/tr_p1 shifted 3k slice, mesen json/cjs, w28.log tracer 28 watch. Unshifted any pct snaps deleted after verdict, logs kept.
- NEXT: full shifted-any run 39k; 4812M pacifist convert+run; cycle audit fr6840-6841; boot-phase alignment, first-NMI wall per platform.

## Full shifted-any pct 39k verdict (2026-12-02, p1 tape)
- Engine: nmis=39084 wall=39096 traps=0. Tracer: 373M insns nmis=39075.
  Parity: compared=39072 vram_bad=37003 ram_max=987(@fr29303) FAIL.
- VRAM-clean walls 2-2076 (2069 clean). FIRST DIFF fr2077 vram=2,
  then 3-47B through 2090s, never re-syncs (all 5k blocks 5000-39084
  fully bad, late vram 929-1506 typical). Unlike damageless (re-sync
  via game-over park + TAS continue), any pct stays diverged to end.
- Autopsy: fr2076 vram=0 but RAM already differs (hp 0f/0e, ninpo
  0f/14, 29 0c/00, scroll identical 0ab2). fr2077 pad identical
  (28 01/01), scroll identical 0ab3, hp/ninpo differ. fr2078 scroll
  parts 1px (0ab5 vs 0ab4). By fr2500 different rooms (scroll
  0000 vs 0afb, 6D 01 vs 00, timer 96 vs 72). fr5000+: areas/lives/
  weapons all differ (6D 02 vs 00 etc). Root: enemy/sprite-collision
  during Right/Right+B dither mash (tape b0/80 alternation at scroll
  0ab2) - 1 HP + lantern pickup difference avalanches. This is the
  damage/death coverage damageless lacks.
- Proof: parity_anyfull.log kept; full snaps deleted after verdict
  (space; unshifted precedent). 3k slice snaps kept (eng_p1/tr_p1).

## Pacifist 4812M convert + A-B (2026-12-02)
- Movie: 4812M pacifist 11:16 bk2, SAME ROM SHA1 as ours. Converted
  same map (U D L R Start Select B A -> 10 20 40 80 08 04 02 01),
  verified against any pct converter (reproduces ng_tas_any39k.tape
  byte-exact, diff 0). 40680 fr, 4631 runs. Tapes ng_tas_pac39k.tape
  (unshifted) + ng_tas_pac39k_p1.tape (shift +1, Starts 7/15/20).
- p1 3k slice: engine nmis=3000 wall=3007 traps=0 (gameplay, b7_LF104).
  Tracer nmis=2993. Parity compared=2993 vram_bad=1521 FAIL.
  VRAM-clean to fr1446, FIRST DIFF fr1447 vram=32, intermittent 1B
  diffs 1450-1459 (same 2nd family: hp 0f/0e, scroll 0725/071d),
  by fr2000 rooms differ (0a35 vs 07bb), fr2702 areas differ (6D 01
  vs 00). Same damage-coverage family as any pct, earlier (1447).
- p1 FULL: engine nmis=40680 wall=40690 traps=0. Tracer 375M insns
  nmis=40672. Parity compared=40670 vram_bad=39198 ram_max=1013
  (@fr8516) FAIL. Clean 1472 walls to fr1446, first diff fr1447,
  never re-syncs (all blocks 5000+ fully bad). Proof: parity_pacfull.log
  kept; full snaps deleted after verdict (space).

## Cycle audit fr6840-6841 damageless latch (2026-12-02, ROOT-CAUSED)
- Engine CYCAUDIT (custom cyc_dbg, damageless tape to 6850):
  fr6840 wall6841 cyc=203733882 pad=00 28=81 29=81 (accepted edge).
  Wall-to-wall ~30763 cyc. Tracer E819 polls cyc 203731515-906
  (~2367 earlier, same wall, intra-NMI offset).
- Debounce (bank7 F9CE-F9E0): first E819 poll -> 21, second E819
  poll -> A, CMP 21. Equal -> LF9E0 accept (edge calc). Differ ->
  28=2A restore, LF9E0 with A=2A (29=0, reject).
- wall_no is cycles-derived (cycles/CYCLES_PER_FRAME) and advances
  mid-NMI via sync_dots on every RD/WR. E819 reads live pad_sample
  (wall_no), so the two polls can straddle a tape boundary: first
  sees wall 6840 (81), second sees wall 6841 (00) -> mismatch ->
  restore 28=2A=02 reject (tracer). Engine advances the wall at a
  different intra-NMI point (both polls see 81 -> accept). <1 wall
  phase at the 81->00 boundary. Fix direction (maintainer call):
  sample pad once per NMI (frame_pad) or advance wall only at NMI
  boundaries. No lift change made; debug binary deleted after.

## Boot-phase alignment (2026-12-02)
- Ours first-polled NMI wall ~7: damageless fm2 Starts 7/15/20 work;
  any pct bk2 Starts 6/14/19 unshifted eats 6+19 (catches only 14)
  -> single Start = 0D attract forever; +1 shift (7/15/20) enters game.
- Mesen: any pct unshifted catches 6/14/19 in 28 yet first6D=-1
  (never starts); damageless-2k catches 7/15/20 yet first6D=-1.
  Boot poll phase differs per emulator (same family as FQ 7980
  vblank phase). Rule: shift bk2-derived tapes so Starts land on
  7/15/20 for our engine; Mesen needs its own alignment (not lifted).
- NEXT: maintainer decides lift pad-sampling fix; longer-term
  per-movie shift doc lives here.

## Pad-freeze fix (2026-12-02, IMPLEMENTED+VERIFIED)
- Root cause (cycle audit): wall_no is cycles-derived and advances mid-NMI via sync_dots on every RD/WR. The two E819 pad polls per NMI (F9CE-F9E0 debounce, first->21 second->A) could straddle a tape boundary: first sees wall 6840 (81), second sees wall 6841 (00) -> debounce mismatch on one side only (tracer rejected 28=2A, engine accepted 29=81). <1 wall phase at the 81->00 boundary.
- Fix (both sides, minimal): sample pad once per NMI. Engine tools/lift/runtime.h: added nmi_pad_frozen, latched at nmi_fire_now entry from pad_sample_fn(wall_no); RD/WR $4016 strobe paths use frozen value while in_nmi; background polled_pad refreshes (ppu_step scan-241, sync_dots wall-change) suppressed while in_nmi. Tracer tools/trace/ngtrace.c: added nmi_fr latched at NMI fire; per-instruction pad update uses nmi_fr instead of live cycles/CYCLES_PER_FRAME (snap frame numbers still use live cycles).
- Rebuilt both sides (tracer via its Makefile; engine via tools/lift/mkpilot.sh + dense variant). Smoke: boot 67 + start 1507 + testgame 6000 traps=0.
- Damageless full A/B WITH FIX: engine nmis=39437 wall=39448 traps=0; tracer 367M insns nmis=39426. Parity compared=39426, vram_bad=27369 (was 29239), ram_max=770. VRAM-bitwise clean prefix DOUBLED: walls 2-8707 (was 2-6841). Latch at fr6842 FIXED (both sides $8C=$c0; $28/$29 transient diffs only from wall-vs-frame+1 snap alignment, vram=0).
- Engine old-vs-new BIT-IDENTICAL through wall 8707 (fix is behavior-preserving on engine); tracer old-vs-new identical through fr6841 then diverges at 6842 (fix corrected tracer).
- Proof bulk (gitignored work/tas-ng/): eng_fixed.bin + tr_fixed.snp (157M each, dense every-wall), tr_fixed.edge (22M), parity_fixed.log, aut_fix/cmpfix/scan8708/dump07/vitals scripts, w28.log + w63.log. Fixed pair supersedes eng_full/tr_full pre-fix pair as current proof.

## Hunt #2: wall-8702 NMI stack +6 (IN PROGRESS)
- First diff fr8708 vram=10 (nametable $008A-$00CB + OAM page 2 exploding 0->93 + area/page-7 stirrings later). Pad path identical both sides ($28/$29/$2A/$21 02/02, 00/00), scroll 0093 identical.
- Vitals: both sides pit-died at fr8703 (hp->10, lives 02->01, pos frozen 0146/9c4b); engine timer $63 jumps 6f->96 at 8708 (LE409-tail auto-reload via E41F->E902); tracer same reload ~191 walls later (~8893-8899, $63->96, scroll->0793, $8C=$20, $0313=$70), then RE-SYNC ~8920+ (0700/0700, 8C 20/20).
- Mechanism nailed to one NMI: engine LE409TOP debug shows wall=8702 X=$BE S=0x23 -> wall=8703 X=03 S=0x29. X dropped BE->03 = 187 missed iterations. NMI entry/exit S instrumentation: wall-8702 NMI entered S=0x20 exited S=0x26 (+6 net; every other NMI 8698-8708 balanced). At entry main was inside F104 spin (loop-top S=0x23, push A + JSR retaddr = 3 -> 0x20 correct). So the NMI handler pulled 6 net on that one NMI; main then pulled garbage (X=04->DEX->03), skipping 186 LE409 wait iterations -> early E902 reload -> 191-wall lead over tracer.
- Bisection: S prints at handler sub-call entries all read 0x1D = balanced (F91A, LF94A/LF95A/LF95C/LF970/LF97B/LF98B, E819 entries 0x1B/0x1B correct JSR pushes, LF9E0). FA1D (pre-RTI, A=RD(0x2D) site) reads 0x23 -> RTI S+=3 gives 0x26. So the +6 accrues between LF9E0 entry and FA1D: F9E0 tail (verified no stack ops), five WR(0xFFFF) MMC1 serial writes (no stack), win_L8000 -> b3_entry_8000 subtree, FA00-FA1D (verified no stack ops). Bank-3 82xx code (8099/80D9/81CF/8161/8225/8243, incl 8237->8217 loop seen in tracer ty2 edges only at fr8702 vs 81DD->8225 at 8701 and 8388->text at 8703) read stack-clean (straight tailcalls). RD($2002) 6 sites (boot C040/C045, E7E7, F5A2/F5A7, F98B) all discard BIT result (no branch) -> no $2002 path divergence.
- Tracer ty1/ty5 census 8698-8706 shows routine NMI returns (FA20->F104/F106) and normal JSR sets; no BRK/stall. No duplicate snap walls in any binary (NMI storm ruled out).
- Still open: exact instruction(s) pulling 6 inside win_L8000 subtree or F9E0 tail. Prime suspects: a one-shot early-return path taken once (respawn/init one-shot at 8702) combined with caller-side S+=2 double-pull, or 3x unmatched PLA-equivalents. Next probe: win_L8000 entry/exit S (note: definition is plain static void win_L8000(void) with NO attribute - earlier probe missed it) + b3_entry_8000 subtree + F9E0-tail sites; then FA00-FA1D line by line and DMA/$4014 path.
- Fixed-run 5k histogram: 0-4999 fully clean; 5000-9999 1292 bad; 10000-24999 all bad; partial re-syncs 25000+ and 35000+; final walls vram=0.
- Debug hygiene: temporary NMIIN/NMIOUT prints reverted before commit (work/rt.bak was the clean-fix backup). Throwaway binaries/scripts (wdbg*, cyc_dbg, eng_dense, aut_*, vitals*, scan/dump, w28/w63) to be deleted before finishing; parity logs + HANDOFF evidence list kept.

## Old-vs-new verification + Hunt #2 RESOLVED (2026-12-02, no code change)
- cmpfix.py on dense pairs (deleted after, numbers kept here): engine old-vs-new ram=0 vram=0 at walls 100/1000/3000/5000/6840/6841/6842/6900/8000/8707 (fix behavior-preserving on engine). Tracer old-vs-new ram=0 vram=0 at fr 100/1000/3000/5000/6841, then fr6842 ram=128 vram=45, fr6900 ram=283 vram=140, fr8000 ram=584 vram=864 (fix corrected tracer at the latch). Pre-fix pair (eng_full/tr_full 157M each + tr_full.edge) deleted after verification; fixed pair (eng_fixed/tr_fixed 157M each + tr_fixed.edge 22M + parity_fixed.log) is the current proof.
- Hunt #2 bisection result: win_L8000-BEF/AFT S prints (range-guarded) isolate the +6 INSIDE win_L8000 at wall 8702 (BEF S=0x1B, callee exit 0x21 = +6; every other wall balanced). wb=3 + B3_ENTRY_8000-ENT at 8702 -> bank-3 NMI path. All-win call-site instrumentation (109 JSR BEF/AFT + 54 TAIL, wall==8702 guard) shows main-thread wins (8161/80F4, via E388/E526 + LE409) all balanced; the NMI path enters b3 (BEF-win_L8243 S=0x19, no AFT at 8702 because the wall advances mid-call, AFT lands at 8703 S=0x23). So the leak is inside the win_L8243 subtree (b3_L8044 -> win_L8243 -> b3_L8243 -> b3_L825A -> b3_L8266 -> b3_L82AC -> b3_entry_82B9 -> b3_L82CD -> JSR win_L837A at 0x82D6).
- Tracer edge ground truth (tr_fixed.edge, 2.8M recs: ty1=JSR ty2=JMP ty3=JMP-ind ty4=RTS-mismatch ty5=RTI-mismatch ty7=NMI): at fr8702 ZERO 0x82D6->0x837A JSRs and ZERO 0x8388 JMP-ind fires; at fr8703 (the same physical NMI: engine wall W <-> tracer fr W+1) EIGHT 0x82D6->0x837A with 0x8388 dispatches to 83cb x2 / 83e6 / 84c3 / 84d7 x3 / 8500 and ty4 unwind landings 83e6->82d9 x2 / 83fa->82d9 / 84d7->82d9 / 84f2->8071 x3. So BOTH sides unwind through the $00F6 sound-slot fan at this NMI (engine 3 unwinds -> +6 at wall 8702; tracer 4+ unwinds at fr8703) - the counts differ because the slot RAM state ($0606/$F3/$F4/$0600s/$F0s) already differs (ram~280 throughout, same known sound/slot-scheduling phase family as $0606/$031D).
- The unwind idiom itself is CORRECTLY modeled (no lift bug): b3_L82CD JSRs win_L837A (push-2/call/S+=2); win_L837A -> b3_entry_837A -> JMP ($00F6) -> target (e.g. b3_entry_84D7: LDA/AND/STA/XA/WRs then PLA/PLA/RTS at 84EF/84F0/84F1). HW RTS lands at 0x82D9 (tracer ty4 *->82d9 landings by the hundreds, same sites both variants since 11-30) and lift C control continues at 0x82D9; HW S after RTS = s+2 and lift S after S+=2 = s+2 (identical). Each unwinding slot adds a correct +2; 3 such slots = the observed +6 on BOTH sides (given their slot states). The VRAM divergence is therefore NOT a codegen bug but the known RAM-phase family avalanching: slot-phase RAM differs -> different unwind counts at the death/reload NMI -> LE409 loop X corrupted on the side that unwinds while main holds a live PHA (BE->03, 186 iterations skipped, early E902 reload, 191-wall lead, first VRAM diff fr8708). Same family as any%/pacifist 2nd divergences (enemy/sprite-collision during mash) and the FQ boxed-Fester drift: deterministic chaos from sub-wall phase, not emulation error.
- Verdict: Hunt #2 CLOSED with no code change (matches the 11-30 S-drift verdict: absolute S not comparable, unwind idiom exact). Cycle-exact slot timing would be needed to keep slots bit-identical for 39k walls - explicitly out of scope (same standing rule as $0606/$031D sound scheduling). Debug builds/scripts (wdbg3 + all-win instrumentation, wdbg/wdbg2, aut_/vitals_/scan/dump, w28/w63, rt.bak, build logs) deleted same session; session-home eng_snap.bin deleted. Storage: work/tas-ng 787M -> 408M, PROJ 892M, /data 8.1G avail.

## Frontend data-table + DMC round (2026-12-03, engine untouched)
- RE.md D1 corrected: bytes 0x358C-0x3591 (kinds 44-49) are 0xFF = UNUSED
  (those LC195 entries ARE the boxer action routines, never table-looked-up).
  Kinds 00-43 deal 01/02/03; bird kind 0x0B = 03 base / 01 redux.
  ngstats.js + editor + verify updated to match; old D1 line was imprecise.
- Frontend (device, uncommitted at write time): src/audio/apu.js DMC sample
  reader (setDmcMemory over fixed 16KB PRG bank $C000-$FFFF, HW-faithful
  restart-on-enable + loop wrap, dmcFetches/dmcNoMem audit), ApuStream
  passthrough, worklet dmc message retained across reset, player
  setDmcMemory + unlock flush, app pushDmcMemory at 5 reset/spawn sites.
  BM unaffected (never enables DMC); NG drums now render if enabled.
- Frontend NG damage editor: src/pack/ngstats.js (D1 model) + src/ui/ngeditor.js
  (50-row table, undo/redo, Save-as-pack single prg overlay, reset) + app.js
  wiring (getNGMod lazy, openEditorView 3-way, close/click-away/hide lists,
  fqEnhanceCtn id fix), games.js ng editor:true, index.html ngEditorCtn block.
- Verifies on device ALL-GREEN: verify-ng-dmc.mjs 12/12 (real-ROM drum peak
  0.307, exactly 257 fetches, FF delta 64->80, 00 delta 64->48, no-mem silent),
  verify-ngstats.mjs 14/14 (both ROMs: bird 3/1, 00-43 in 1-3, 44-49 FF,
  roundtrips), verify-ng-a.mjs ALL-GREEN (no regressions).
- make-www 0.6.0 + mk-page-zip OK (stage MANIFEST has ngstats/ngeditor hashes).
- Long engine first-touch runs, all traps=0, no new code surface: testgame boot
  67 + start 1507 + testgame 6000 (base AND redux), t17 70k, t20 base 90k,
  t30 base 90k + t30 redux 90k (ALLDONE). Engine t30 redux stays area 6D=00
  (never reaches room 1 the way the tracer did).
- Base-vs-Redux acceptance (current surface): testgame 6000 first diff wall 930
  (dense-equivalent of w966), 169/200 snap walls differ, stack-page-led; tweak
  sites fire on hits. Banks 0-2 data-only from everything the engine touches.
- Workspace mirror synced byte-exact (src/bm + root ngEditorCtn); live preview
  verified (4 games, NG panel switching, v0.6.0 status, zero errors).
- STALE COPY NOTE: shell copy still says editor covers BM/FQ/JTS (now BM/FQ/JTS/NG).
  Fix on device with the commit below or next round.
- NEXT: (1) this round commit+push; (2) slot-region first-divergence compare on
  eng_fixed/tr_fixed (Hunt #2 follow-up: concrete fix or sensitivity proof);
  (3) t18 100k first-touch; (4) Mesen NG cross-check; (5) engine room-1 exit
  still blocked on a faster room-0 program.

## Hunt #2 quantitative appendix (2026-12-03, slotcmp.py + slotseries.py + slotwin.py)
- Slot-region first-divergence over the fixed pair (39426 compared walls):
  ram fr2, zp_F0 fr3, zp_F3 fr3, slot_$0600 fr9, zp_F6 fr19, zp_$28 fr250,
  zp_$63 fr8708, OAM fr8708, b_$031D fr8724, zp_$8C fr8733, VRAM fr8708.
  Histogram: nearly EVERY wall has slot-or-vram diffs from wall 0.
- Census: fully slot-clean (slot_$0600 + zp_F0 + zp_F6 + zp_F3 all zero-diff)
  walls = 3 of 39426. $F6 differs on 16697 walls, OAM on 20745.
  Engine $F3 pins at $10 while tracer cycles (engF3=10/trF3=10 x21171 but
  trF3 in 01/02/04/03/11/... for the rest) = eternal 1-step phase offset.
- Boot: fr2 bit-identical, fr3 diverges ($F0/$F3 mid-transition) -> the two
  sides sample the free-running sound engine at different sub-wall phases
  from the first walls. Yet VRAM stays clean walls 2-8707.
- At first vram-bad fr8708 (engine wall 8707): among gameplay key bytes ONLY
  $63 differs (eng 96 = early LE409-tail reload vs tr 6F) + eternal $F3
  10-vs-11. $8C/$031D/$0606/$28/$29 identical. RAM diffs = 425 total but 93
  are OAM page-2 explosion sprites (EFFECT of one-sided reload) and zp diffs
  are all sound/slot/temp ($1F/$22/$2B/$2D-$2F/$3B/$5C/$63/$BF/$F2/$F3/$FB/$FC).
  Slot $0600: 6 bytes. VRAM: 10 bytes ($008A-$00CB nametable).
- Window 8690-8720 shows the two sound machines in completely different
  states through the whole death sequence ($F4 01 vs A1/86, $0606 F4 vs E9)
  while gameplay agrees until the reload timer fires; by fr8705 both settle
  ($F4=01/01, $F6=00/00, $F7=05/05); fr8708 engine $63 jumps 6F->96 early.
- Conclusion (sensitivity proof, observational): (a) slot phase NEVER agrees
  (3/39426) yet visible state is bit-clean for 8707 walls -> robust to phase;
  (b) three TAS families diverge at different walls (8708/2077/1447) with the
  identical signature -> the avalanche point is where gameplay (death/reload
  NMI with live main-thread stack) samples the phase, not a codegen error;
  (c) the +6 unwind idiom is verified exact (HW S semantics + tracer edges).
  No codegen fix exists at wall granularity; bit-identical slots need
  cycle-exact lockstep (same standing rule as $0606/$031D scheduling).
  Hunt #2 stays CLOSED (RESOLVED-CHARACTERIZED).
- Scripts: work/tas-ng/slotcmp.py, slotseries.py (log in slotseries.log),
  slotwin.py, engstat.py, engstat2.py. Proof pair + parity_fixed.log unchanged.

## t18 100k first-touch (2026-12-03)
- testgame18.tape x 100000 NMIs: wall=100014 traps=0, zero TRAP lines, game
  alive (rec0 vs rec1000: RAM 1049 + VRAM 2019 diffs), area 6D=00 in all 3333
  snaps (never exits room 0 on testgame tapes). Snap: work/tas-ng/eng_t18.bin.
  No new code surface; banks 0-2 still data-only. Stage-2 mining still
  blocked on an engine room-1 exit (needs faster room-0 program / tool-assisted
  survival). t20 base 90k + t30 base/redux 90k (prior) stand.

## Raster + sprite0 + musttail appendix (2026-12-03, uncommitted at time of writing)

- musttail stack fix (lift.py, 10 noreturn sites): wasm return_calls
  534->1216; ng-bracket/ng-skip 9000 trap-free; boot67/start1507/
  testgame6000 base+redux traps=0; base-vs-Redux first diff still wall
  930 (169/200 differ, stack-led phenomenon preserved). Banks 3-7
  regenerated (addrmap 1145/1145). Native eng run rebuilt from same
  runtime.h (clean rebuild 07:24 verified byte-fresh).
- PPU raster: per-frame census ($2000x3, $2001x1, $2005x4, MMCx12 on the
  skip tape) -> render-owned event ring (wall,scan)-tagged in runtime.h,
  replay in ng_api.c replay_ppu(): rows see base + events with scan<y;
  older-wall -> all rows, same-wall -> rows below scan, future-wall ->
  skip; vblank-setup (scan 241+) never touches visible rows. Ring
  steady-state 12 events/frame, ovf=0; renders==frames exactly.
- ORANGE-BAND root cause: $2002 sprite0-hit shim fired at fixed
  SPRITE0_CYCLE=12000 (scan ~104) but the stage 1-1 status-bar split is
  at scan ~53-55 (black gap rows 48-55, city from 56). Game spun on
  bit6 until the fake hit, splitting 50 rows late -> rows 56-103 showed
  HUD nametable (orange text tiles). Fix: SPRITE0_CYCLE 12000->6200
  (poll at scan ~53, split writes at s53-55). Verified vs Mesen
  (same skip inputs): HUD rows 0-55 identical; playfield shifted exactly
  8 rows (1 tile) = scroll/camera timing difference (jump-phase), not
  rendering: Mesen-row-y vs ours-row-y+8 avg pixel diff 70 vs 199
  unshifted. Score/TIMER/P match at f=3100 (000000/130/P-02 both);
  at f=8999 states diverge slightly (ours 000000/090/P-01 vs Mesen
  000400/113/P-00) = engine-vs-HW timing, same family as wall-930.
- Leftover paradox (open): steady-state ~12 WR/frame ~= 12 pushes, but
  two sampled frames (evprobe2 f=3100/8999, K=5000 tape) showed ~260 WR
  with only 12 ring pushes, ovf=0. Sampling-tape difference explains
  part (K=5000 vs K=9000 tapes diverge after f=5000; f=3100 sits in a
  stage-load PPU spike) but spike-frame 260->12 accounting is still
  unexplained. Static analysis exhausted (single WR def, single
  guard, no double render, vendor runtime.h byte-fresh, clean rebuild).
  Fine-sampling f=3050..3150 (evprobe3 every 500) is the next probe.
- Proper fix (future): real sprite0-hit emulation (OAM0 + BG overlap)
  instead of the fixed SPRITE0_CYCLE; current value is tuned for
  stage 1-1 (gap rows 48-55). Other stages/cinemas may need their own
  timing; boot/title/cinema verified trap-free with 6200 (bracket 9000,
  careful 12000, verifies ALL-GREEN).
- Mesen ground truth: work/tas-ng/mesen-stage-{3100,5000,7000,8999}.rgba
  + mesen-ng-stage.cjs (same skip inputs). mesen2 (damageless TAS pads)
  still cinemas, not useful for gameplay.

## Spike-frame paradox CLOSED (2026-12-03, exhaustive measurement)

- The "260-292 WRs vs 12 ring pushes" numbers from the raster era do NOT
  reproduce on the current build. tools/ng-evmax.mjs (committed) tracks
  per-frame ring head / overflow / total-growth over the full K=9000 skip
  tape: maxLast=25 at f=844, maxOvf=0, maxGrow=25, total=103721 over
  renders=9000 (~11.5/frame incl. boot/cinema), steady-state 11-14,
  196 frames with last 17-25 (boot f=4, START taps, cinema f~844-863).
  Ring (256 entries) has 10x headroom; ovf=0 everywhere; dbg counters
  (w2000/w2001/w2005/mmc) reconcile exactly with ring contents
  (mmc commits for PRG-bank reg 3 don't push, hence mmc count > pushes).
  Earlier numbers were an artifact of pre-raster2/3 ring semantics.
- tools/ng-oamdump.mjs (committed): OAM0 across boot/title/cinema/stage.
  Stage 1-1: oy=0x26 tile=0x00 attr=0x20 ox=0xA0 (8x16 per r2000=0xD6),
  i.e. sprite rows 39-54. Boot: oy=0x0F; title: oy=0x80.

## Sprite0 dynamic experiment TRIED AND REVERTED (2026-12-03)

- Tried hit cycle derived from OAM0 y: hit=((oy+2)*341)/3 with fallback
  to SPRITE0_CYCLE when oy>=0xEF. Stage split moved s53-55 -> s39 and ate
  the bottom HUD text rows (rows 40-54 showed playfield; verified by row
  profile + frame view). Reverted to fixed SPRITE0_CYCLE=6200; rebuilt
  ng.wasm is byte-identical to the mirrored 1ec7c76c build (no re-mirror).
- Lesson: the real HW hit must come from pixel overlap later than the
  oy-derived scan (sprite tile transparency / BG transparency in the gap
  rows), i.e. an oy-only model fires early. Pixel-accurate overlap (OAM0
  pixels vs opaque BG per row) remains future work; per-stage tuned
  constants are the pragmatic path (current 6200 = stage-1-1 gap 48-55).
- OAM0 is never hidden (oy>=0xEF) in any sampled spinning scene, so the
  fallback never triggered; boot/title/cinema stayed trap-free throughout.

## PC-logged census milestone (2026-12-03)

- Method: runtime.h RD() now records bankhist[8][16K] + first-PC (exec-bank
  tracked via swbank_idx/nmi_pc) + 4096-entry MMC commit ring with PC
  (scratch/census_patch.py + ring4k_patch.py; tools/ng-census{,2,3}.mjs).
  THROWAWAY instrumentation: device build/ng.wasm is instrumented (hash differs
  from mirrored 1ec7...); REVERT via git checkout before any re-mirror.
- K=4500 skip run results (first-PCs, entry-below via addrmap):
  - D3 sprite ptr tables bank2 +0400/+0500: NMI b7_LF0B7 + main b7_LDC8A
    (Y=state<<1 / kind<<1 -> zp$30-33). Entries -> data blocks
    +0B38/+0B52/+0B62 (n=2200/216/201); bytes cycle F786/F7A7/F7D3.
  - D4 room tables bank2 +0000/+0200: sole consumer b7_entry_F10F
    (zp$17/18 cursor, 2B pool-ptr entries -> zp$30-33; slot $0440 bits to
    $34/$35; pool bytes via $30+Y). +000A (n=645) hottest entry.
  - D5 bank0 +3305-331D: b7_LE07B (n=856) + b7_LE15A (n=432). +3400 dual-use
    (LDE9E defense + LF0F3 pointers). D7 +2430-2493: b7_LF603.
  - D6 bank1: F568 walker (+0000-00E0) vs LF53E (+2000/3000/3400 blocks).
    Bank5 3-byte rotation entry_8025/L805D/L8067 (+0B97-10AC).
  - Bank2 area: LE625 (+0600/+08E0, n=1069) + LF62D followers; LE254
    (+0634/+0AE5); LD9EB (+06CE/+0B10); D8D5 (+1B48, n=1648); LE595 sweep
    (+1D7A+, n=750). Bank3 L8071 table walk (+05DF-06CC); bank5 hot loop
    +03E2/+03E3 (n=1924/2836).
  - MMC per-frame dance: F947/F9AA/F9BF/F9F8 (NMI) + FA10 (PRG) +
    F5BE/F5D3 (CHR1/CHR0, flicker pair) + C03A xN (main PRG) + D8E5 (PRG).
- Full log: frontend/build/census3.log (device only, gitignored).
- Open: D4 record field split (pool bytes vs spawn scrolls); D9 flicker
  owner (value dist per writer PC); LE625/LE595/LE07B/F568 bodies.

## Hunt #2 interventional sensitivity proof (2026-12-03, sens3/sens4/sens5.mjs in frontend/build, gitignored)
- Question: does a 1-frame input perturbation avalanche (same signature as
  fr8708) or stay bounded? Tape A: START taps 300-3000, RIGHT hold from 3200,
  A/B-volleys 3400+. Tape B: identical but post-3200 schedule shifted +1 wall.
  Instrumented ng.wasm (d869aa76), base ROM, traps=0 on all runs.
- Controls: A1 vs A2 (same shift) wall-identical over the full range
  (determinism proven); missing/double-NMI wall pattern deterministic.
- Label correction: host_frame/ng_frame_no counts NMIs, NOT walls. 37
  NMI-less + 30 double-NMI walls by 3407 (pattern stable to 8907);
  ng_frame_no lags ng_wall_get() by a CONSTANT 7 from boot (boot-storm
  NMI-less walls). The earlier host-indexed compare showed a spurious "-7
  early" divergence (host 3193 = wall 3200). All numbers below are
  wall-labeled via the existing ng_wall_get export (first NMI state per
  wall; dups deterministic). Note for the appendix above: engine "wall W"
  labels there are NMI counts, i.e. true wall ~W+7; E1 eng-W vs tracer-W+1
  alignment is unaffected in practice (the 8700-wall VRAM-clean window
  proves the match empirically; only absolute wall numbers shift by the
  constant boot lag).
- Result: first A-vs-B diff EXACTLY at wall 3201 (5 bytes
  $20/$21/$28/$29/$2A 01->00 = input-held state from the RIGHT edge at
  tape[3200]); wall 3200 clean. diffBytes 35/29/40/49/63 over 3202-3206,
  crosses 100 at wall 3210, then STABLE 110-127 for 5500+ walls
  (3210-8789); PPU OAM (via ng_oam_ptr, the real oam[] not RAM shadows)
  differs throughout (sprite positions ~1 frame apart, as expected); $63
  identical both runs (80/80 at edge, 7f/7f later); $F3 identical (10/10).
  At ~8801 diffBytes drops 116->37 with OAM reconverging (section transition
  resets positions). No $63 early-reload, no OAM explosion, no slot-phase
  flip anywhere: the perturbation NEVER avalanches over 5700 walls.
- Shifted-lockstep check B[w] vs A[w-1]: no match at any wall (the offset is
  a live gameplay difference, not a clean 1-wall delay), and same-wall diffs
  persist; but magnitude stays bounded (~120B of 2048: positions, scroll,
  shadow-OAM) rather than growing.
- Conclusion: the engine is deterministic and stable under 1-frame input
  shifts (bounded parallel offset, no chaos). The Hunt #2 engine-vs-tracer
  divergence is therefore NOT input-phase sensitivity; it remains the
  documented cross-emulator semantic (free-running sound/slot phase $F3 +
  death/reload NMI sampling). Standing rule holds: no wall-level codegen
  fix exists; cycle-exact lockstep out of scope. Pad-freeze stays the
  template if bit-lockstep is ever required.

## ROOM-1 EXIT, ENTRY-PHASE LOTTERY + POST-ARRIVAL TOUCH (2026-12-03, device sess-20261116-175343-0303)

- Regression mystery SOLVED: not an engine regression. Entry-Start shift of
  +-2 walls completely changes the run (life-3 peaks 0188 vs 048a vs 0B00
  across phases). Committed t30's 1-wall entry taps (200/201+400/401) vs
  t26's 25-wall holds (200-224/400-424) are a phase lottery: tgR's lost
  uncommitted tape simply held a luckier ticket. Era rebuilds + native/warm
  double-compiler agreement (both fail on t30, both exit on lucky phases)
  corroborate: same program, same outcome; phase + touch explain everything.
- Exit needs a TOUCH, not just scroll 0B00: bare arrivals mill ~240 walls
  (300:81/303:18 signature) then die. Up-hold 100w at the 0B00 walk exits
  (testgame42: 6D 00->01 @fr12216, return 12516; testgame75: exit @7836 on
  g17 phase), or B-tap every 60w from arrival for ~1500-2000w (testgame41:
  6D 00->01 @fr12486; testgame74: exit @8166; testgame83 on h21: TRANS
  (9906, 0->1, hp01, lv01), return (10176, 1->0, hp16, lv00) = intro death
  -> room-0 checkpoint respawn, NOT room-1).
- Only knobs: entry phase (lottery) + post-arrival walk tricks. Approach
  walls 0..arrival is UNTOUCHABLE: any sustained mod (B-pulse >=1/60w in
  approach, Up-holds/taps, stops, retreats >~100w, single-purpose windows)
  avalanches and kills the exit; single 2-wall micro-taps ABSORB with zero
  effect (trajectory identical, swing whiffs). Up is SAFE only at the 0B00
  walk (no ladders there); Up in approach grabs walls and kills (V67/V71).
  Grounded B-swings in approach/latch zones whiff (V73).
- Verified exit-phase bases (native eng_run, run dirs tools/lift/build/eng/runs):
  sweep_e-2 (entry -2, L0 0B00@12006; V41/V42 exits on it), sweep_f1 (d=+1,
  life-2 deep 0aab@8226; V-group swf1), sweep_g17 (d=+17, DOUBLE lives01+
  arrival L1=0b01@7626; V74/V75 exits on it), sweep_h21 (d=+21, BEST: DOUBLE
  lives01+ arrival L1=0b00@9366 L0=0b00@9636; V83 exits on it).
  Screening: batches d=-12..+12 (exit phase d=-2), odd/wide deltas
  (L2 best 0aab d=+1=swf1, 09ed d=+16), near-leaders +4..+18/-14/-15
  (DOUBLE d=+17=swg17), +-21..+-30 (DOUBLE d=+21=swh21). sw2m L2=0b00@12276
  arrival-without-touch noted but tape provenance unknown (no TRANS); ignore.
- Room-1 census (snaps every 30w, V41/V42 90k runs): entry 6D=01/6E=01,
  scroll ->0000/0001, timer refill 96, song F0=67 (SAME as room-0, stage-1-1
  area song), $420/$438=00, $0300:81/$0303:18, intro cinema ~120w (frozen
  OAM/actors/timer), control ~120-180w post-entry, intro killer ~150-900w
  later depending on behavior/phase. Scroll stuck at 0000/0001 (blocked at
  spawn). Intro death (hp ff, 8B=40): with lives left, respawn at ROOM-0
  checkpoint (6D=00, full hp, lives-1), NOT room-1. So deep room-1 needs
  lives01+ AND surviving the intro without dying (or reaching a room-1 ckpt).
- Room-1 survival (hp01, last life or lives01): turtle/retreat ~630-900w
  (V45/46/48/54/78/79/81 die ~8716-8796 entry+~900, or 13386 in V54's
  phase); attack-advance worse (~180-270w); full jumps worse; leftward
  swings fail; 3 grounded B-swings fail; jump-dodge fails. L2-best 0aab wall:
  8C=10/80 latch at 0a88 ~60w then death 8226 = MELEE with humanoid
  (boxer?) at 2px range (overlapping player/enemy OAM clusters); Up-hold
  grabs wall earlier and dies ON it; grounded swings whiff.
- OAM forensics recipe (works): player = 16x32 tile-34/3c cluster (X tracks
  inputs; found via L-vs-R OAM diff); approach-window OAM diff identifies
  the hunter converging on player X (V79 window snaps 265->290, method only).
- Renderer (device ~/render1.py, PIL): nametable + red sprites + green
  scroll line from eng_snap.bin (CHR-bank mapping uncertain, two variants
  rendered, glyphs soupy but sprites clear). Transfer path: __tdBox.read
  in-page -> data-URL return -> resultPath -> read_image. Room-1 spawn
  renders (workspace scratch/shots/r1spawn.png, r1spawn_b.png): player left
  + LARGE enemy right.
- Mesen ground truth BLOCKED: Mesen never starts NG (first6D=-1 on
  damageless/any%/t30: boot-phase gate; needs +1-shift research like
  ng_tas_any39k_p1). t30mesen.cjs exists on device.
- Tapes committed here: sweep_e-2, sweep_f1, sweep_g17, sweep_h21 (exit-phase
  bases); testgame41 (V41 B/60 exit + attack-advance mining), testgame42
  (V42 Up-hold exit), testgame48 (V48 jump-back 690w survival), testgame54
  (V54 attack-advance 900w survival), testgame74/75 (g17 lives01+ exits),
  testgame76/77/78/79/80/81 (lives01+ intro variants/survival), testgame82
  (h21 base arrival), testgame83 (h21 lives01+ exit). Screening tapes
  (sweep_e*/f*/g*/h*, tap*, jump*, testgame32/33/35-40/43-47/49-73) stay
  untracked; run dirs under tools/lift/build/eng/runs stay gitignored.
- Doctrine going forward: (1) never touch approach; (2) farm entry phases
  near +17/+21 (+-1,+-2 backups); (3) walk-trick coverage at later walls for
  post-respawn re-exit; (4) ID room-1 intro hunter via OAM + fix CHR bank in
  renderer to see the blockage (climb vs jump-out vs door-enter).

## ROOM-1 FULL VERDICTS + STATIC SONG/AREA MINING (2026-12-03, device sess-20261116-175343-0303)

### Room-1 combat verdicts (all on g17 base, entry 7836 + Up 7600-7700 exit trick)
- V85 stand-slash (0x02/25w), V86 jump-slash (0x03/50w), V88 dense slash
  (0x02/0x00 alternate = 50 percent duty over whole 8600-8800 overlap
  window): death at IDENTICAL wall 8766 every time (hp01->ff, 8B=40,
  8C=04). Slashes visibly extend (render r270left.png: sword out to the
  right) but never damage the bruiser. Sword does not damage it (or HP
  vastly exceeds landed hits); duty/position variations change nothing.
- V87 jump-over + run right: death EARLIER at 8106 (jumped into it
  mid-screen). V89/V90 timed jump-over (jump 8660/8620 then full RIGHT):
  deaths 8736/8706 = same wall as baseline. Cannot clear it by jumping.
- V91 climb (hold Up 7950-8500): 8C=10 latched (cling, Y stays 177 =
  ground, no ladder), death EARLIER 8616. No ladder at spawn; Up=cling,
  exposed. Climb hypothesis DEAD for this spot.
- V92 subweapon (Up+B 0x12/50w 8000-8700): death 8766 identical; actor
  slots 0x400-0x500 byte-identical vs V79, C9=00/64=20 unchanged.
  No subweapon held at entry (C9=00), Up+B is a no-op. Subweapon path
  needs a collected weapon first (none on this route).
- OAM hunter census (V85): player 4-sprite 16x32 cluster (tiles
  02/06/0a/0c/10/34/36/3c/3e) fixed X~16-34 ground Y~177/193; enemy
  sprites (tiles a8-e6 family) converge from X~206 (7986) to contact
  X~44 (8706, ~2px gap) then kill at 8736. 8C=04 death-tumble (player Y
  156/172 airborne). Scroll never exceeds 0001: player never advances
  (turtle at left edge); exit requires passing/killing bruiser first.
- Approach HP census (V79/V83): 15-hit bleed 16->01 over ~7000w (mostly
  1HP, two 2HP hits near sc 0246/035c); exiting life always hp01. Base
  tape already saturates slashes (0x82 pulses) yet still bleeds = hits
  are positional (behind/above/gaps), not fixable by more slashing.
  Micro-taps absorb (zero trajectory effect) so cannot save HP either.
- V84 re-exit chain (h21 + Up/B tricks extended to 25k walls): single
  exit/return (9906/10176), NO second exit (L0 max 08f2). lv-transition
  census proves mechanism: lv 00->02 + full HP at fr14736 = GAME OVER
  then tape later inputs START A NEW GAME (fresh lv2 run to 08e3),
  not a 1-up/chain. Checkpoint-respawn trajectory is phase-mismatched
  to the trick; re-exit needs re-swept trick offsets relative to the
  return wall (untried, parked: room-1 itself is the wall).
- ROOM-1 STATUS: BLOCKED. Bruiser unkillable with sword, undodgeable,
  unclimbable, no subweapon; hp02+ entry unreachable (approach
  saturated). Remaining ideas (untried, low odds): go-LEFT edge check,
  Up+B with a collected weapon (needs route change = phase break),
  2HP-hit dodge via reroute (breaks phase). Room-1 ENTRY census stands
  mined (6D/6E/timer/song/420/438/300/303/313, cinema ~120w,
  control +120-180w).

### Static area/song mining (no gameplay needed)
- AREA VECTOR TABLE (ROM bank7, CPU $F087: X=(area&$0F)<<1,
  $17=[$F087+X], $18=[$F088+X], consumer b7_LEBD8): 16 areas, 5 unique
  init vectors: EC7B x8 (areas 0,3,7,11,12,13,14,15), ED0D x3 (1,5,9),
  EDB1 x3 (2,6,10), EE55 (area 4), EE99 (area 8 = boss: C9-weapon
  dispatch + $AC/$AD setup).
- AREA->SONG: stage-1 inits all LDA #$35 : STA $0600 (song request $35;
  EC7B also $1A branch). $0600 = request port (6 slots, engine X=5..0).
- REQUEST PLAYER b3_L8243 (via L8044 JSR $4680 trampoline): consumes
  [$0600+X]=0, Y=(req-1)*2, F0=[$877D+Y], F1=[$877E+Y]. Full request
  table dumped (ROM bank3 file-off 51085, req $01-$40+; e.g. $35->40/BB
  = song data at CPU BB40/bank3). Observed runtime F0=67/F1=06 (no
  6706 pair in ANY PRG bank) = RAM playback pointer (song copied to
  RAM; copy routine unidentified, JSR EEE7 in ED0D tail is a candidate).
- Renders: bank-8 CHR decodes room-1 street (r261b8/r270left.png verify
  player-left + bruiser-right + sword pose); nametables live in snap
  block2 (VRAM), NOT cpu-ram block (earlier soup renders used wrong
  block); render2.py/render3.py/chrsheet.py on device session-home.

### Tapes committed here
testgame84 (h21 re-exit attempt 25k), testgame85/86 (slash duties),
testgame87/88 (jump-over, dense slash), testgame89/90 (timed jump-over),
testgame91 (climb), testgame92 (subweapon), sweep_i15/16/18/19/20/22/23
(backup phases near +17/+21: NO lives01 arrivals; g17/h21 stand alone).
Runs dir pruned 313M->70M (kept v41/41m/42/42m/48/54/74-92, t26a, tgr).

## 2026-12-03 - wasm-vs-native parity CLOSED (FQ verify-fq-a pattern, ALL-GREEN)
- Harness frontend/tools/verify-ng-parity.mjs (committed 75beef9): boot determinism x2,
  ng_start.tape 660f trap-free, native rebuilt from live TU (mkpilot recipe) in scratch,
  4160B snaps aligned by NMI ordinal, bar vram 0 + ram 0, video PNG. ALL-GREEN.
- Fix (committed f54d206): native dump_snap wrote live post-NMI ram; wasm ng_snap dumps
  presnap2 (wall-start). Now both dump presnap2 (same harness point, FQ convention).
- Alignment MUST be by NMI ordinal, not trailer wall no: boot walls 5-6 fire no NMI on
  native (PPU-setup window, NMI disabled per game intent) while wasm fires spuriously,
  offsetting all wall labels by 2 permanently (states otherwise in lockstep, proven by
  presnap2-hash chains). FR-aligned compare showed phantom 4-6B audio/counter diffs.
- OPEN (correctness vs HW): adjudicate boot-window NMI gating on accurate core (Mesen leg).

## 2026-12-03 - boot NMI gating ADJUDICATED vs Mesen HW truth (no code change)
- HW truth (Mesen accurate core, ng-bootnmi.mjs, per-frame fnv+changed-count,
  _mesen_ram/_mesen_ramsize=2048): NMI-heartbeat bytes BF/301/306/347/394 advance
  EVERY frame 3..260+ through boot AND the START transition. No skips: HW fires
  one NMI per vblank, including the PPU-setup window.
- Native (work/ng-bootadj/ scratch TU with every-NMI dump; repos untouched):
  ng_start window = 660 NMIs over 664 walls, ZERO dupes, skips exactly
  [NMI#5: walls 5-6] + [NMI#202: walls 204-205] (eng_snap_gcc.bin and
  eng_snap_clang.bin identical footers; gcc-O0 vs clang-O1 agree, x86 codegen
  ruled out). reg2000 uniq {b0,b1} all window: gating is NOT $2000.7-clear,
  it is the lift vblank-edge/poll race in runtime.h (no dot-exact suppression).
- Wasm (shipped ng.wasm -O1 AND rebuilt build/ng-O0.wasm): IDENTICAL maps,
  660 rows over walls 1..664, 12 skip-walls {2,5,6,7,20,33,46,59,201,204,205,206}
  + 8 no-op duplicate-NMI walls (e.g. 3, 8); trap-free. Target/glue-level
  difference, NOT optimization (ng-wallmap.mjs vs ng-wallmap0.mjs same output).
- CORRECTION to the parity section above: there are no effective spurious NMIs.
  RAM is BIT-EXACT by NMI ordinal in every comparison (wasm==native K=40 boot
  and K=600 parity); extra/dupe handler runs are RAM-no-ops. Different
  no-op/dupe/skip placement only; benign for state parity and gameplay/video;
  impact if any is APU-timing only.
- Long skip run (native, skip9000.tape, 9000 NMIs, eng_snap.bin): walls 1..9006
  spanned (6 skip-walls: 5-6, 304-305, 604, 850), 0 dupes. Events (0-indexed
  nmi): lives 0->2 @nmi844/wall851 (play starts), 2->1 @nmi4748/wall4755
  (death #1), timer refill 104->150 @nmi5222/wall5229; score $60 NEVER moves.
- 8999 divergence (mesen-skip-ram-{3100,5000,7000,8999}.bin + wasm/native trajs):
  Mesen $60=[00,00,02,04] (score 0/0/200/400), $63 timer=[130,149,145,113],
  $76 lives=[02,01,00,00], 6D=00 at all four dumps (screen-1 entered ~f5180
  @scroll 0x114, lost again -> P-00 by 8999). Lifts: score 0 throughout, stuck
  P-01. Death #1 coincides within ~10f on all three engines (Mesen 2->1
  ~f4751-4760 @scroll 0x392; wasm ~f4741-4750 @0x35c; native nmi4748/w4755).
  Divergence opens in POST-RESPAWN COMBAT (Mesen kills + dies again; lifts
  kill nothing, wasm never dies again), not boot/movement/phase. Hypothesis
  (UNPROVEN): lift NMI skip/dupe pattern desyncs enemy updates (D3: NMI
  b7_LF0B7 touches sprite tables); inputs-by-index identical (tape
  piecewise-constant, shifts do not change consumed pads).
- NEXT: actor-RAM forensics on death #1 (OAM/$0440 killer ID+positions) +
  Mesen first-kill window (score 0->200) vs lifts at same ordinals; then rule
  emulation bug (damage/AI timing) vs accept-and-document chaos.
- Side-finding (NOTED, not chased): lift NESPAL is FCEUX-style, Mesen default
  differs (grey-blue vs orange bricks, purple vs pink HUD; white text matches
  -> emphasis likely off). Cosmetic, all-4-games blast radius, needs user call.
- 8-row vertical playfield offset at 3100 (Mesen row-y vs ours y+8) stands as
  the separate scroll/camera-timing item.

## 2026-12-03 - 8999 divergence CLOSED: NMI S-drift corrupts LE409 death-cinema loop (mechanism + causal proof)
- Respawn path: LE3E8 (lives--, HP=$10, $0600=$23 jingle, $83=$14) -> LSR $64 -> X=$BE(190) -> LE409 -> F8F0 -> EAC1 (timer=[$AFB0+X]) -> E902. LE409 = 190 iters of (PHA; LF104 [$1F.7 NMI-sync]; LF5A2 [sprite-0 clear+set]; EB64 [sound]; PLA; DEX; BNE).
- Instrumented native TU (dbg.c): LE409-ENTRY wall=4755 X=BE S=BB correct; EAC1-REFILL wall=5229 le409iters=473 (not 190). NMI-S-DRIFT in window: w=4756 S B8->BE (+6), w=4937 BE->C2 (+4), w=4973 C2->C6 (+4), all at b7_LF104. Wall<->nmi offset 7 maps these EXACTLY onto the 3 ff-reloads (nmi4749/4930/4966; 1+181+36+255=473). Input-gating ruled out (START/A/B mash: refill unmoved).
- Chain: sound-slot phase differs lift-vs-HW (known family) -> NMI $00F6-fan unwinds different slot counts -> net S drift (+6/+4/+4), neutral on HW -> LE409 PHA/PLA pulls wrong X (BE->FF x3) -> 473 vs 190 iters -> cinema 474w vs 191f -> +283 extra NMI ticks (RNG/slots) -> post-respawn spawns differ -> combat divergence (Mesen kills/scores/dies again; lifts sterile). S=BB->C6 across cinema; $2D/$2E mirror main A/X at NMI time (F91A stores); Y=$2F=07 constant.
- CAUSAL TEST (fix.c, per-entry 190-cap): 7000w run reproduces Mesen - refill@4940/47 (HW f4945), kills @5170/@5430 (HW ~5176/~5436), death#2 @6415, wall5000 lv1/t149/sc0 EXACT, wall7000 lv0/t148/sc2 (HW 00/145/02). Cinema length is the SOLE combat-divergence cause. Full-8999 capped run (~/fixrun9k) in flight.
- FIX DIRECTION: NMI S-neutrality (save/restore S across the handler; HW RTI discipline can never silently drift, so neutral is strictly more faithful; masks all stack-across-NMI fragilities game-wide) vs slot-phase root-cause (deep family). Shared-runtime blast radius (all engines + wasm rebuilds + full re-verify): needs user decision. S-drift in normal gameplay stays harmless (nothing else holds stack-critical state across NMI); LE483/LE4CA game-over ping-pong shares the pattern (game-over cinemas likely stretch too - untested).

## 2026-12-04 S-NEUTRALITY FIX SHIPPED
- nmi_fire_now now restores S when the handler leaves it drifted (NMI-S-RESTORE log line keeps the old site info).
- Proof on skip run: refill back at 4945-class (Mesen 4945), combat kills return, all four adjudication walls exact.
- Room-1 winner under fixed engine is sweep_h21 (exit wall8393, lives1); testgame41 retired.

## 2026-12-04 - Pixel-accurate sprite0 hit SHIPPED (was future work)
- $2002 bit6 now from OAM0-vs-BG overlap (8x8/8x16, flip, left-clip, 4K/8K CHR banks via chr0/chr1/mmc_ctrl, scroll/mirror via scx/scy/reg2000), cached per frame+state; SPRITE0_CYCLE kept as no-overlap fallback (3 fallbacks in 3.3M boot reads).
- Measured (native SPR0 probe, skipcin tape): boot storm scan 31 (oy=0F), title scan 144 (oy=80), stage 1-1 split scan 54 (fixed model: 53; gap rows 48-55 hold, Mesen rows 0-24 + gaps pixel-exact).
- Proof: 4-wall triples Mesen-exact (3100:[2,130,0] 5000:[1,149,0] 7000:[0,145,2] 8999:[0,113,4]), room-1 exit f=8386 unchanged, full NG battery green (parity/a/apu/dmc/rooms/songs/stats/d7/editor/skip/playtest/batts2/room1/mesen-ng, ng.wasm d6fbb32a).
- One benign residue: sound-RAM $06BA (X=3 slot byte) differs old-vs-new at 3100 from the 52-82c spin-exit shift; gameplay + APU suites unaffected (same slot-phase family as the HW difference).
- tgr/ keeps its vendored legacy runtime.h (frozen room-1 tape runner, unaffected).

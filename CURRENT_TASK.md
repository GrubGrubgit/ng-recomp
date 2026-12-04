
## 2026-12-04 TAP-FORK FIX SHIPPED (ng-recomp 78566e0, pushed)
- Root cause: 84D7 sound-cmd handler PLA/PLA/RTS unwinds past the 82CD gate; lift modeled it as a normal call and spuriously voiced slots (91-byte permanent fork, 117 NMI-S-RESTOREs from w302).
- Fix: tools/lift/lift.py win_L837A JSR site emits S-mismatch early-return (unwind propagation). Scoped narrow: global check on all 616 JSR sites breaks clang TCO and overflows the wasm stack (ng-skip RangeError); narrow keeps wasm green.
- + $4016/$4017 open-bus fix (RD ORs 0x40). Regen deterministic (bank3.c 1-line diff), eng_run + ng.wasm rebuilt.
- Proof: tap converges to sample floor by nmi304; zero RESTOREs over 9050 NMIs; triples vs playing-Mesen tas-ng dumps exact at 3100/5000/7000/8999; pre/post ablation differs ONLY in voice/slot bytes; full battery ALL-GREEN incl parity/sens4-5(room1 f=8386, sens first=3201); mirror 68/68; preview shell green.
- OPEN: post-START music-phase offset (jingle adjudication needs Mesen transition frames); 7000/8999 actor diffs (pre-existing death-timing cascade, identical pre/post); obrun9k/mesen-skip-ram.bin idles (phase-lottery) — tas-ng dumps are the playing reference.

## 2026-12-04 continued — post-fix battery + music-phase adjudication (f6e60f9)
- Battery 12/12 ALL-GREEN on canonical post-fix tree (frontend battery: ng-a/apu/dmc/rooms/songs/stats/d7/editor/parity/room1/mesen-ng/battery-s2; parity needed NG_SCRATCH set, otherwise SKIP-FAIL only).
- Native 9050-NMI skip run (eng_run 00:55 build, traps=0, spr0 7.6M computed/3 fallback): triples vs playing-Mesen tas-ng dumps EXACT at same NMI ordinal — 3100:[2,130,0] 5000:[1,149/150,0] (timer 1-tick snap-cadence artifact, true ordinal exact) 7000:[0,145,2] 8999:[0,113,4].
- Music-phase: post-START transient differs, steady-state offset remains. shift302 single-START: native installs req1 2B88 at nmi301-302 + 304-305 (607=01, F4=02) then settles 67; Mesen holds 67 throughout ($600=2 at f302 consumed f303, F4 00->43/F5 00->88 slots advance both). At distance native sits one slot ahead (F0 77 vs 67, F1 06 both; 8999: 87 vs 67; F2 14 vs FF). Same loop, constant phase offset; jingle-correctness needs HW truth (Mesen CPU trace or HW capture). All music suites green.
- Actor regions (same-ordinal full-RAM): 3100 ndiff=91 (act 0), 5000 ndiff=201 (act 0), 7000 ndiff=329 (act 9), 8999 ndiff=219 (act 4); bulk in 03xx text/cinema + sound 06xx. Pre-existing death-timing/spawn cascade class, identical pre/post fix.
- RE.md D8 stale UNCOMMITTED tag fixed (f6e60f9, pushed). Still open: 8-row scroll offset, live human playtest (needs user), follower-timeline editor surface (optional), release cut for fix batch.

## 2026-12-04 scroll-offset adjudicated (8px video-only; state 1:1 stands)
- Wasm-vs-Mesen luminance SAD minimum at dy=-8 (14.0 vs 58.3 at 0), structure-only 0.04 vs 0.18; title dy=0 exact. HUD rows 8-40 match at 0, playfield rows 40+ shifted. Crop W|M rows 30-80 verified visually (left=wasm, right=Mesen).
- Row-state probe (temporary, removed): per-row rscy/rcc/r2000/r2001 correct (base scy=8 rows 0-54, split scy=0/CHR0-1 rows 55+, fw matches split wall). Pixels still show split at ~64.
- Mechanism: game writes scroll ~8 scanlines (~900 CPU cycles) earlier in PPU-time than Mesen; NMI->split path cycle undercount in the lift (same family as w298/w299 NMI-length variance). Needs Mesen CPU trace or b7-sound-engine cycle audit to fix faithfully. No state impact (all suites green).
- Frontend ad188c3 (pushed): replay_ppu two-pass - previous-wall vblank setups are the image base (pass 1), scan-tagged splits incl. skip-wall companions (pass 2). Strictly more faithful on skip-wall frames, no-op otherwise. Battery 12/12 green, parity ram-bit-exact. TEMP rowdbg probe added then fully removed.
- Mirror: src/bm ng.wasm a9c28bfc + MANIFEST/PACKAGING at ad188c3, 68/68 consistent. Preview shell green.
- Still open: faithful cycle fix for the 8px (needs trace); live human playtest (needs user); follower-timeline editor surface (optional); release cut (user call). Z2 parked.

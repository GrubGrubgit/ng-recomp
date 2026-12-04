
## 2026-12-04 TAP-FORK FIX SHIPPED (ng-recomp 78566e0, pushed)
- Root cause: 84D7 sound-cmd handler PLA/PLA/RTS unwinds past the 82CD gate; lift modeled it as a normal call and spuriously voiced slots (91-byte permanent fork, 117 NMI-S-RESTOREs from w302).
- Fix: tools/lift/lift.py win_L837A JSR site emits S-mismatch early-return (unwind propagation). Scoped narrow: global check on all 616 JSR sites breaks clang TCO and overflows the wasm stack (ng-skip RangeError); narrow keeps wasm green.
- + $4016/$4017 open-bus fix (RD ORs 0x40). Regen deterministic (bank3.c 1-line diff), eng_run + ng.wasm rebuilt.
- Proof: tap converges to sample floor by nmi304; zero RESTOREs over 9050 NMIs; triples vs playing-Mesen tas-ng dumps exact at 3100/5000/7000/8999; pre/post ablation differs ONLY in voice/slot bytes; full battery ALL-GREEN incl parity/sens4-5(room1 f=8386, sens first=3201); mirror 68/68; preview shell green.
- OPEN: post-START music-phase offset (jingle adjudication needs Mesen transition frames); 7000/8999 actor diffs (pre-existing death-timing cascade, identical pre/post); obrun9k/mesen-skip-ram.bin idles (phase-lottery) — tas-ng dumps are the playing reference.

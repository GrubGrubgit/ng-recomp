#ifndef LIFT_RUNTIME_H
#define LIFT_RUNTIME_H
// Runtime shim for lifted NG code (banks 3-7 pilot).
// CPU state + memory map (RAM, SRAM battery, PRG images, pad MMIO with split ports).
// PPU model mirroring the tracer (vram, palette, addr latch, OAM, scroll,
// reg2000/2001, CHR bank regs). Single cycle clock: vblank/NMI/sprite0/wall
// all derive from cycles (no scan simulation, zero phase drift vs tracer).
// $2002 bit7 = vblank level (no clear on read); bit6 = sprite0 hit timed
// mid-frame when rendering is on (persists thru vblank, clears at wrap).
#include <stdint.h>
#include <stdio.h>
#include <string.h>
uint8_t ram[0x800];
#define stk (ram + 0x100)
uint8_t sram[0x2000];
uint8_t prg[8][0x4000];
uint8_t *swbank = prg[0];
uint8_t A, X, Y, S, P;
uint8_t pad_bits;
int pad_pos1, pad_pos2, strobe;
int uw_abort;
const char *uw_caller;
const char *uw_callee;
uint64_t cycles;
uint16_t _cycpp;
uint16_t nmi_pc;
uint64_t nmi_next_edge;
int nmi_armed;
int in_nmi;
void (*nmi_fire_fn)(void);
uint8_t (*pad_sample_fn)(uint64_t);
void (*nmi_log_fn)(const char *, uint64_t);
int (*uw_local_fn)(const char *, const char *, const char *);
#define CYCLES_PER_FRAME 29781
#define VBLANK_START (29781 - 2273)
#define SPRITE0_CYCLE 6200
int mmc_shift = 0, mmc_count = 0;
uint8_t mmc_ctrl = 0x0C;
uint8_t vram[0x800];
uint8_t pal[32];
uint16_t ppu_addr;
int ppu_latch;
uint8_t ppu_buf;
uint8_t oam[0x100];
uint8_t oam_addr;
uint8_t chr[131072];
uint8_t scx, scy;
int sc_latch;
uint8_t reg2000;
uint8_t chr0, chr1;
typedef struct { uint16_t a; uint8_t v; uint8_t _r; uint32_t c; } ApuEv;
ApuEv apu_ring[256];
int apu_head;
uint8_t reg2001;
uint8_t ppu_openbus;
uint8_t pad_latch1, pad_latch2;
static inline void setZN(uint8_t v) {
    P = (uint8_t)((P & 0x7D) | (v == 0 ? 0x02 : 0) | (v & 0x80));
}
static uint64_t wall_no = 0;
static uint64_t pad_wall = 0;
static uint64_t vbl_ack_wall = (uint64_t)-1; static uint64_t ppu_mclk = 0; static uint64_t mcpu_clk = 108; static uint64_t synced_cyc = 9; static int ppu_scan = -1; static int ppu_dot = 340; static uint32_t ppu_frame = 1; static uint8_t vblank_on = 0; static uint8_t cpu_nmi = 0; static uint8_t cpu_nmi_prev = 0; static uint8_t need_nmi = 0; static uint8_t vbl_prev = 0; static uint8_t frame_pad = 0; static uint8_t presnap2_ram[2048]; static uint64_t presnap2_cyc; static uint8_t presnap2_S, presnap2_P, presnap2_A, presnap2_X, presnap2_Y; static uint16_t presnap2_pc; static uint64_t presnap2_wall = (uint64_t)-1; static int presnap2_scan, presnap2_dot; static uint8_t presnap2_vbl; static uint8_t polled_pad = 0; static uint8_t nmi_pad_frozen = 0; static uint64_t last_poll_cyc = 9; static uint64_t max_poll_gap = 0; static const char *max_gap_site = "none"; static uint64_t max_gap_wall = 0; static uint64_t max_gap_cyc = 0;
/* ---- per-scanline PPU event ring (mid-frame raster splits) ----
   WR() logs $2000/$2001/$2005 + MMC commits with the scanline derived
   from cycles (lifted code only runs sync_dots, never ppu_step, so
   ppu_scan is frozen at -1). scan = floor(fc*3/341)-1: 1 CPU cycle =
   3 PPU dots, 341 dots/scanline, pre-render scan -1 first.
   VBLANK_START (27508) <-> scan 241, consistent with vblank_on. */
#define PPU_EV_MAX 256
typedef struct { uint8_t kind; uint8_t a; uint8_t b; int16_t scan; uint32_t wall; } PpuEv;
PpuEv ppu_ev[PPU_EV_MAX];
unsigned ppu_ev_head = 0;
unsigned ppu_ev_ovf = 0;
unsigned ppu_ev_last = 0;
unsigned ppu_ev_total = 0;
unsigned ppu_ev_renders = 0;
uint8_t b_reg2000 = 0, b_reg2001 = 0, b_scx = 0, b_scy = 0;
uint8_t b_chr0 = 0, b_chr1 = 0, b_ctrl = 0x0C;
static inline int ppu_ev_scan(void) {
    uint64_t fc = cycles % (uint64_t)CYCLES_PER_FRAME;
    long s = (long)((fc * 3u) / 341u) - 1L;
    if (s < -1L) s = -1L;
    if (s > 260L) s = 260L;
    return (int)s;
}
static inline void ppu_ev_push(uint8_t kind, uint8_t a, uint8_t b) {
    unsigned i = ppu_ev_head;
    if (i < (unsigned)PPU_EV_MAX) {
        ppu_ev[i].kind = kind; ppu_ev[i].a = a; ppu_ev[i].b = b;
        ppu_ev[i].scan = (int16_t)ppu_ev_scan(); ppu_ev[i].wall = (uint32_t)wall_no; ppu_ev_head = i + 1; ppu_ev_total++;
    } else ppu_ev_ovf++;
}
/* b_* = PPU regs captured at the last render (base for the replay).
   The ring is owned by replay_ppu(): WR() only appends (wall,scan)-tagged
   events, never clears -- a wrap-triggered clear would destroy the visible
   splits whenever the NMI handler crosses the wall boundary (it does). */
static inline void ppu_ev_reset(void) { ppu_ev_head = 0; }
static inline int in_vblank_raw(void) {
    return (cycles % CYCLES_PER_FRAME) >= (uint64_t)VBLANK_START;
}
static inline __attribute__((unused)) int in_vblank(void) {
    return in_vblank_raw() && (wall_no != vbl_ack_wall);
}
static inline void ppu_step(void) {
    if (ppu_dot < 340) {
        ppu_dot++;
        if (ppu_scan < 240) {
            if (ppu_scan == -1) {
                if (ppu_dot == 1) { vblank_on = 0; cpu_nmi = 0; }
                else if (ppu_dot == 339 && (ppu_frame & 1) && (reg2001 & 0x18)) { ppu_dot = 340; }
            }
        } else if (ppu_scan == 241 && ppu_dot == 1) {
            /* NMI iff enabled at vblank entry, exactly like the tracer
               (ngtrace: vb && !last_vb && reg2000&0x80). No dot-exact suppress race:
               the dot-exact $2002-vs-set race is quantization noise at lifted
               insn granularity and spuriously cost a reset frame (NG boot
               storm L8250/L8255 sprite-0 spin needs NMI-free vblanks). */
            vblank_on = 1; if (reg2000 & 0x80) { cpu_nmi = 1; }
        }
    } else {
        ppu_dot = 0;
        ppu_scan++;
        if (ppu_scan > 260) { ppu_scan = -1; wall_no++; ppu_frame++; pad_wall = wall_no - 1; { int _pi; presnap2_wall = wall_no; presnap2_cyc = cycles; for (_pi = 0; _pi < 2048; _pi++) presnap2_ram[_pi] = ram[_pi]; presnap2_S = S; presnap2_P = P; presnap2_A = A; presnap2_X = X; presnap2_Y = Y; presnap2_pc = nmi_pc; presnap2_scan = ppu_scan; presnap2_dot = ppu_dot; presnap2_vbl = vblank_on; } }
        /* wall++ moved to frame wrap (scan 260->-1): wall_no == floor(cycles/CYCLES_PER_FRAME) like tracer */ else if (ppu_scan == 241) { if (pad_sample_fn && !in_nmi) polled_pad = pad_sample_fn(wall_no); }
    }
}
static inline void sync_dots(void) {
    if (cycles != synced_cyc) {
        synced_cyc = cycles;
        { uint64_t _fc = cycles % (uint64_t)CYCLES_PER_FRAME;
          uint8_t _vb = (_fc >= (uint64_t)VBLANK_START);
          if (_vb && !vbl_prev && (reg2000 & 0x80)) { need_nmi = 1; }
          vbl_prev = _vb;
          vblank_on = _vb;
          { uint64_t _w = cycles / (uint64_t)CYCLES_PER_FRAME;
            if (_w != wall_no) { wall_no = _w; pad_wall = wall_no - 1;
              if (pad_sample_fn && !in_nmi) polled_pad = pad_sample_fn(wall_no);
              ppu_frame++;
              { int _pi; presnap2_wall = wall_no; presnap2_cyc = cycles; for (_pi = 0; _pi < 2048; _pi++) presnap2_ram[_pi] = ram[_pi]; presnap2_S = S; presnap2_P = P; presnap2_A = A; presnap2_X = X; presnap2_Y = Y; presnap2_pc = nmi_pc; presnap2_scan = ppu_scan; presnap2_dot = ppu_dot; presnap2_vbl = vblank_on; } } } }
}
}
static inline void nmi_poll(const char *site); static void nmi_fire_now(uint64_t frame, const char *site) {
    frame_pad = pad_sample_fn ? pad_sample_fn(wall_no) : 0; pad_bits = frame_pad; nmi_pad_frozen = frame_pad;
    { uint8_t sP = P;
      uint8_t sS = S;
      in_nmi = 1;
      cycles += 7;
      stk[S] = (uint8_t)(nmi_pc >> 8); S = (uint8_t)(S - 1);
      stk[S] = (uint8_t)(nmi_pc & 0xFF); S = (uint8_t)(S - 1);
      stk[S] = (uint8_t)((P | 0x20) & 0xEF); S = (uint8_t)(S - 1);
      nmi_poll("auto");
      if (nmi_fire_fn) nmi_fire_fn();
      in_nmi = 0;
      /* S-NEUTRALITY: a correct NMI handler leaves S as found (HW-observed); never propagate emulator-side imbalance. */
      if (S != sS) { fprintf(stderr, "NMI-S-RESTORE w=%llu %02X->%02X at %s\n", (unsigned long long)wall_no, sS, S, site); S = sS; }
      P = sP; }
    if (nmi_log_fn) nmi_log_fn(site, frame);
}
static inline void nmi_poll(const char *site) {
    if (!nmi_armed || !nmi_fire_fn) return;
    { uint64_t _gap = cycles - last_poll_cyc; if (_gap > max_poll_gap) { max_poll_gap = _gap; max_gap_site = site; max_gap_wall = wall_no; max_gap_cyc = cycles; } }
    last_poll_cyc = cycles;
    sync_dots();
    if (wall_no != presnap2_wall) { int _pi; presnap2_wall = wall_no; presnap2_cyc = cycles; for (_pi = 0; _pi < 2048; _pi++) presnap2_ram[_pi] = ram[_pi]; presnap2_S = S; presnap2_P = P; presnap2_A = A; presnap2_X = X; presnap2_Y = Y; presnap2_pc = nmi_pc; presnap2_scan = ppu_scan; presnap2_dot = ppu_dot; presnap2_vbl = vblank_on; }
    if (in_nmi) return;
    if (need_nmi) {
        need_nmi = 0;
        nmi_fire_now(wall_no, site);
    }
}
static inline int vram_phys(uint16_t a) {
    uint16_t b = a;
    if (b >= 0x3000) b -= 0x1000;
    b -= 0x2000;
    int nt = (b >> 10) & 3;
    int off = b & 0x3FF;
    int mir = mmc_ctrl & 3;
    int phys;
    if (mir == 0) phys = 0;
    else if (mir == 1) phys = 1;
    else if (mir == 2) phys = (nt & 1);
    else phys = (nt >> 1);
    return phys * 0x400 + off;
}
static uint8_t ppu_memread(uint16_t a) {
    if (a < 0x2000) return 0;
    if (a >= 0x3F00) {
        int idx = (a - 0x3F00) & 0x1F;
        if ((idx & 3) == 0) idx &= 0x0F;
        return pal[idx];
    }
    return vram[vram_phys(a)];
}
static void ppu_memwrite(uint16_t a, uint8_t v) {
    if (a < 0x2000) return;
    if (a >= 0x3F00) {
        int idx = (a - 0x3F00) & 0x1F;
        if ((idx & 3) == 0) idx &= 0x0F;
        pal[idx] = v;
        return;
    }
    vram[vram_phys(a)] = v;
}
/* ---- pixel-accurate sprite0 hit (OAM0 vs BG overlap) ----
   First visible scanline where sprite 0 has an opaque pixel over an
   opaque BG pixel (x 0..255, sprite/BG left-clip honored, 8x8/8x16,
   H/V flip, 8K/4K CHR banks from chr0/chr1/mmc_ctrl, nametable scroll
   from scx/scy/reg2000). Mirrors the frontend render math (ng_api.c).
   Cached per frame+state (PPU regs are stable across a spin-wait, so a
   $2002 poll loop computes once). No overlap (OAM0 hidden, rendering
   partly off) -> SPRITE0_CYCLE fallback keeps boot/cinema spins alive. */
static int spr0_cache_scan = -2;
static uint64_t spr0_cache_wall = (uint64_t)-1;
static uint8_t spr0_cache_key[11];
static uint64_t spr0_n_computed = 0, spr0_n_fallback = 0;
static int sprite0_bg_opaque(int xx, int yy) {
  int mir = mmc_ctrl & 3;
  int base = reg2000 & 3;
  int vx, vy, nt, tx, ty, bv;
  if (mir == 2) {
    vx = ((((base & 1) * 256) + scx + xx) % 512);
    vy = ((scy + yy) % 240);
    nt = (vx >= 256) ? 1 : 0;
    tx = ((vx & 255) >> 3); ty = (vy >> 3);
    bv = nt ? 1024 : 0;
  } else if (mir == 3) {
    vx = ((scx + xx) & 255);
    vy = (((((base >> 1) & 1) * 240) + scy + yy) % 480);
    nt = (vy >= 240) ? 1 : 0;
    tx = (vx >> 3); ty = (((nt ? (vy - 240) : vy)) >> 3);
    bv = nt ? 1024 : 0;
  } else {
    vx = ((scx + xx) & 255); vy = ((scy + yy) % 240);
    tx = (vx >> 3); ty = (vy >> 3);
    bv = (mir == 1) ? 1024 : 0;
  }
  {
    int t = vram[bv + ty * 32 + tx];
    int m8 = !(mmc_ctrl & 16);
    int b0 = m8 ? (chr0 & 254) : chr0;
    int b1 = m8 ? (chr0 & 254) : chr1;
    int bb = (reg2000 & 16) ? b1 : b0;
    int off = bb * 4096 + t * 16;
    int lo = chr[off + (vy & 7)];
    int hi = chr[off + (vy & 7) + 8];
    int col = vx & 7;
    int bit = ((lo >> (7 - col)) & 1) | (((hi >> (7 - col)) & 1) << 1);
    return (bit != 0);
  }
}
static int sprite0_hit_scan(void) {
  uint8_t key[11];
  int i, same, s;
  key[0] = oam[0]; key[1] = oam[1]; key[2] = oam[2]; key[3] = oam[3];
  key[4] = reg2000; key[5] = reg2001; key[6] = scx; key[7] = scy;
  key[8] = chr0; key[9] = chr1; key[10] = mmc_ctrl;
  same = (spr0_cache_wall == wall_no);
  for (i = 0; same && i < 11; i++) if (key[i] != spr0_cache_key[i]) same = 0;
  if (same) return spr0_cache_scan;
  for (i = 0; i < 11; i++) spr0_cache_key[i] = key[i];
  spr0_cache_wall = wall_no;
  s = -1;
  if ((reg2001 & 24) == 24) {
    uint8_t oy = oam[0];
    if (oy < 239) {
      uint8_t ti = oam[1], at = oam[2];
      int ox = oam[3];
      int big = (reg2000 & 32) ? 1 : 0;
      int hh = big ? 16 : 8;
      int fx = (at & 64) ? 1 : 0, fy = (at & 128) ? 1 : 0;
      int m8 = !(mmc_ctrl & 16);
      int rb0 = m8 ? (chr0 & 254) : chr0;
      int rb1 = m8 ? (chr0 & 254) : chr1;
      int r;
      for (r = 0; r < hh && s < 0; r++) {
        int yy = ((int)oy) + 1 + r;
        if (yy < 0 || yy > 239) continue;
        {
          int rr = fy ? (hh - 1 - r) : r;
          int off, lo, hi, q;
          if (big) {
            int b4 = m8 ? (rb0 + (ti & 1)) : (((ti & 1) ? rb1 : rb0));
            off = b4 * 4096 + ((ti & 254) + (rr >> 3)) * 16;
          } else {
            int sb = m8 ? rb0 : (((reg2000 & 8) ? rb1 : rb0));
            off = sb * 4096 + ((int)ti) * 16;
          }
          lo = chr[off + (rr & 7)];
          hi = chr[off + (rr & 7) + 8];
          for (q = 0; q < 8; q++) {
            int xx = ox + q;
            int cc, v;
            if (xx < 0 || xx > 255) continue;
            if (!(reg2001 & 4) && xx < 8) continue;
            cc = fx ? (7 - q) : q;
            v = ((lo >> (7 - cc)) & 1) | (((hi >> (7 - cc)) & 1) << 1);
            if (!v) continue;
            if (!(reg2001 & 2) && xx < 8) continue;
            if (sprite0_bg_opaque(xx, yy)) { s = yy; break; }
          }
        }
      }
    }
  }
  spr0_cache_scan = s;
  return s;
}
static inline uint64_t sprite0_hit_cycle(void) {
  int s = sprite0_hit_scan();
  if (s < 0) { spr0_n_fallback++; return (uint64_t)SPRITE0_CYCLE; }
  spr0_n_computed++;
  return (uint64_t)((((uint64_t)(s + 1) * 341u) + 2u) / 3u);
}
static uint8_t RD(uint16_t a) { sync_dots();
    if (a >= 0xC000) return prg[7][a - 0xC000];
    if (a >= 0x8000) return swbank[a - 0x8000];
    if (a < 0x2000) return ram[a & 0x7FF];
    if (a < 0x4000) {
        int r = a & 7;
        if (r == 2) {
            uint8_t v = 0;
            { uint64_t _fc = cycles % (uint64_t)CYCLES_PER_FRAME;
            if (vblank_on) { v |= 0x80; }
            if ((reg2001 & 0x18) && (_fc >= sprite0_hit_cycle())) { v |= 0x40; } }
            ppu_latch = 0;
            sc_latch = 0;
                        /* NOTE: no vblank clear on read (unlike HW). bit6 is sprite0 hit,
                           timed mid-frame when rendering is on (persists thru vblank,
                           cleared at frame wrap). F5A2/L8250/L8255 spin on bit6;
                           both sides must stay identical. SPRITE0_CYCLE is a tuned
                           constant (6200 = HUD-gap split for stage 1-1). An OAM0-y
                           dynamic variant was tried and reverted: it fired at scan
                           ~38 and ate HUD text rows, so the real HW hit must come
                           from pixel overlap later than the oy-derived scan;
                           pixel-accurate overlap (OAM0 vs BG, sprite0_hit_scan); SPRITE0_CYCLE
                           is now only the no-overlap fallback (boot/cinema spins). */
            ppu_openbus = (uint8_t)((ppu_openbus & 0x1F) | (v & 0xE0));
            return (uint8_t)(v | (ppu_openbus & 0x1F));
        }
        if (r == 4) { ppu_openbus = oam[oam_addr]; return ppu_openbus; }
        if (r == 7) {
            uint16_t rpc = ppu_addr;
            uint8_t out;
            if (rpc >= 0x3F00) {
                int idx = (rpc - 0x3F00) & 0x1F;
                if ((idx & 3) == 0) idx &= 0x0F;
                out = pal[idx];
                ppu_openbus = (uint8_t)((ppu_openbus & 0xC0) | (out & 0x3F));
                ppu_buf = ppu_memread(rpc & 0x2FFF);
            } else {
                out = ppu_buf;
                ppu_openbus = out;
                ppu_buf = ppu_memread(rpc);
            }
            ppu_addr = rpc + ((reg2000 & 4) ? 32 : 1);
            return out;
        }
        return ppu_openbus;
    }
    if (a == 0x4015) return 0;
    /* $4016/$4017 open bus: HW returns bus junk in upper bits (Mesen: 0x40
       constant, verified $20=0x40 pad0 / 0x41 RIGHT). Bit0 stays the live
       pad bit; NG STA's the raw byte to $20, which NMI LDA ($20),Y derefs. */
    if (a == 0x4016) {
        if (strobe) {
            if (pad_sample_fn) { uint8_t live = in_nmi ? nmi_pad_frozen : polled_pad; return (uint8_t)((live & 1) | 0x40); }
            return (uint8_t)((pad_latch1 & 1) | 0x40);
        }
        if (pad_pos1 < 8) return (uint8_t)(((pad_latch1 >> (pad_pos1++)) & 1) | 0x40);
        return 0x40;
    }
    if (a == 0x4017) {
        if (strobe) return 0x40;
        if (pad_pos2 < 8) return (uint8_t)(((pad_latch2 >> (pad_pos2++)) & 1) | 0x40);
        return 0x40;
    }
    if (a < 0x6000) return 0;
    if (a < 0x8000) return sram[a - 0x6000];
    return 0;
}
uint32_t dbg_ppu_w2000 = 0;
uint32_t dbg_ppu_w2001 = 0;
uint32_t dbg_ppu_w2005 = 0;
uint32_t dbg_mmc_commit = 0;
static void WR(uint16_t a, uint8_t v) { sync_dots();
    if (a < 0x2000) { ram[a & 0x7FF] = v; return; }
    if (a < 0x4000) {
        int r = a & 7;
        ppu_openbus = v;
        if (r == 0) {
            reg2000 = v; dbg_ppu_w2000++; ppu_ev_push(0, v, 0);
            /* edge-gated NMI (tracer rule) needs no suppress on clear */
            /* NOTE: no mid-vblank re-enable fire (unlike HW): the tracer only
               fires on the vblank-entry edge. Keep both sides identical. */
        }
        else if (r == 1) { reg2001 = v; dbg_ppu_w2001++; ppu_ev_push(1, v, 0); }
        else if (r == 3) oam_addr = v;
        else if (r == 4) oam[oam_addr++] = v;
        else if (r == 5) { if (!sc_latch) scx = v; else scy = v; sc_latch ^= 1; dbg_ppu_w2005++; ppu_ev_push(2, scx, scy); }
        else if (r == 6) { if (!ppu_latch) ppu_addr = (uint16_t)((uint16_t)v << 8) | (ppu_addr & 0xFF); else ppu_addr = (uint16_t)(ppu_addr & 0xFF00) | v; ppu_latch ^= 1; }
        else if (r == 7) { ppu_memwrite(ppu_addr, v); ppu_addr += (reg2000 & 4) ? 32 : 1; }
        return;
    }
    if (a == 0x4014) {
        uint16_t base = (uint16_t)v << 8;
        int i;
        for (i = 0; i < 256; i++) oam[i] = RD(base + i);
        cycles += 512; /* tracer parity (HW-true is 513/514; revisit together) */
        return;
    }
    if (a == 0x4016) {
        if (v & 1) {
            pad_pos1 = 0; pad_pos2 = 0;
            if (pad_sample_fn) { uint8_t live = in_nmi ? nmi_pad_frozen : polled_pad; pad_latch1 = live; pad_latch2 = live; pad_bits = live; } /* P2 = same tape byte as P1, like tracer */
            else { pad_latch1 = 0; pad_latch2 = 0; }
        }
        strobe = v & 1;
        return;
    }
    if (a == 0x4017) return;
    if (a >= 0x4000 && a < 0x4018) {
        int _ah = apu_head & 255;
        apu_ring[_ah].a = a; apu_ring[_ah].v = v;
        apu_ring[_ah].c = (uint32_t)(cycles & 0xFFFFFFFFu);
        apu_head++;
    }
    if (a < 0x4020) return;
    if (a < 0x6000) return;
    if (a < 0x8000) { sram[a - 0x6000] = v; return; }
    if (v & 0x80) { mmc_count = 0; mmc_ctrl |= 0x0C; swbank = prg[0]; return; }
    mmc_shift = ((v & 1) << 4) | (mmc_shift >> 1);
    if (++mmc_count == 5) {
        int reg = (a >> 13) & 3;
        if (reg == 0) { mmc_ctrl = (uint8_t)(mmc_shift & 0x1F); ppu_ev_push(5, mmc_ctrl, 0); }
        else if (reg == 1) { chr0 = (uint8_t)(mmc_shift & 0x1F); ppu_ev_push(3, chr0, 0); }
        else if (reg == 2) { chr1 = (uint8_t)(mmc_shift & 0x1F); ppu_ev_push(4, chr1, 0); }
        else if (reg == 3) swbank = prg[mmc_shift & 7];
        mmc_count = 0;
        mmc_shift = 0;
        dbg_mmc_commit++;
    }
    return;
}


/* TWEAK-FLAGS: 4 Redux tuning points. Lifted bank7 code reads tw_knock/tw_drift/tw_wrap
   instead of baked immediates (see lift.py TWEAK_IMM); tw_bird patches the prg0 data byte.
   Defaults = base values; tweaks_from_rom() adopts the loaded ROM's bytes so one lift
   runs both ROMs; engine_main --redux/--base/--key=val override after that. */
uint8_t tw_knock = 0x01, tw_drift = 0x00, tw_wrap = 0x10, tw_bird = 0x03;
static uint8_t rom_bird = 0x03, rom_knock = 0x01, rom_drift = 0x00, rom_wrap = 0x10;
static int rom_captured = 0;
static inline void tweaks_from_rom(void) {
    if (!rom_captured) {
        rom_bird = prg[0][0xB56B - 0x8000];
        rom_knock = prg[7][0xE1A3 - 0xC000];
        rom_drift = prg[7][0xEEF5 - 0xC000];
        rom_wrap = prg[7][0xE3D8 - 0xC000];
        rom_captured = 1;
    }
    tw_bird = rom_bird; tw_knock = rom_knock; tw_drift = rom_drift; tw_wrap = rom_wrap;
    prg[0][0xB56B - 0x8000] = rom_bird;
}
static inline void tweaks_apply_base(void) {
    tw_bird = 0x03; tw_knock = 0x01; tw_drift = 0x00; tw_wrap = 0x10;
    prg[0][0xB56B - 0x8000] = 0x03;
}
static inline void tweaks_apply_redux(void) {
    tw_bird = 0x01; tw_knock = 0x00; tw_drift = 0x01; tw_wrap = 0x12;
    prg[0][0xB56B - 0x8000] = 0x01;
}

#endif


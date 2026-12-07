#include "runtime.h"
static void b5_L8013(void);
static void b5_L802A(void);
static void b5_L8039(void);
static void b5_L8048(void);
static void b5_L804E(void);
static void b5_L805D(void);
static void b5_L8067(void);
static void b5_L808D(void);
static void b5_L80A8(void);
static void b5_L80C0(void);
static void b5_L80CC(void);
static void b5_L80D6(void);
static void b5_L80DA(void);
static void b5_L80DD(void);
static void b5_L8104(void);
static void b5_L8115(void);
static void b5_L8146(void);
static void b5_L8151(void);
static void b5_L815D(void);
static void b5_L8167(void);
static void b5_L817D(void);
static void b5_L8189(void);
static void b5_L8190(void);
static void b5_L81A5(void);
static void b5_L81C6(void);
static void b5_L81EA(void);
static void b5_L81F8(void);
static void b5_L81F9(void);
static void b5_L8206(void);
static void b5_L8231(void);
static void b5_L825C(void);
static void b5_L828B(void);
static void b5_L82A8(void);
static void b5_L831F(void);
static void b5_L8374(void);
static void b5_L838F(void);
static void b5_L83A0(void);
static void b5_L83B3(void);
static void b5_entry_8000(void);
static void b5_entry_8003(void);
static void b5_entry_8006(void);
static void b5_entry_8009(void);
static void b5_entry_800C(void);
static void b5_entry_800F(void);
static void b5_entry_8025(void);
static void b5_entry_80BE(void);
static void b5_entry_8126(void);
static void b5_entry_8139(void);
static void b5_entry_8176(void);
static void b5_entry_8193(void);
static void b5_entry_81D4(void);
static void b5_entry_81FD(void);
static void b5_entry_8210(void);
static void b5_entry_8270(void);
static void b5_entry_8276(void);
static void b5_entry_8296(void);
static void b5_entry_82B0(void);
static void b5_entry_82CB(void);
static void b5_entry_82D1(void);
static void b5_entry_82F6(void);
static void b5_entry_830D(void);
static void b5_entry_8327(void);
static void b5_entry_8396(void);
static void b5_entry_83A3(void);
static void b5_entry_83B4(void);
static void b5_entry_BFB3(void);
static void b5_L8206_KIL(void);
static void b4_L80BE(void);
static void b4_L81FD(void);
static void b5_L8013(void);
static void b5_L80A8(void);
static void b5_L80D6(void);
static void b5_L80DD(void);
static void b5_L815D(void);
static void b5_entry_800F(void);
static void b5_entry_8025(void);
static void b5_entry_80BE(void);
static void b5_entry_8126(void);
static void b5_entry_8139(void);
static void b5_entry_8176(void);
static void b5_entry_8193(void);
static void b5_entry_81D4(void);
static void b5_entry_81FD(void);
static void b5_entry_8210(void);
static void b5_entry_8396(void);
static void b5_entry_83A3(void);
static void b5_entry_83B4(void);
static void win_L800F(void);
static void win_L8013(void);
static void win_L8025(void);
static void win_L80A8(void);
static void win_L80BE(void);
static void win_L80D6(void);
static void win_L80DD(void);
static void win_L8126(void);
static void win_L8139(void);
static void win_L815D(void);
static void win_L8176(void);
static void win_L8193(void);
static void win_L81D4(void);
static void win_L81FD(void);
static void win_L8210(void);
static void win_L8396(void);
static void win_L83A3(void);
static void win_L83B4(void);
static void b5_vec_000E(void);
static void b5_entry_8000(void);
static void b5_entry_8003(void);
static void b5_entry_8006(void);
static void b5_entry_8009(void);
static void b5_entry_800C(void);
static void b5_entry_8210(void);
static void b5_entry_8270(void);
static void b5_entry_8276(void);
static void b5_entry_8296(void);
static void b5_entry_82B0(void);
static void b5_entry_82CB(void);
static void b5_entry_82D1(void);
static void b5_entry_82F6(void);
static void b5_entry_830D(void);
static void b5_entry_8327(void);
static void __attribute__((used)) b5_entry_8000(void) {
nmi_pc = 0x8000;
nmi_poll("b5_entry_8000");
nmi_poll("b5_entry_8000");
cycles += 3;
__attribute__((musttail)) return win_L800F();
nmi_pc = 0x8003;
nmi_poll("b5_entry_8000");
}
static void __attribute__((used)) b5_entry_8003(void) {
nmi_pc = 0x8003;
nmi_poll("b5_entry_8003");
nmi_poll("b5_entry_8003");
cycles += 3;
__attribute__((musttail)) return win_L80BE();
nmi_pc = 0x8006;
nmi_poll("b5_entry_8003");
}
static void __attribute__((used)) b5_entry_8006(void) {
nmi_pc = 0x8006;
nmi_poll("b5_entry_8006");
nmi_poll("b5_entry_8006");
cycles += 3;
__attribute__((musttail)) return win_L8176();
nmi_pc = 0x8009;
nmi_poll("b5_entry_8006");
}
static void __attribute__((used)) b5_entry_8009(void) {
nmi_pc = 0x8009;
nmi_poll("b5_entry_8009");
nmi_poll("b5_entry_8009");
cycles += 3;
__attribute__((musttail)) return win_L81FD();
nmi_pc = 0x800C;
nmi_poll("b5_entry_8009");
}
static void __attribute__((used)) b5_entry_800C(void) {
nmi_pc = 0x800C;
nmi_poll("b5_entry_800C");
nmi_poll("b5_entry_800C");
cycles += 3;
__attribute__((musttail)) return win_L83B4();
nmi_pc = 0x800F;
nmi_poll("b5_entry_800C");
}
static void __attribute__((used)) b5_entry_800F(void) {
nmi_pc = 0x800F;
nmi_poll("b5_entry_800F");
A = RD(0x0394); setZN(A);
cycles += 4;
nmi_pc = 0x8012;
nmi_poll("b5_entry_800F");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x8013;
nmi_poll("b5_entry_800F");
b5_L8013();
return;
}
static void __attribute__((used)) b5_L8013(void) {
nmi_pc = 0x8013;
nmi_poll("b5_L8013");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x8014;
nmi_poll("b5_L8013");
A = RD((uint16_t)(0x84B9 + Y)); setZN(A);
cycles += 4 + ((((0x84B9 + Y) & 0xFF00) != 0x8400) ? 1 : 0);
nmi_pc = 0x8017;
nmi_poll("b5_L8013");
WR(0x00, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8019;
nmi_poll("b5_L8013");
A = RD((uint16_t)(0x84BA + Y)); setZN(A);
cycles += 4 + ((((0x84BA + Y) & 0xFF00) != 0x8400) ? 1 : 0);
nmi_pc = 0x801C;
nmi_poll("b5_L8013");
WR(0x01, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x801E;
nmi_poll("b5_L8013");
Y = 0x00; setZN(Y);
cycles += 2;
nmi_pc = 0x8020;
nmi_poll("b5_L8013");
{ _cycpp = (uint16_t)(RD(0x0) | ((uint16_t)RD((uint16_t)(((0x0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8022;
nmi_poll("b5_L8013");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8023;
nmi_poll("b5_L8013");
WR(0x56, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8025;
nmi_poll("b5_L8013");
b5_entry_8025();
return;
}
static void __attribute__((used)) b5_entry_8025(void) {
nmi_pc = 0x8025;
nmi_poll("b5_entry_8025");
{ _cycpp = (uint16_t)(RD(0x0) | ((uint16_t)RD((uint16_t)(((0x0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8027;
nmi_poll("b5_entry_8025");
cycles += 2;
if ((!(P & 0x80))) { cycles += 1; __attribute__((musttail)) return b5_L802A(); }
nmi_pc = 0x8029;
nmi_poll("b5_entry_8025");
cycles += 6;
return;
nmi_pc = 0x802A;
nmi_poll("b5_entry_8025");
}
static void __attribute__((used)) b5_L802A(void) {
nmi_pc = 0x802A;
nmi_poll("b5_L802A");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x802B;
nmi_poll("b5_L802A");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x802C;
nmi_poll("b5_L802A");
A = RD((uint16_t)(0x83DF + X)); setZN(A);
cycles += 4 + ((((0x83DF + X) & 0xFF00) != 0x8300) ? 1 : 0);
nmi_pc = 0x802F;
nmi_poll("b5_L802A");
{ uint8_t _m = RD(0x0380); P = (uint8_t)((P & 0x3D) | (_m & 0xC0) | (((A & _m) == 0) ? 0x02 : 0)); }
cycles += 4;
nmi_pc = 0x8032;
nmi_poll("b5_L802A");
cycles += 2;
if ((!(P & 0x40))) { cycles += 1; __attribute__((musttail)) return b5_L8039(); }
nmi_pc = 0x8034;
nmi_poll("b5_L802A");
{ uint8_t _m = 0xFF; A = (uint8_t)(A ^ _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8036;
nmi_poll("b5_L802A");
P = (uint8_t)(P | 0x01);
cycles += 2;
nmi_pc = 0x8037;
nmi_poll("b5_L802A");
{ uint8_t _m = 0x07; uint16_t _r = (uint16_t)A - _m - ((P & 1) ? 0 : 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0 : 0x01) | ((((A ^ _m) & (A ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x8039;
nmi_poll("b5_L802A");
b5_L8039();
return;
}
static void __attribute__((used)) b5_L8039(void) {
nmi_pc = 0x8039;
nmi_poll("b5_L8039");
WR(0x05, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x803B;
nmi_poll("b5_L8039");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x803C;
nmi_poll("b5_L8039");
{ uint8_t _m = RD(0x0381); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4;
nmi_pc = 0x803F;
nmi_poll("b5_L8039");
WR(0x02, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8041;
nmi_poll("b5_L8039");
A = RD(0x0382); setZN(A);
cycles += 4;
nmi_pc = 0x8044;
nmi_poll("b5_L8039");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b5_L8048(); }
nmi_pc = 0x8046;
nmi_poll("b5_L8039");
{ uint8_t _m = 0x01; A = (uint8_t)(A ^ _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8048;
nmi_poll("b5_L8039");
b5_L8048();
return;
}
static void __attribute__((used)) b5_L8048(void) {
nmi_pc = 0x8048;
nmi_poll("b5_L8048");
X = RD(0x05); setZN(X);
cycles += 3;
nmi_pc = 0x804A;
nmi_poll("b5_L8048");
cycles += 2;
if ((!(P & 0x80))) { cycles += 1; __attribute__((musttail)) return b5_L804E(); }
nmi_pc = 0x804C;
nmi_poll("b5_L8048");
{ uint8_t _m = 0x01; A = (uint8_t)(A ^ _m); setZN(A); }
cycles += 2;
nmi_pc = 0x804E;
nmi_poll("b5_L8048");
b5_L804E();
return;
}
static void __attribute__((used)) b5_L804E(void) {
nmi_pc = 0x804E;
nmi_poll("b5_L804E");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x804F;
nmi_poll("b5_L804E");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b5_L805D(); }
nmi_pc = 0x8051;
nmi_poll("b5_L804E");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x8052;
nmi_poll("b5_L804E");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8053;
nmi_poll("b5_L804E");
stk[S] = (uint8_t)(P | 0x30); S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8054;
nmi_poll("b5_L804E");
{ _cycpp = (uint16_t)(RD(0x0) | ((uint16_t)RD((uint16_t)(((0x0) + 1) & 0xFF)) << 8)); }
{ uint8_t _m = RD((uint16_t)(_cycpp + Y)); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8056;
nmi_poll("b5_L804E");
S = (uint8_t)(S + 1); P = (uint8_t)(stk[S] | 0x30);
cycles += 4;
nmi_pc = 0x8057;
nmi_poll("b5_L804E");
{ uint8_t _c = (uint8_t)(P & 1); P = (uint8_t)((P & 0xFE) | (A >> 7)); A = (uint8_t)((A << 1) | _c); setZN(A); }
cycles += 2;
nmi_pc = 0x8058;
nmi_poll("b5_L804E");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x8059;
nmi_poll("b5_L804E");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x805A;
nmi_poll("b5_L804E");
nmi_poll("b5_L804E");
cycles += 3;
__attribute__((musttail)) return win_L8025();
nmi_pc = 0x805D;
nmi_poll("b5_L804E");
}
static void __attribute__((used)) b5_L805D(void) {
nmi_pc = 0x805D;
nmi_poll("b5_L805D");
{ _cycpp = (uint16_t)(RD(0x0) | ((uint16_t)RD((uint16_t)(((0x0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x805F;
nmi_poll("b5_L805D");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8060;
nmi_poll("b5_L805D");
WR(0x03, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8062;
nmi_poll("b5_L805D");
WR(0x04, Y);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8064;
nmi_poll("b5_L805D");
X = RD(0x033F); setZN(X);
cycles += 4;
nmi_pc = 0x8067;
nmi_poll("b5_L805D");
b5_L8067();
return;
}
static void __attribute__((used)) b5_L8067(void) {
nmi_pc = 0x8067;
nmi_poll("b5_L8067");
Y = RD(0x04); setZN(Y);
cycles += 3;
nmi_pc = 0x8069;
nmi_poll("b5_L8067");
{ _cycpp = (uint16_t)(RD(0x0) | ((uint16_t)RD((uint16_t)(((0x0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x806B;
nmi_poll("b5_L8067");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x806C;
nmi_poll("b5_L8067");
WR((uint16_t)(0x0201 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x806F;
nmi_poll("b5_L8067");
{ _cycpp = (uint16_t)(RD(0x0) | ((uint16_t)RD((uint16_t)(((0x0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8071;
nmi_poll("b5_L8067");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8072;
nmi_poll("b5_L8067");
WR(0x04, Y);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8074;
nmi_poll("b5_L8067");
WR(0x05, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8076;
nmi_poll("b5_L8067");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8077;
nmi_poll("b5_L8067");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8078;
nmi_poll("b5_L8067");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8079;
nmi_poll("b5_L8067");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x807A;
nmi_poll("b5_L8067");
A = RD((uint16_t)(0x83DF + Y)); setZN(A);
cycles += 4 + ((((0x83DF + Y) & 0xFF00) != 0x8300) ? 1 : 0);
nmi_pc = 0x807D;
nmi_poll("b5_L8067");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x807E;
nmi_poll("b5_L8067");
{ uint8_t _m = RD(0x0383); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4;
nmi_pc = 0x8081;
nmi_poll("b5_L8067");
WR((uint16_t)(0x0200 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8084;
nmi_poll("b5_L8067");
A = RD(0x05); setZN(A);
cycles += 3;
nmi_pc = 0x8086;
nmi_poll("b5_L8067");
{ uint8_t _m = 0x07; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8088;
nmi_poll("b5_L8067");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8089;
nmi_poll("b5_L8067");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b5_L808D(); }
nmi_pc = 0x808B;
nmi_poll("b5_L8067");
{ uint8_t _m = 0x40; A = (uint8_t)(A | _m); setZN(A); }
cycles += 2;
nmi_pc = 0x808D;
nmi_poll("b5_L8067");
b5_L808D();
return;
}
static void __attribute__((used)) b5_L808D(void) {
nmi_pc = 0x808D;
nmi_poll("b5_L808D");
{ uint8_t _m = RD(0x0380); A = (uint8_t)(A ^ _m); setZN(A); }
cycles += 4;
nmi_pc = 0x8090;
nmi_poll("b5_L808D");
WR((uint16_t)(0x0202 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8093;
nmi_poll("b5_L808D");
A = RD(0x02); setZN(A);
cycles += 3;
nmi_pc = 0x8095;
nmi_poll("b5_L808D");
WR((uint16_t)(0x0203 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8098;
nmi_poll("b5_L808D");
X = (uint8_t)(X + 1); setZN(X);
cycles += 2;
nmi_pc = 0x8099;
nmi_poll("b5_L808D");
X = (uint8_t)(X + 1); setZN(X);
cycles += 2;
nmi_pc = 0x809A;
nmi_poll("b5_L808D");
X = (uint8_t)(X + 1); setZN(X);
cycles += 2;
nmi_pc = 0x809B;
nmi_poll("b5_L808D");
X = (uint8_t)(X + 1); setZN(X);
cycles += 2;
nmi_pc = 0x809C;
nmi_poll("b5_L808D");
{ uint8_t _v = (uint8_t)(RD(0x03) - 1); WR(0x03, _v); setZN(_v); }
dmc_span(24);
cycles += 5;
nmi_pc = 0x809E;
nmi_poll("b5_L808D");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b5_L8067(); }
nmi_pc = 0x80A0;
nmi_poll("b5_L808D");
WR(0x033F, X);
dmc_span(8);
cycles += 4;
nmi_pc = 0x80A3;
nmi_poll("b5_L808D");
Y = RD(0x04); setZN(Y);
cycles += 3;
nmi_pc = 0x80A5;
nmi_poll("b5_L808D");
nmi_poll("b5_L808D");
cycles += 3;
__attribute__((musttail)) return win_L8025();
nmi_pc = 0x80A8;
nmi_poll("b5_L808D");
}
static void __attribute__((used)) b5_L80A8(void) {
nmi_pc = 0x80A8;
nmi_poll("b5_L80A8");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x80A9;
nmi_poll("b5_L80A8");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x80AA;
nmi_poll("b5_L80A8");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x80AB;
nmi_poll("b5_L80A8");
WR(0x000E, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80AD;
nmi_poll("b5_L80A8");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x80AE;
nmi_poll("b5_L80A8");
WR(0x0F, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80B0;
nmi_poll("b5_L80A8");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x80B1;
nmi_poll("b5_L80A8");
{ _cycpp = (uint16_t)(RD(0xE) | ((uint16_t)RD((uint16_t)(((0xE) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x80B3;
nmi_poll("b5_L80A8");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x80B4;
nmi_poll("b5_L80A8");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x80B5;
nmi_poll("b5_L80A8");
{ _cycpp = (uint16_t)(RD(0xE) | ((uint16_t)RD((uint16_t)(((0xE) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x80B7;
nmi_poll("b5_L80A8");
WR(0x0F, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80B9;
nmi_poll("b5_L80A8");
WR(0x000E, X);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80BB;
nmi_poll("b5_L80A8");
nmi_poll("b5_L80A8");
cycles += 5;
__attribute__((musttail)) return b5_vec_000E();
nmi_pc = 0x80BE;
nmi_poll("b5_L80A8");
}
static void __attribute__((used)) b5_entry_80BE(void) {
nmi_pc = 0x80BE;
nmi_poll("b5_entry_80BE");
X = 0x00; setZN(X);
cycles += 2;
nmi_pc = 0x80C0;
nmi_poll("b5_entry_80BE");
b5_L80C0();
return;
}
static void __attribute__((used)) b5_L80C0(void) {
nmi_pc = 0x80C0;
nmi_poll("b5_L80C0");
Y = RD((uint16_t)(0x0340 + X)); setZN(Y);
cycles += 4 + ((((0x340 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x80C3;
nmi_poll("b5_L80C0");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b5_L80CC(); }
nmi_pc = 0x80C5;
nmi_poll("b5_L80C0");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x80C6;
nmi_poll("b5_L80C0");
stk[S] = A; S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80C7;
nmi_poll("b5_L80C0");
nmi_poll("b5_L80C0");
dmc_span(48); cycles += 6;
stk[S] = 0x80; S = (uint8_t)(S - 1);
stk[S] = 0xC9; S = (uint8_t)(S - 1);
win_L80D6();
S = (uint8_t)(S + 2);
nmi_pc = 0x80CA;
nmi_poll("b5_L80C0");
dmc_span(48);
nmi_pc = 0x80CA;
nmi_poll("b5_L80C0");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x80CB;
nmi_poll("b5_L80C0");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x80CC;
nmi_poll("b5_L80C0");
b5_L80CC();
return;
}
static void __attribute__((used)) b5_L80CC(void) {
nmi_pc = 0x80CC;
nmi_poll("b5_L80CC");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x80CD;
nmi_poll("b5_L80CC");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x80CE;
nmi_poll("b5_L80CC");
{ uint8_t _m = 0x10; uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x80D0;
nmi_poll("b5_L80CC");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x80D1;
nmi_poll("b5_L80CC");
{ uint8_t _m = 0x40; uint8_t _r = (uint8_t)(A - _m); P = (uint8_t)((P & 0x7C) | (A >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x80D3;
nmi_poll("b5_L80CC");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b5_L80C0(); }
nmi_pc = 0x80D5;
nmi_poll("b5_L80CC");
cycles += 6;
return;
nmi_pc = 0x80D6;
nmi_poll("b5_L80CC");
}
static void __attribute__((used)) b5_L80D6(void) {
nmi_pc = 0x80D6;
nmi_poll("b5_L80D6");
Y = (uint8_t)(Y - 1); setZN(Y);
cycles += 2;
nmi_pc = 0x80D7;
nmi_poll("b5_L80D6");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b5_L80DA(); }
nmi_pc = 0x80D9;
nmi_poll("b5_L80D6");
cycles += 6;
return;
nmi_pc = 0x80DA;
nmi_poll("b5_L80D6");
}
static void __attribute__((used)) b5_L80DA(void) {
nmi_pc = 0x80DA;
nmi_poll("b5_L80DA");
Y = (uint8_t)(Y - 1); setZN(Y);
cycles += 2;
nmi_pc = 0x80DB;
nmi_poll("b5_L80DA");
cycles += 2;
if ((!(P & 0x02))) { cycles += 2; __attribute__((musttail)) return b5_L8104(); }
nmi_pc = 0x80DD;
nmi_poll("b5_L80DA");
b5_L80DD();
return;
}
static void __attribute__((used)) b5_L80DD(void) {
nmi_pc = 0x80DD;
nmi_poll("b5_L80DD");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x80DE;
nmi_poll("b5_L80DD");
A = RD((uint16_t)(0x0349 + X)); setZN(A);
cycles += 4 + ((((0x349 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x80E1;
nmi_poll("b5_L80DD");
{ uint8_t _m = RD((uint16_t)(0x0341 + X)); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4 + ((((0x341 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x80E4;
nmi_poll("b5_L80DD");
WR((uint16_t)(0x0341 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x80E7;
nmi_poll("b5_L80DD");
A = RD((uint16_t)(0x034A + X)); setZN(A);
cycles += 4 + ((((0x34A + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x80EA;
nmi_poll("b5_L80DD");
{ uint8_t _m = RD((uint16_t)(0x0342 + X)); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4 + ((((0x342 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x80ED;
nmi_poll("b5_L80DD");
WR((uint16_t)(0x0342 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x80F0;
nmi_poll("b5_L80DD");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x80F1;
nmi_poll("b5_L80DD");
A = RD((uint16_t)(0x034B + X)); setZN(A);
cycles += 4 + ((((0x34B + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x80F4;
nmi_poll("b5_L80DD");
{ uint8_t _m = RD((uint16_t)(0x0343 + X)); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4 + ((((0x343 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x80F7;
nmi_poll("b5_L80DD");
WR((uint16_t)(0x0343 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x80FA;
nmi_poll("b5_L80DD");
A = RD((uint16_t)(0x034C + X)); setZN(A);
cycles += 4 + ((((0x34C + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x80FD;
nmi_poll("b5_L80DD");
{ uint8_t _m = RD((uint16_t)(0x0344 + X)); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4 + ((((0x344 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x8100;
nmi_poll("b5_L80DD");
WR((uint16_t)(0x0344 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8103;
nmi_poll("b5_L80DD");
cycles += 6;
return;
nmi_pc = 0x8104;
nmi_poll("b5_L80DD");
}
static void __attribute__((used)) b5_L8104(void) {
nmi_pc = 0x8104;
nmi_poll("b5_L8104");
Y = (uint8_t)(Y - 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8105;
nmi_poll("b5_L8104");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b5_L8151(); }
nmi_pc = 0x8107;
nmi_poll("b5_L8104");
A = RD((uint16_t)(0x034A + X)); setZN(A);
cycles += 4 + ((((0x34A + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x810A;
nmi_poll("b5_L8104");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x810B;
nmi_poll("b5_L8104");
{ uint8_t _m = 0x0F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x810D;
nmi_poll("b5_L8104");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b5_L8115(); }
nmi_pc = 0x810F;
nmi_poll("b5_L8104");
{ uint8_t _v = (uint8_t)(RD((uint16_t)(0x034A + X)) - 1); WR((uint16_t)(0x034A + X), _v); setZN(_v); }
dmc_span(96);
cycles += 7;
nmi_pc = 0x8112;
nmi_poll("b5_L8104");
nmi_poll("b5_L8104");
cycles += 3;
__attribute__((musttail)) return win_L8126();
nmi_pc = 0x8115;
nmi_poll("b5_L8104");
}
static void __attribute__((used)) b5_L8115(void) {
nmi_pc = 0x8115;
nmi_poll("b5_L8115");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x8116;
nmi_poll("b5_L8115");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8117;
nmi_poll("b5_L8115");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8118;
nmi_poll("b5_L8115");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8119;
nmi_poll("b5_L8115");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x811A;
nmi_poll("b5_L8115");
{ uint8_t _m = RD((uint16_t)(0x034A + X)); A = (uint8_t)(A | _m); setZN(A); }
cycles += 4 + ((((0x34A + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x811D;
nmi_poll("b5_L8115");
WR((uint16_t)(0x034A + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8120;
nmi_poll("b5_L8115");
{ uint8_t _v = (uint8_t)(RD((uint16_t)(0x034B + X)) + 1); WR((uint16_t)(0x034B + X), _v); setZN(_v); }
dmc_span(96);
cycles += 7;
nmi_pc = 0x8123;
nmi_poll("b5_L8115");
{ uint8_t _v = (uint8_t)(RD((uint16_t)(0x034B + X)) + 1); WR((uint16_t)(0x034B + X), _v); setZN(_v); }
dmc_span(96);
cycles += 7;
nmi_pc = 0x8126;
nmi_poll("b5_L8115");
b5_entry_8126();
return;
}
static void __attribute__((used)) b5_entry_8126(void) {
nmi_pc = 0x8126;
nmi_poll("b5_entry_8126");
A = RD((uint16_t)(0x0349 + X)); setZN(A);
cycles += 4 + ((((0x349 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x8129;
nmi_poll("b5_entry_8126");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x812A;
nmi_poll("b5_entry_8126");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x812B;
nmi_poll("b5_entry_8126");
A = RD((uint16_t)(0x84AB + Y)); setZN(A);
cycles += 4 + ((((0x84AB + Y) & 0xFF00) != 0x8400) ? 1 : 0);
nmi_pc = 0x812E;
nmi_poll("b5_entry_8126");
WR(0x00, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8130;
nmi_poll("b5_entry_8126");
A = RD((uint16_t)(0x84AC + Y)); setZN(A);
cycles += 4 + ((((0x84AC + Y) & 0xFF00) != 0x8400) ? 1 : 0);
nmi_pc = 0x8133;
nmi_poll("b5_entry_8126");
WR(0x01, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8135;
nmi_poll("b5_entry_8126");
A = RD((uint16_t)(0x034B + X)); setZN(A);
cycles += 4 + ((((0x34B + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x8138;
nmi_poll("b5_entry_8126");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x8139;
nmi_poll("b5_entry_8126");
b5_entry_8139();
return;
}
static void __attribute__((used)) b5_entry_8139(void) {
b5_entry_8139_top:;
nmi_pc = 0x8139;
nmi_poll("b5_entry_8139");
{ _cycpp = (uint16_t)(RD(0x0) | ((uint16_t)RD((uint16_t)(((0x0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x813B;
nmi_poll("b5_entry_8139");
cycles += 2;
if ((!(P & 0x80))) { cycles += 1; __attribute__((musttail)) return b5_L8146(); }
nmi_pc = 0x813D;
nmi_poll("b5_entry_8139");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x813F;
nmi_poll("b5_entry_8139");
WR((uint16_t)(0x034B + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8142;
nmi_poll("b5_entry_8139");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x8143;
nmi_poll("b5_entry_8139");
nmi_poll("b5_entry_8139");
cycles += 3;
__attribute__((musttail)) return win_L8139();
nmi_pc = 0x8146;
nmi_poll("b5_entry_8139");
}
static void __attribute__((used)) b5_L8146(void) {
nmi_pc = 0x8146;
nmi_poll("b5_L8146");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8147;
nmi_poll("b5_L8146");
WR((uint16_t)(0x0342 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x814A;
nmi_poll("b5_L8146");
{ _cycpp = (uint16_t)(RD(0x0) | ((uint16_t)RD((uint16_t)(((0x0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x814C;
nmi_poll("b5_L8146");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x814D;
nmi_poll("b5_L8146");
WR((uint16_t)(0x0344 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8150;
nmi_poll("b5_L8146");
cycles += 6;
return;
nmi_pc = 0x8151;
nmi_poll("b5_L8146");
}
static void __attribute__((used)) b5_L8151(void) {
nmi_pc = 0x8151;
nmi_poll("b5_L8151");
nmi_poll("b5_L8151");
dmc_span(48); cycles += 6;
stk[S] = 0x81; S = (uint8_t)(S - 1);
stk[S] = 0x53; S = (uint8_t)(S - 1);
win_L80DD();
S = (uint8_t)(S + 2);
nmi_pc = 0x8154;
nmi_poll("b5_L8151");
dmc_span(48);
nmi_pc = 0x8154;
nmi_poll("b5_L8151");
nmi_poll("b5_L8151");
dmc_span(48); cycles += 6;
stk[S] = 0x81; S = (uint8_t)(S - 1);
stk[S] = 0x56; S = (uint8_t)(S - 1);
win_L815D();
S = (uint8_t)(S + 2);
nmi_pc = 0x8157;
nmi_poll("b5_L8151");
dmc_span(48);
nmi_pc = 0x8157;
nmi_poll("b5_L8151");
X = (uint8_t)(X + 1); setZN(X);
cycles += 2;
nmi_pc = 0x8158;
nmi_poll("b5_L8151");
X = (uint8_t)(X + 1); setZN(X);
cycles += 2;
nmi_pc = 0x8159;
nmi_poll("b5_L8151");
nmi_poll("b5_L8151");
dmc_span(48); cycles += 6;
stk[S] = 0x81; S = (uint8_t)(S - 1);
stk[S] = 0x5B; S = (uint8_t)(S - 1);
win_L815D();
S = (uint8_t)(S + 2);
nmi_pc = 0x815C;
nmi_poll("b5_L8151");
dmc_span(48);
nmi_pc = 0x815C;
nmi_poll("b5_L8151");
cycles += 6;
return;
nmi_pc = 0x815D;
nmi_poll("b5_L8151");
}
static void __attribute__((used)) b5_L815D(void) {
nmi_pc = 0x815D;
nmi_poll("b5_L815D");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x815E;
nmi_poll("b5_L815D");
A = RD((uint16_t)(0x034D + X)); setZN(A);
cycles += 4 + ((((0x34D + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x8161;
nmi_poll("b5_L815D");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x8162;
nmi_poll("b5_L815D");
Y = 0x00; setZN(Y);
cycles += 2;
nmi_pc = 0x8164;
nmi_poll("b5_L815D");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b5_L8167(); }
nmi_pc = 0x8166;
nmi_poll("b5_L815D");
Y = (uint8_t)(Y - 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8167;
nmi_poll("b5_L815D");
b5_L8167();
return;
}
static void __attribute__((used)) b5_L8167(void) {
nmi_pc = 0x8167;
nmi_poll("b5_L8167");
{ uint8_t _c = (uint8_t)((P & 1) << 7); P = (uint8_t)((P & 0xFE) | (A & 1)); A = (uint8_t)(_c | (A >> 1)); setZN(A); }
cycles += 2;
nmi_pc = 0x8168;
nmi_poll("b5_L8167");
{ uint8_t _m = RD((uint16_t)(0x0349 + X)); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4 + ((((0x349 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x816B;
nmi_poll("b5_L8167");
WR((uint16_t)(0x0349 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x816E;
nmi_poll("b5_L8167");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x816F;
nmi_poll("b5_L8167");
{ uint8_t _m = RD((uint16_t)(0x034A + X)); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4 + ((((0x34A + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x8172;
nmi_poll("b5_L8167");
WR((uint16_t)(0x034A + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8175;
nmi_poll("b5_L8167");
cycles += 6;
return;
nmi_pc = 0x8176;
nmi_poll("b5_L8167");
}
static void __attribute__((used)) b5_entry_8176(void) {
nmi_pc = 0x8176;
nmi_poll("b5_entry_8176");
A = 0x04; setZN(A);
cycles += 2;
nmi_pc = 0x8178;
nmi_poll("b5_entry_8176");
WR(0x033F, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x817B;
nmi_poll("b5_entry_8176");
X = 0x00; setZN(X);
cycles += 2;
nmi_pc = 0x817D;
nmi_poll("b5_entry_8176");
b5_L817D();
return;
}
static void __attribute__((used)) b5_L817D(void) {
nmi_pc = 0x817D;
nmi_poll("b5_L817D");
Y = RD((uint16_t)(0x0340 + X)); setZN(Y);
cycles += 4 + ((((0x340 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x8180;
nmi_poll("b5_L817D");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b5_L8189(); }
nmi_pc = 0x8182;
nmi_poll("b5_L817D");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x8183;
nmi_poll("b5_L817D");
stk[S] = A; S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8184;
nmi_poll("b5_L817D");
nmi_poll("b5_L817D");
dmc_span(48); cycles += 6;
stk[S] = 0x81; S = (uint8_t)(S - 1);
stk[S] = 0x86; S = (uint8_t)(S - 1);
win_L8193();
S = (uint8_t)(S + 2);
nmi_pc = 0x8187;
nmi_poll("b5_L817D");
dmc_span(48);
nmi_pc = 0x8187;
nmi_poll("b5_L817D");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x8188;
nmi_poll("b5_L817D");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x8189;
nmi_poll("b5_L817D");
b5_L8189();
return;
}
static void __attribute__((used)) b5_L8189(void) {
nmi_pc = 0x8189;
nmi_poll("b5_L8189");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x818A;
nmi_poll("b5_L8189");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x818B;
nmi_poll("b5_L8189");
{ uint8_t _m = 0x10; uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x818D;
nmi_poll("b5_L8189");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x818E;
nmi_poll("b5_L8189");
{ uint8_t _m = 0x40; uint8_t _r = (uint8_t)(X - _m); P = (uint8_t)((P & 0x7C) | (X >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x8190;
nmi_poll("b5_L8189");
b5_L8190();
return;
}
static void __attribute__((used)) b5_L8190(void) {
nmi_pc = 0x8190;
nmi_poll("b5_L8190");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b5_L817D(); }
nmi_pc = 0x8192;
nmi_poll("b5_L8190");
cycles += 6;
return;
nmi_pc = 0x8193;
nmi_poll("b5_L8190");
}
static void __attribute__((used)) b5_entry_8193(void) {
nmi_pc = 0x8193;
nmi_poll("b5_entry_8193");
A = RD((uint16_t)(0x0341 + X)); setZN(A);
cycles += 4 + ((((0x341 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x8196;
nmi_poll("b5_entry_8193");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x8197;
nmi_poll("b5_entry_8193");
A = RD((uint16_t)(0x0342 + X)); setZN(A);
cycles += 4 + ((((0x342 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x819A;
nmi_poll("b5_entry_8193");
{ uint8_t _c = (uint8_t)(P & 1); P = (uint8_t)((P & 0xFE) | (A >> 7)); A = (uint8_t)((A << 1) | _c); setZN(A); }
cycles += 2;
nmi_pc = 0x819B;
nmi_poll("b5_entry_8193");
WR(0x0381, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x819E;
nmi_poll("b5_entry_8193");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x81A0;
nmi_poll("b5_entry_8193");
{ uint8_t _c = (uint8_t)(P & 1); P = (uint8_t)((P & 0xFE) | (A >> 7)); A = (uint8_t)((A << 1) | _c); setZN(A); }
cycles += 2;
nmi_pc = 0x81A1;
nmi_poll("b5_entry_8193");
WR(0x0382, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x81A4;
nmi_poll("b5_entry_8193");
A = RD((uint16_t)(0x0343 + X)); setZN(A);
cycles += 4 + ((((0x343 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x81A7;
nmi_poll("b5_entry_8193");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x81A8;
nmi_poll("b5_entry_8193");
A = RD((uint16_t)(0x0344 + X)); setZN(A);
cycles += 4 + ((((0x344 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x81AB;
nmi_poll("b5_entry_8193");
{ uint8_t _c = (uint8_t)(P & 1); P = (uint8_t)((P & 0xFE) | (A >> 7)); A = (uint8_t)((A << 1) | _c); setZN(A); }
cycles += 2;
nmi_pc = 0x81AC;
nmi_poll("b5_entry_8193");
P = (uint8_t)(P | 0x01);
cycles += 2;
nmi_pc = 0x81AD;
nmi_poll("b5_entry_8193");
{ uint8_t _m = 0x01; uint16_t _r = (uint16_t)A - _m - ((P & 1) ? 0 : 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0 : 0x01) | ((((A ^ _m) & (A ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x81AF;
nmi_poll("b5_entry_8193");
WR(0x0383, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x81B2;
nmi_poll("b5_entry_8193");
A = RD((uint16_t)(0x0345 + X)); setZN(A);
cycles += 4 + ((((0x345 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x81B5;
nmi_poll("b5_entry_8193");
WR(0x0380, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x81B8;
nmi_poll("b5_entry_8193");
A = RD((uint16_t)(0x0346 + X)); setZN(A);
cycles += 4 + ((((0x346 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x81BB;
nmi_poll("b5_entry_8193");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x81BC;
nmi_poll("b5_entry_8193");
{ uint8_t _m = 0x0F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x81BE;
nmi_poll("b5_entry_8193");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b5_L81C6(); }
nmi_pc = 0x81C0;
nmi_poll("b5_entry_8193");
{ uint8_t _v = (uint8_t)(RD((uint16_t)(0x0346 + X)) - 1); WR((uint16_t)(0x0346 + X), _v); setZN(_v); }
dmc_span(96);
cycles += 7;
nmi_pc = 0x81C3;
nmi_poll("b5_entry_8193");
nmi_poll("b5_entry_8193");
cycles += 3;
__attribute__((musttail)) return win_L81D4();
nmi_pc = 0x81C6;
nmi_poll("b5_entry_8193");
}
static void __attribute__((used)) b5_L81C6(void) {
nmi_pc = 0x81C6;
nmi_poll("b5_L81C6");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x81C7;
nmi_poll("b5_L81C6");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x81C8;
nmi_poll("b5_L81C6");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x81C9;
nmi_poll("b5_L81C6");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x81CA;
nmi_poll("b5_L81C6");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x81CB;
nmi_poll("b5_L81C6");
{ uint8_t _m = RD((uint16_t)(0x0346 + X)); A = (uint8_t)(A | _m); setZN(A); }
cycles += 4 + ((((0x346 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x81CE;
nmi_poll("b5_L81C6");
WR((uint16_t)(0x0346 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x81D1;
nmi_poll("b5_L81C6");
{ uint8_t _v = (uint8_t)(RD((uint16_t)(0x0347 + X)) + 1); WR((uint16_t)(0x0347 + X), _v); setZN(_v); }
dmc_span(96);
cycles += 7;
nmi_pc = 0x81D4;
nmi_poll("b5_L81C6");
b5_entry_81D4();
return;
}
static void __attribute__((used)) b5_entry_81D4(void) {
nmi_pc = 0x81D4;
nmi_poll("b5_entry_81D4");
A = RD((uint16_t)(0x0348 + X)); setZN(A);
cycles += 4 + ((((0x348 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x81D7;
nmi_poll("b5_entry_81D4");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x81D8;
nmi_poll("b5_entry_81D4");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b5_L81F9(); }
nmi_pc = 0x81DA;
nmi_poll("b5_entry_81D4");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x81DB;
nmi_poll("b5_entry_81D4");
A = RD((uint16_t)(0x8408 + Y)); setZN(A);
cycles += 4 + ((((0x8408 + Y) & 0xFF00) != 0x8400) ? 1 : 0);
nmi_pc = 0x81DE;
nmi_poll("b5_entry_81D4");
WR(0x00, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x81E1;
nmi_poll("b5_entry_81D4");
A = RD((uint16_t)(0x8409 + Y)); setZN(A);
cycles += 4 + ((((0x8409 + Y) & 0xFF00) != 0x8400) ? 1 : 0);
nmi_pc = 0x81E4;
nmi_poll("b5_entry_81D4");
WR(0x01, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x81E7;
nmi_poll("b5_entry_81D4");
Y = RD((uint16_t)(0x0347 + X)); setZN(Y);
cycles += 4 + ((((0x347 + X) & 0xFF00) != 0x300) ? 1 : 0);
nmi_pc = 0x81EA;
nmi_poll("b5_entry_81D4");
b5_L81EA();
return;
}
static void __attribute__((used)) b5_L81EA(void) {
b5_L81EA_top:;
nmi_pc = 0x81EA;
nmi_poll("b5_L81EA");
{ _cycpp = (uint16_t)(RD(0x0) | ((uint16_t)RD((uint16_t)(((0x0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x81EC;
nmi_poll("b5_L81EA");
{ uint8_t _m = 0xFF; uint8_t _r = (uint8_t)(A - _m); P = (uint8_t)((P & 0x7C) | (A >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x81EE;
nmi_poll("b5_L81EA");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b5_L81F8(); }
nmi_pc = 0x81F0;
nmi_poll("b5_L81EA");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x81F2;
nmi_poll("b5_L81EA");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x81F3;
nmi_poll("b5_L81EA");
WR((uint16_t)(0x0347 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x81F6;
nmi_poll("b5_L81EA");
cycles += 2;
nmi_pc = 0x81EA;
if (((P & 0x02))) { cycles += 1; nmi_poll("b5_L81EA"); goto b5_L81EA_top; }
nmi_pc = 0x81F8;
nmi_poll("b5_L81EA");
b5_L81F8();
return;
}
static void __attribute__((used)) b5_L81F8(void) {
nmi_pc = 0x81F8;
nmi_poll("b5_L81F8");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x81F9;
nmi_poll("b5_L81F8");
b5_L81F9();
return;
}
static void __attribute__((used)) b5_L81F9(void) {
nmi_pc = 0x81F9;
nmi_poll("b5_L81F9");
nmi_poll("b5_L81F9");
dmc_span(48); cycles += 6;
stk[S] = 0x81; S = (uint8_t)(S - 1);
stk[S] = 0xFB; S = (uint8_t)(S - 1);
win_L8013();
S = (uint8_t)(S + 2);
nmi_pc = 0x81FC;
nmi_poll("b5_L81F9");
dmc_span(48);
nmi_pc = 0x81FC;
nmi_poll("b5_L81F9");
cycles += 6;
return;
nmi_pc = 0x81FD;
nmi_poll("b5_L81F9");
}
static void __attribute__((used)) b5_entry_81FD(void) {
nmi_pc = 0x81FD;
nmi_poll("b5_entry_81FD");
A = RD(0x0315); setZN(A);
cycles += 4;
nmi_pc = 0x8200;
nmi_poll("b5_entry_81FD");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b5_L8206(); }
nmi_pc = 0x8202;
nmi_poll("b5_entry_81FD");
{ uint8_t _v = (uint8_t)(RD(0x0315) - 1); WR(0x0315, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x8205;
nmi_poll("b5_entry_81FD");
cycles += 6;
return;
nmi_pc = 0x8206;
nmi_poll("b5_entry_81FD");
}
static void __attribute__((used)) b5_L8206(void) {
nmi_pc = 0x8206;
nmi_poll("b5_L8206");
A = RD(0x0319); setZN(A);
cycles += 4;
nmi_pc = 0x8209;
nmi_poll("b5_L8206");
nmi_poll("b5_L8206");
dmc_span(48); cycles += 6;
stk[S] = 0x82; S = (uint8_t)(S - 1);
stk[S] = 0x0B; S = (uint8_t)(S - 1);
__attribute__((musttail)) return win_L80A8();
cycles += 2;
if ((!(P & 0x80))) { cycles += 2; __attribute__((musttail)) return b5_L8190(); }
nmi_pc = 0x820E;
nmi_poll("b5_L8206");
{ __attribute__((musttail)) return b5_L8206_KIL(); }
}
static void __attribute__((used)) b5_entry_8210(void) {
nmi_pc = 0x8210;
nmi_poll("b5_entry_8210");
Y = RD(0x0314); setZN(Y);
cycles += 4;
nmi_pc = 0x8213;
nmi_poll("b5_entry_8210");
{ uint8_t _v = (uint8_t)(RD(0x0314) + 1); WR(0x0314, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x8216;
nmi_poll("b5_entry_8210");
{ _cycpp = (uint16_t)(RD(0xE6) | ((uint16_t)RD((uint16_t)(((0xE6) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8218;
nmi_poll("b5_entry_8210");
{ uint8_t _m = 0xF8; uint8_t _r = (uint8_t)(A - _m); P = (uint8_t)((P & 0x7C) | (A >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x821A;
nmi_poll("b5_entry_8210");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b5_L8231(); }
nmi_pc = 0x821C;
nmi_poll("b5_entry_8210");
{ uint8_t _m = 0xF8; uint16_t _r = (uint16_t)A - _m - ((P & 1) ? 0 : 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0 : 0x01) | ((((A ^ _m) & (A ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x821E;
nmi_poll("b5_entry_8210");
nmi_poll("b5_entry_8210");
dmc_span(48); cycles += 6;
stk[S] = 0x82; S = (uint8_t)(S - 1);
stk[S] = 0x20; S = (uint8_t)(S - 1);
__attribute__((musttail)) return win_L80A8();
cycles += 2;
if (((P & 0x40))) { cycles += 2; __attribute__((musttail)) return b5_L81A5(); }
nmi_pc = 0x8223;
nmi_poll("b5_entry_8210");
{ uint8_t _v = RD((uint16_t)(0x82 + X)); uint8_t _c = (uint8_t)((P & 1) << 7); P = (uint8_t)((P & 0xFE) | (_v & 1)); _v = (uint8_t)(_c | (_v >> 1)); WR((uint16_t)(0x82 + X), _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x8225;
nmi_poll("b5_entry_8210");
{ uint8_t _m = RD(0xB083); A = (uint8_t)(A | _m); setZN(A); }
cycles += 4;
nmi_pc = 0x8228;
nmi_poll("b5_entry_8210");
cycles += 2;
cycles += 2;
{ __builtin_trap(); return; }
}
static void __attribute__((used)) b5_L8231(void) {
nmi_pc = 0x8231;
nmi_poll("b5_L8231");
nmi_poll("b5_L8231");
dmc_span(48); cycles += 6;
stk[S] = 0x82; S = (uint8_t)(S - 1);
stk[S] = 0x33; S = (uint8_t)(S - 1);
win_L8396();
S = (uint8_t)(S + 2);
nmi_pc = 0x8234;
nmi_poll("b5_L8231");
dmc_span(48);
nmi_pc = 0x8234;
nmi_poll("b5_L8231");
X = RD(0x0395); setZN(X);
cycles += 4;
nmi_pc = 0x8237;
nmi_poll("b5_L8231");
WR((uint16_t)(0x03C7 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x823A;
nmi_poll("b5_L8231");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x823B;
nmi_poll("b5_L8231");
WR((uint16_t)(0x03C6 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x823E;
nmi_poll("b5_L8231");
A = 0x82; setZN(A);
cycles += 2;
nmi_pc = 0x8240;
nmi_poll("b5_L8231");
WR((uint16_t)(0x03C3 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8243;
nmi_poll("b5_L8231");
A = RD(0x0318); setZN(A);
cycles += 4;
nmi_pc = 0x8246;
nmi_poll("b5_L8231");
WR((uint16_t)(0x03C5 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8249;
nmi_poll("b5_L8231");
A = RD(0x0317); setZN(A);
cycles += 4;
nmi_pc = 0x824C;
nmi_poll("b5_L8231");
WR((uint16_t)(0x03C4 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x824F;
nmi_poll("b5_L8231");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8251;
nmi_poll("b5_L8231");
WR((uint16_t)(0x03C8 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8254;
nmi_poll("b5_L8231");
{ uint8_t _v = (uint8_t)(RD(0x0317) + 1); WR(0x0317, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x8257;
nmi_poll("b5_L8231");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b5_L825C(); }
nmi_pc = 0x8259;
nmi_poll("b5_L8231");
{ uint8_t _v = (uint8_t)(RD(0x0318) + 1); WR(0x0318, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x825C;
nmi_poll("b5_L8231");
b5_L825C();
return;
}
static void __attribute__((used)) b5_L825C(void) {
nmi_pc = 0x825C;
nmi_poll("b5_L825C");
{ uint8_t _v = (uint8_t)(RD(0x031A) + 1); WR(0x031A, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x825F;
nmi_poll("b5_L825C");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x8260;
nmi_poll("b5_L825C");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x8261;
nmi_poll("b5_L825C");
{ uint8_t _m = 0x05; uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x8263;
nmi_poll("b5_L825C");
WR(0x0395, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8266;
nmi_poll("b5_L825C");
nmi_poll("b5_L825C");
dmc_span(48); cycles += 6;
stk[S] = 0x82; S = (uint8_t)(S - 1);
stk[S] = 0x68; S = (uint8_t)(S - 1);
win_L83A3();
S = (uint8_t)(S + 2);
nmi_pc = 0x8269;
nmi_poll("b5_L825C");
dmc_span(48);
nmi_pc = 0x8269;
nmi_poll("b5_L825C");
A = RD(0x0316); setZN(A);
cycles += 4;
nmi_pc = 0x826C;
nmi_poll("b5_L825C");
WR(0x0315, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x826F;
nmi_poll("b5_L825C");
cycles += 6;
return;
nmi_pc = 0x8270;
nmi_poll("b5_L825C");
}
static void __attribute__((used)) b5_entry_8270(void) {
nmi_pc = 0x8270;
nmi_poll("b5_entry_8270");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8272;
nmi_poll("b5_entry_8270");
WR(0x0313, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8275;
nmi_poll("b5_entry_8270");
cycles += 6;
return;
nmi_pc = 0x8276;
nmi_poll("b5_entry_8270");
}
static void __attribute__((used)) b5_entry_8276(void) {
nmi_pc = 0x8276;
nmi_poll("b5_entry_8276");
Y = RD(0x0314); setZN(Y);
cycles += 4;
nmi_pc = 0x8279;
nmi_poll("b5_entry_8276");
{ _cycpp = (uint16_t)(RD(0xE6) | ((uint16_t)RD((uint16_t)(((0xE6) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x827B;
nmi_poll("b5_entry_8276");
{ uint8_t _v = (uint8_t)(RD(0x0314) + 1); WR(0x0314, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x827E;
nmi_poll("b5_entry_8276");
stk[S] = A; S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x827F;
nmi_poll("b5_entry_8276");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x8280;
nmi_poll("b5_entry_8276");
{ uint8_t _m = RD(0x0317); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4;
nmi_pc = 0x8283;
nmi_poll("b5_entry_8276");
WR(0x0317, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8286;
nmi_poll("b5_entry_8276");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b5_L828B(); }
nmi_pc = 0x8288;
nmi_poll("b5_entry_8276");
{ uint8_t _v = (uint8_t)(RD(0x0318) + 1); WR(0x0318, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x828B;
nmi_poll("b5_entry_8276");
b5_L828B();
return;
}
static void __attribute__((used)) b5_L828B(void) {
nmi_pc = 0x828B;
nmi_poll("b5_L828B");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x828C;
nmi_poll("b5_L828B");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x828D;
nmi_poll("b5_L828B");
{ uint8_t _m = RD(0x031A); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4;
nmi_pc = 0x8290;
nmi_poll("b5_L828B");
WR(0x031A, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8293;
nmi_poll("b5_L828B");
nmi_poll("b5_L828B");
cycles += 3;
__attribute__((musttail)) return win_L8210();
nmi_pc = 0x8296;
nmi_poll("b5_L828B");
}
static void __attribute__((used)) b5_entry_8296(void) {
nmi_pc = 0x8296;
nmi_poll("b5_entry_8296");
A = 0x40; setZN(A);
cycles += 2;
nmi_pc = 0x8298;
nmi_poll("b5_entry_8296");
P = (uint8_t)(P | 0x01);
cycles += 2;
nmi_pc = 0x8299;
nmi_poll("b5_entry_8296");
{ uint8_t _m = RD(0x031A); uint16_t _r = (uint16_t)A - _m - ((P & 1) ? 0 : 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0 : 0x01) | ((((A ^ _m) & (A ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4;
nmi_pc = 0x829C;
nmi_poll("b5_entry_8296");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x829D;
nmi_poll("b5_entry_8296");
{ uint8_t _m = RD(0x0317); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4;
nmi_pc = 0x82A0;
nmi_poll("b5_entry_8296");
WR(0x0317, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x82A3;
nmi_poll("b5_entry_8296");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b5_L82A8(); }
nmi_pc = 0x82A5;
nmi_poll("b5_entry_8296");
{ uint8_t _v = (uint8_t)(RD(0x0318) + 1); WR(0x0318, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x82A8;
nmi_poll("b5_entry_8296");
b5_L82A8();
return;
}
static void __attribute__((used)) b5_L82A8(void) {
nmi_pc = 0x82A8;
nmi_poll("b5_L82A8");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x82AA;
nmi_poll("b5_L82A8");
WR(0x031A, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x82AD;
nmi_poll("b5_L82A8");
nmi_poll("b5_L82A8");
cycles += 3;
__attribute__((musttail)) return win_L8210();
nmi_pc = 0x82B0;
nmi_poll("b5_L82A8");
}
static void __attribute__((used)) b5_entry_82B0(void) {
nmi_pc = 0x82B0;
nmi_poll("b5_entry_82B0");
A = 0xC0; setZN(A);
cycles += 2;
nmi_pc = 0x82B2;
nmi_poll("b5_entry_82B0");
WR(0x0315, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x82B5;
nmi_poll("b5_entry_82B0");
A = RD(0x0316); setZN(A);
cycles += 4;
nmi_pc = 0x82B8;
nmi_poll("b5_entry_82B0");
WR(0x031C, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x82BB;
nmi_poll("b5_entry_82B0");
A = 0x03; setZN(A);
cycles += 2;
nmi_pc = 0x82BD;
nmi_poll("b5_entry_82B0");
WR(0x0316, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x82C0;
nmi_poll("b5_entry_82B0");
A = 0x83; setZN(A);
cycles += 2;
nmi_pc = 0x82C2;
nmi_poll("b5_entry_82B0");
WR(0x031B, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x82C5;
nmi_poll("b5_entry_82B0");
A = 0x01; setZN(A);
cycles += 2;
nmi_pc = 0x82C7;
nmi_poll("b5_entry_82B0");
WR(0x0319, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x82CA;
nmi_poll("b5_entry_82B0");
cycles += 6;
return;
nmi_pc = 0x82CB;
nmi_poll("b5_entry_82B0");
}
static void __attribute__((used)) b5_entry_82CB(void) {
nmi_pc = 0x82CB;
nmi_poll("b5_entry_82CB");
A = 0x3C; setZN(A);
cycles += 2;
nmi_pc = 0x82CD;
nmi_poll("b5_entry_82CB");
WR(0x0315, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x82D0;
nmi_poll("b5_entry_82CB");
cycles += 6;
return;
nmi_pc = 0x82D1;
nmi_poll("b5_entry_82CB");
}
static void __attribute__((used)) b5_entry_82D1(void) {
nmi_pc = 0x82D1;
nmi_poll("b5_entry_82D1");
Y = RD(0x0314); setZN(Y);
cycles += 4;
nmi_pc = 0x82D4;
nmi_poll("b5_entry_82D1");
{ _cycpp = (uint16_t)(RD(0xE6) | ((uint16_t)RD((uint16_t)(((0xE6) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x82D6;
nmi_poll("b5_entry_82D1");
{ uint8_t _v = (uint8_t)(RD(0x0314) + 1); WR(0x0314, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x82D9;
nmi_poll("b5_entry_82D1");
stk[S] = A; S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x82DA;
nmi_poll("b5_entry_82D1");
{ uint8_t _m = 0xC0; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x82DC;
nmi_poll("b5_entry_82D1");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x82DD;
nmi_poll("b5_entry_82D1");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x82DE;
nmi_poll("b5_entry_82D1");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x82DF;
nmi_poll("b5_entry_82D1");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x82E0;
nmi_poll("b5_entry_82D1");
{ uint8_t _m = 0x3F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x82E2;
nmi_poll("b5_entry_82D1");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x82E3;
nmi_poll("b5_entry_82D1");
{ uint8_t _m = 0x80; A = (uint8_t)(A | _m); setZN(A); }
cycles += 2;
nmi_pc = 0x82E5;
nmi_poll("b5_entry_82D1");
WR((uint16_t)(0x0348 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x82E8;
nmi_poll("b5_entry_82D1");
A = RD((uint16_t)(0x92C3 + Y)); setZN(A);
cycles += 4 + ((((0x92C3 + Y) & 0xFF00) != 0x9200) ? 1 : 0);
nmi_pc = 0x82EB;
nmi_poll("b5_entry_82D1");
WR((uint16_t)(0x0346 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x82EE;
nmi_poll("b5_entry_82D1");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x82F0;
nmi_poll("b5_entry_82D1");
WR((uint16_t)(0x0347 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x82F3;
nmi_poll("b5_entry_82D1");
nmi_poll("b5_entry_82D1");
cycles += 3;
__attribute__((musttail)) return win_L8210();
nmi_pc = 0x82F6;
nmi_poll("b5_entry_82D1");
}
static void __attribute__((used)) b5_entry_82F6(void) {
nmi_pc = 0x82F6;
nmi_poll("b5_entry_82F6");
Y = RD(0x0314); setZN(Y);
cycles += 4;
nmi_pc = 0x82F9;
nmi_poll("b5_entry_82F6");
{ _cycpp = (uint16_t)(RD(0xE6) | ((uint16_t)RD((uint16_t)(((0xE6) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x82FB;
nmi_poll("b5_entry_82F6");
{ uint8_t _v = (uint8_t)(RD(0x0314) + 1); WR(0x0314, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x82FE;
nmi_poll("b5_entry_82F6");
stk[S] = A; S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x82FF;
nmi_poll("b5_entry_82F6");
{ uint8_t _m = 0xC0; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8301;
nmi_poll("b5_entry_82F6");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8302;
nmi_poll("b5_entry_82F6");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8303;
nmi_poll("b5_entry_82F6");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x8304;
nmi_poll("b5_entry_82F6");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x8305;
nmi_poll("b5_entry_82F6");
{ uint8_t _m = 0x3F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8307;
nmi_poll("b5_entry_82F6");
WR((uint16_t)(0x0348 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x830A;
nmi_poll("b5_entry_82F6");
nmi_poll("b5_entry_82F6");
cycles += 3;
__attribute__((musttail)) return win_L8210();
nmi_pc = 0x830D;
nmi_poll("b5_entry_82F6");
}
static void __attribute__((used)) b5_entry_830D(void) {
nmi_pc = 0x830D;
nmi_poll("b5_entry_830D");
A = 0x40; setZN(A);
cycles += 2;
nmi_pc = 0x830F;
nmi_poll("b5_entry_830D");
P = (uint8_t)(P | 0x01);
cycles += 2;
nmi_pc = 0x8310;
nmi_poll("b5_entry_830D");
{ uint8_t _m = RD(0x031A); uint16_t _r = (uint16_t)A - _m - ((P & 1) ? 0 : 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0 : 0x01) | ((((A ^ _m) & (A ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4;
nmi_pc = 0x8313;
nmi_poll("b5_entry_830D");
P = (uint8_t)(P | 0x01);
cycles += 2;
nmi_pc = 0x8314;
nmi_poll("b5_entry_830D");
{ uint8_t _m = RD(0x0317); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4;
nmi_pc = 0x8317;
nmi_poll("b5_entry_830D");
WR(0x0317, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x831A;
nmi_poll("b5_entry_830D");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b5_L831F(); }
nmi_pc = 0x831C;
nmi_poll("b5_entry_830D");
{ uint8_t _v = (uint8_t)(RD(0x0318) + 1); WR(0x0318, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x831F;
nmi_poll("b5_entry_830D");
b5_L831F();
return;
}
static void __attribute__((used)) b5_L831F(void) {
nmi_pc = 0x831F;
nmi_poll("b5_L831F");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8321;
nmi_poll("b5_L831F");
WR(0x031A, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8324;
nmi_poll("b5_L831F");
nmi_poll("b5_L831F");
cycles += 3;
__attribute__((musttail)) return win_L8210();
nmi_pc = 0x8327;
nmi_poll("b5_L831F");
}
static void __attribute__((used)) b5_entry_8327(void) {
nmi_pc = 0x8327;
nmi_poll("b5_entry_8327");
X = RD(0x0395); setZN(X);
cycles += 4;
nmi_pc = 0x832A;
nmi_poll("b5_entry_8327");
A = 0x88; setZN(A);
cycles += 2;
nmi_pc = 0x832C;
nmi_poll("b5_entry_8327");
WR((uint16_t)(0x03C3 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x832F;
nmi_poll("b5_entry_8327");
A = RD(0x031B); setZN(A);
cycles += 4;
nmi_pc = 0x8332;
nmi_poll("b5_entry_8327");
WR((uint16_t)(0x03C4 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8335;
nmi_poll("b5_entry_8327");
A = 0x22; setZN(A);
cycles += 2;
nmi_pc = 0x8337;
nmi_poll("b5_entry_8327");
WR((uint16_t)(0x03C5 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x833A;
nmi_poll("b5_entry_8327");
A = 0xFA; setZN(A);
cycles += 2;
nmi_pc = 0x833C;
nmi_poll("b5_entry_8327");
WR((uint16_t)(0x03C6 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x833F;
nmi_poll("b5_entry_8327");
WR((uint16_t)(0x03C7 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8342;
nmi_poll("b5_entry_8327");
WR((uint16_t)(0x03C8 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8345;
nmi_poll("b5_entry_8327");
WR((uint16_t)(0x03C9 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8348;
nmi_poll("b5_entry_8327");
WR((uint16_t)(0x03CA + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x834B;
nmi_poll("b5_entry_8327");
WR((uint16_t)(0x03CB + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x834E;
nmi_poll("b5_entry_8327");
WR((uint16_t)(0x03CC + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8351;
nmi_poll("b5_entry_8327");
WR((uint16_t)(0x03CD + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8354;
nmi_poll("b5_entry_8327");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8356;
nmi_poll("b5_entry_8327");
WR((uint16_t)(0x03CE + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8359;
nmi_poll("b5_entry_8327");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x835A;
nmi_poll("b5_entry_8327");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x835B;
nmi_poll("b5_entry_8327");
{ uint8_t _m = 0x0B; uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x835D;
nmi_poll("b5_entry_8327");
WR(0x0395, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8360;
nmi_poll("b5_entry_8327");
X = RD(0x031B); setZN(X);
cycles += 4;
nmi_pc = 0x8363;
nmi_poll("b5_entry_8327");
X = (uint8_t)(X + 1); setZN(X);
cycles += 2;
nmi_pc = 0x8364;
nmi_poll("b5_entry_8327");
{ uint8_t _m = 0x9D; uint8_t _r = (uint8_t)(X - _m); P = (uint8_t)((P & 0x7C) | (X >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x8366;
nmi_poll("b5_entry_8327");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b5_L838F(); }
nmi_pc = 0x8368;
nmi_poll("b5_entry_8327");
A = RD(0x0314); setZN(A);
cycles += 4;
nmi_pc = 0x836B;
nmi_poll("b5_entry_8327");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x836C;
nmi_poll("b5_entry_8327");
{ uint8_t _m = RD(0xE6); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x836E;
nmi_poll("b5_entry_8327");
WR(0xE6, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8370;
nmi_poll("b5_entry_8327");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b5_L8374(); }
nmi_pc = 0x8372;
nmi_poll("b5_entry_8327");
{ uint8_t _v = (uint8_t)(RD(0xE7) + 1); WR(0xE7, _v); setZN(_v); }
dmc_span(24);
cycles += 5;
nmi_pc = 0x8374;
nmi_poll("b5_entry_8327");
b5_L8374();
return;
}
static void __attribute__((used)) b5_L8374(void) {
nmi_pc = 0x8374;
nmi_poll("b5_L8374");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8376;
nmi_poll("b5_L8374");
WR(0x0319, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8379;
nmi_poll("b5_L8374");
WR(0x031A, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x837C;
nmi_poll("b5_L8374");
WR(0x0314, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x837F;
nmi_poll("b5_L8374");
A = 0x22; setZN(A);
cycles += 2;
nmi_pc = 0x8381;
nmi_poll("b5_L8374");
WR(0x0318, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8384;
nmi_poll("b5_L8374");
A = 0x83; setZN(A);
cycles += 2;
nmi_pc = 0x8386;
nmi_poll("b5_L8374");
WR(0x0317, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8389;
nmi_poll("b5_L8374");
A = RD(0x031C); setZN(A);
cycles += 4;
nmi_pc = 0x838C;
nmi_poll("b5_L8374");
WR(0x0316, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x838F;
nmi_poll("b5_L8374");
b5_L838F();
return;
}
static void __attribute__((used)) b5_L838F(void) {
nmi_pc = 0x838F;
nmi_poll("b5_L838F");
WR(0x031B, X);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8392;
nmi_poll("b5_L838F");
nmi_poll("b5_L838F");
dmc_span(48); cycles += 6;
stk[S] = 0x83; S = (uint8_t)(S - 1);
stk[S] = 0x94; S = (uint8_t)(S - 1);
win_L83A3();
S = (uint8_t)(S + 2);
nmi_pc = 0x8395;
nmi_poll("b5_L838F");
dmc_span(48);
nmi_pc = 0x8395;
nmi_poll("b5_L838F");
cycles += 6;
return;
nmi_pc = 0x8396;
nmi_poll("b5_L838F");
}
static void __attribute__((used)) b5_entry_8396(void) {
nmi_pc = 0x8396;
nmi_poll("b5_entry_8396");
{ uint8_t _m = 0x20; uint8_t _r = (uint8_t)(A - _m); P = (uint8_t)((P & 0x7C) | (A >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x8398;
nmi_poll("b5_entry_8396");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b5_L83A0(); }
nmi_pc = 0x839A;
nmi_poll("b5_entry_8396");
{ uint8_t _m = 0x40; uint8_t _r = (uint8_t)(A - _m); P = (uint8_t)((P & 0x7C) | (A >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x839C;
nmi_poll("b5_entry_8396");
cycles += 2;
if (((P & 0x01))) { cycles += 1; __attribute__((musttail)) return b5_L83A0(); }
nmi_pc = 0x839E;
nmi_poll("b5_entry_8396");
{ uint8_t _m = 0x60; uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x83A0;
nmi_poll("b5_entry_8396");
b5_L83A0();
return;
}
static void __attribute__((used)) b5_L83A0(void) {
nmi_pc = 0x83A0;
nmi_poll("b5_L83A0");
Y = 0xFA; setZN(Y);
cycles += 2;
nmi_pc = 0x83A2;
nmi_poll("b5_L83A0");
cycles += 6;
return;
nmi_pc = 0x83A3;
nmi_poll("b5_L83A0");
}
static void __attribute__((used)) b5_entry_83A3(void) {
nmi_pc = 0x83A3;
nmi_poll("b5_entry_83A3");
A = RD(0x0387); setZN(A);
cycles += 4;
nmi_pc = 0x83A6;
nmi_poll("b5_entry_83A3");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b5_L83B3(); }
nmi_pc = 0x83A8;
nmi_poll("b5_entry_83A3");
A = 0x03; setZN(A);
cycles += 2;
nmi_pc = 0x83AA;
nmi_poll("b5_entry_83A3");
WR(0x2C, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x83AC;
nmi_poll("b5_entry_83A3");
A = 0xC3; setZN(A);
cycles += 2;
nmi_pc = 0x83AE;
nmi_poll("b5_entry_83A3");
WR(0x2B, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x83B0;
nmi_poll("b5_entry_83A3");
{ uint8_t _v = (uint8_t)(RD(0x0387) + 1); WR(0x0387, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x83B3;
nmi_poll("b5_entry_83A3");
b5_L83B3();
return;
}
static void __attribute__((used)) b5_L83B3(void) {
nmi_pc = 0x83B3;
nmi_poll("b5_L83B3");
cycles += 6;
return;
nmi_pc = 0x83B4;
nmi_poll("b5_L83B3");
}
static void __attribute__((used)) b5_entry_83B4(void) {
nmi_pc = 0x83B4;
nmi_poll("b5_entry_83B4");
A = RD(0x0394); setZN(A);
cycles += 4;
nmi_pc = 0x83B7;
nmi_poll("b5_entry_83B4");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x83B8;
nmi_poll("b5_entry_83B4");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x83B9;
nmi_poll("b5_entry_83B4");
A = RD((uint16_t)(0x92D0 + X)); setZN(A);
cycles += 4 + ((((0x92D0 + X) & 0xFF00) != 0x9200) ? 1 : 0);
nmi_pc = 0x83BC;
nmi_poll("b5_entry_83B4");
WR(0xE6, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x83BE;
nmi_poll("b5_entry_83B4");
A = RD((uint16_t)(0x92D1 + X)); setZN(A);
cycles += 4 + ((((0x92D1 + X) & 0xFF00) != 0x9200) ? 1 : 0);
nmi_pc = 0x83C1;
nmi_poll("b5_entry_83B4");
WR(0xE7, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x83C3;
nmi_poll("b5_entry_83B4");
Y = 0x00; setZN(Y);
cycles += 2;
nmi_pc = 0x83C5;
nmi_poll("b5_entry_83B4");
WR(0x0314, Y);
dmc_span(8);
cycles += 4;
nmi_pc = 0x83C8;
nmi_poll("b5_entry_83B4");
WR(0x0319, Y);
dmc_span(8);
cycles += 4;
nmi_pc = 0x83CB;
nmi_poll("b5_entry_83B4");
WR(0x0315, Y);
dmc_span(8);
cycles += 4;
nmi_pc = 0x83CE;
nmi_poll("b5_entry_83B4");
WR(0x031A, Y);
dmc_span(8);
cycles += 4;
nmi_pc = 0x83D1;
nmi_poll("b5_entry_83B4");
{ uint8_t _v = (uint8_t)(RD(0x0313) + 1); WR(0x0313, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x83D4;
nmi_poll("b5_entry_83B4");
A = 0x22; setZN(A);
cycles += 2;
nmi_pc = 0x83D6;
nmi_poll("b5_entry_83B4");
WR(0x0318, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x83D9;
nmi_poll("b5_entry_83B4");
A = 0x83; setZN(A);
cycles += 2;
nmi_pc = 0x83DB;
nmi_poll("b5_entry_83B4");
WR(0x0317, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x83DE;
nmi_poll("b5_entry_83B4");
cycles += 6;
return;
nmi_pc = 0x83DF;
nmi_poll("b5_entry_83B4");
}
static void __attribute__((used)) b5_entry_BFB3(void) {
nmi_pc = 0xBFB3;
nmi_poll("b5_entry_BFB3");
nmi_poll("b5_entry_BFB3");
dmc_span(48); cycles += 6;
stk[S] = 0xBF; S = (uint8_t)(S - 1);
stk[S] = 0xB5; S = (uint8_t)(S - 1);
__attribute__((musttail)) return win_L80A8();
cycles += 7;
{ __builtin_trap(); return; }
nmi_pc = 0xBFB7;
nmi_poll("b5_entry_BFB3");
}
static void __attribute__((used)) b5_L81A5(void) {
nmi_pc = 0x81A5;
nmi_poll("b5_L81A5");
cycles += 7;
{ __builtin_trap(); return; }
nmi_pc = 0x81A6;
nmi_poll("b5_L81A5");
}
static void b5_L8206_KIL(void) { __builtin_trap(); }
#ifndef WIN_L800F_DEF
#define WIN_L800F_DEF 1
static void win_L800F(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_entry_800F();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8013_DEF
#define WIN_L8013_DEF 1
static void win_L8013(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_L8013();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8025_DEF
#define WIN_L8025_DEF 1
static void win_L8025(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_entry_8025();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L80A8_DEF
#define WIN_L80A8_DEF 1
static void win_L80A8(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_L80A8();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L80BE_DEF
#define WIN_L80BE_DEF 1
static void win_L80BE(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x4: __attribute__((musttail)) return b4_L80BE();
case 0x5: __attribute__((musttail)) return b5_entry_80BE();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L80D6_DEF
#define WIN_L80D6_DEF 1
static void win_L80D6(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_L80D6();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L80DD_DEF
#define WIN_L80DD_DEF 1
static void win_L80DD(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_L80DD();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8126_DEF
#define WIN_L8126_DEF 1
static void win_L8126(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_entry_8126();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8139_DEF
#define WIN_L8139_DEF 1
static void win_L8139(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_entry_8139();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L815D_DEF
#define WIN_L815D_DEF 1
static void win_L815D(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_L815D();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8176_DEF
#define WIN_L8176_DEF 1
static void win_L8176(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_entry_8176();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8193_DEF
#define WIN_L8193_DEF 1
static void win_L8193(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_entry_8193();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L81D4_DEF
#define WIN_L81D4_DEF 1
static void win_L81D4(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_entry_81D4();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L81FD_DEF
#define WIN_L81FD_DEF 1
static void win_L81FD(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x4: __attribute__((musttail)) return b4_L81FD();
case 0x5: __attribute__((musttail)) return b5_entry_81FD();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8210_DEF
#define WIN_L8210_DEF 1
static void win_L8210(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_entry_8210();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8396_DEF
#define WIN_L8396_DEF 1
static void win_L8396(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_entry_8396();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L83A3_DEF
#define WIN_L83A3_DEF 1
static void win_L83A3(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_entry_83A3();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L83B4_DEF
#define WIN_L83B4_DEF 1
static void win_L83B4(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x5: __attribute__((musttail)) return b5_entry_83B4();
default: __builtin_trap();
}
}
#endif
static void b5_vec_000E(void) {
uint16_t _v = (uint16_t)(RD(0x000E) | ((uint16_t)RD(0x000F) << 8));
switch (_v) {
case 0x8003: b5_entry_8003(); break;
case 0x8006: b5_entry_8006(); break;
case 0x8009: b5_entry_8009(); break;
case 0x800C: b5_entry_800C(); break;
case 0x8210: b5_entry_8210(); break;
case 0x8270: b5_entry_8270(); break;
case 0x8276: b5_entry_8276(); break;
case 0x8296: b5_entry_8296(); break;
case 0x82B0: b5_entry_82B0(); break;
case 0x82CB: b5_entry_82CB(); break;
case 0x82D1: b5_entry_82D1(); break;
case 0x82F6: b5_entry_82F6(); break;
case 0x830D: b5_entry_830D(); break;
case 0x8327: b5_entry_8327(); break;
case 0x8000: b5_entry_8000(); break;
default: { printf("VECUNK %s _v=%04X wall=%llu\n", __func__, (unsigned)_v, (unsigned long long)wall_no); __builtin_trap(); }
}
}

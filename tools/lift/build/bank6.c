#include "runtime.h"
static void b6_L8061(void);
static void b6_L8095(void);
static void b6_L80A3(void);
static void b6_L80B2(void);
static void b6_L80F2(void);
static void b6_L8136(void);
static void b6_L8143(void);
static void b6_L8181(void);
static void b6_L818E(void);
static void b6_L81B5(void);
static void b6_L81C8(void);
static void b6_L81D7(void);
static void b6_L81E5(void);
static void b6_L8257(void);
static void b6_L8265(void);
static void b6_L8279(void);
static void b6_L827E(void);
static void b6_L8287(void);
static void b6_L828D(void);
static void b6_L8296(void);
static void b6_L829F(void);
static void b6_L82A7(void);
static void b6_entry_8000(void);
static void b6_entry_8006(void);
static void b6_entry_805C(void);
static void b6_entry_807F(void);
static void b6_entry_812A(void);
static void b6_entry_8157(void);
static void b6_entry_8166(void);
static void b6_entry_8171(void);
static void b6_entry_81A4(void);
static void b6_entry_8222(void);
static void b6_entry_82BE(void);
static void b6_entry_BFB3(void);
static void b3_L812A(void);
static void b4_L8006(void);
static void b4_L81C8(void);
static void b4_L82BE(void);
static void b5_entry_8006(void);
static void b6_L8061(void);
static void b6_L818E(void);
static void b6_L81B5(void);
static void b6_L81C8(void);
static void b6_L81D7(void);
static void b6_L81E5(void);
static void b6_L8265(void);
static void b6_entry_8006(void);
static void b6_entry_805C(void);
static void b6_entry_807F(void);
static void b6_entry_812A(void);
static void b6_entry_8157(void);
static void b6_entry_8166(void);
static void b6_entry_8171(void);
static void b6_entry_81A4(void);
static void b6_entry_82BE(void);
static void b7_entry_FFDA(void);
static void win_L8006(void);
static void win_L805C(void);
static void win_L8061(void);
static void win_L807F(void);
static void win_L812A(void);
static void win_L8157(void);
static void win_L8166(void);
static void win_L8171(void);
static void win_L818E(void);
static void win_L81A4(void);
static void win_L81B5(void);
static void win_L81C8(void);
static void win_L81D7(void);
static void win_L81E5(void);
static void win_L8265(void);
static void win_L82BE(void);
static void b6_vec_000E(void);
static void b6_L8003(void);
static void b6_L8009(void);
static void b6_L800C(void);
static void b6_L8210(void);
static void b6_L8270(void);
static void b6_L8276(void);
static void b6_L8296(void);
static void b6_L82B0(void);
static void b6_L82CB(void);
static void b6_L82D1(void);
static void b6_L82F6(void);
static void b6_L830D(void);
static void b6_L8327(void);
static void b6_entry_8000(void);
static void b6_entry_8006(void);
static void __attribute__((used)) b6_entry_8000(void) {
nmi_pc = 0x8000;
nmi_poll("b6_entry_8000");
nmi_poll("b6_entry_8000");
cycles += 3;
__attribute__((musttail)) return win_L8006();
nmi_pc = 0x8003;
nmi_poll("b6_entry_8000");
}
static void __attribute__((used)) b6_entry_8006(void) {
nmi_pc = 0x8006;
nmi_poll("b6_entry_8006");
nmi_poll("b6_entry_8006");
dmc_span(48); cycles += 6;
stk[S] = 0x80; S = (uint8_t)(S - 1);
stk[S] = 0x08; S = (uint8_t)(S - 1);
win_L8157();
S = (uint8_t)(S + 2);
nmi_pc = 0x8009;
nmi_poll("b6_entry_8006");
dmc_span(48);
nmi_pc = 0x8009;
nmi_poll("b6_entry_8006");
A = RD(0x0394); setZN(A);
cycles += 4;
nmi_pc = 0x800C;
nmi_poll("b6_entry_8006");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x800D;
nmi_poll("b6_entry_8006");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x800E;
nmi_poll("b6_entry_8006");
A = RD((uint16_t)(0x82D4 + X)); setZN(A);
cycles += 4 + ((((0x82D4 + X) & 0xFF00) != 0x8200) ? 1 : 0);
nmi_pc = 0x8011;
nmi_poll("b6_entry_8006");
WR(0x00, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8013;
nmi_poll("b6_entry_8006");
A = RD((uint16_t)(0x82D5 + X)); setZN(A);
cycles += 4 + ((((0x82D5 + X) & 0xFF00) != 0x8200) ? 1 : 0);
nmi_pc = 0x8016;
nmi_poll("b6_entry_8006");
WR(0x01, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8018;
nmi_poll("b6_entry_8006");
Y = 0x00; setZN(Y);
cycles += 2;
nmi_pc = 0x801A;
nmi_poll("b6_entry_8006");
{ _cycpp = (uint16_t)(RD(0x0) | ((uint16_t)RD((uint16_t)(((0x0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x801C;
nmi_poll("b6_entry_8006");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x801D;
nmi_poll("b6_entry_8006");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x801E;
nmi_poll("b6_entry_8006");
{ uint8_t _m = 0x1F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8020;
nmi_poll("b6_entry_8006");
WR(0x59, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8022;
nmi_poll("b6_entry_8006");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x8023;
nmi_poll("b6_entry_8006");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8024;
nmi_poll("b6_entry_8006");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8025;
nmi_poll("b6_entry_8006");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8026;
nmi_poll("b6_entry_8006");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8027;
nmi_poll("b6_entry_8006");
{ uint8_t _m = 0x0E; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8029;
nmi_poll("b6_entry_8006");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x802A;
nmi_poll("b6_entry_8006");
A = RD((uint16_t)(0x8B71 + X)); setZN(A);
cycles += 4 + ((((0x8B71 + X) & 0xFF00) != 0x8B00) ? 1 : 0);
nmi_pc = 0x802D;
nmi_poll("b6_entry_8006");
WR(0x02, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x802F;
nmi_poll("b6_entry_8006");
A = RD((uint16_t)(0x8B72 + X)); setZN(A);
cycles += 4 + ((((0x8B72 + X) & 0xFF00) != 0x8B00) ? 1 : 0);
nmi_pc = 0x8032;
nmi_poll("b6_entry_8006");
WR(0x03, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8034;
nmi_poll("b6_entry_8006");
A = RD((uint16_t)(0x8B77 + X)); setZN(A);
cycles += 4 + ((((0x8B77 + X) & 0xFF00) != 0x8B00) ? 1 : 0);
nmi_pc = 0x8037;
nmi_poll("b6_entry_8006");
WR(0x04, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8039;
nmi_poll("b6_entry_8006");
A = RD((uint16_t)(0x8B78 + X)); setZN(A);
cycles += 4 + ((((0x8B78 + X) & 0xFF00) != 0x8B00) ? 1 : 0);
nmi_pc = 0x803C;
nmi_poll("b6_entry_8006");
WR(0x05, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x803E;
nmi_poll("b6_entry_8006");
{ _cycpp = (uint16_t)(RD(0x0) | ((uint16_t)RD((uint16_t)(((0x0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8040;
nmi_poll("b6_entry_8006");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8041;
nmi_poll("b6_entry_8006");
WR(0x07, Y);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8043;
nmi_poll("b6_entry_8006");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x8044;
nmi_poll("b6_entry_8006");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8045;
nmi_poll("b6_entry_8006");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8046;
nmi_poll("b6_entry_8006");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8047;
nmi_poll("b6_entry_8006");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8048;
nmi_poll("b6_entry_8006");
WR(0x0337, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x804B;
nmi_poll("b6_entry_8006");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x804C;
nmi_poll("b6_entry_8006");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x804D;
nmi_poll("b6_entry_8006");
{ uint8_t _m = 0xFF; A = (uint8_t)(A ^ _m); setZN(A); }
cycles += 2;
nmi_pc = 0x804F;
nmi_poll("b6_entry_8006");
{ uint8_t _m = 0x41; uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x8051;
nmi_poll("b6_entry_8006");
WR(0x000E, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8053;
nmi_poll("b6_entry_8006");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x8054;
nmi_poll("b6_entry_8006");
{ uint8_t _m = 0x0F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8056;
nmi_poll("b6_entry_8006");
WR(0x0338, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8059;
nmi_poll("b6_entry_8006");
nmi_poll("b6_entry_8006");
dmc_span(48); cycles += 6;
stk[S] = 0x80; S = (uint8_t)(S - 1);
stk[S] = 0x5B; S = (uint8_t)(S - 1);
win_L81D7();
S = (uint8_t)(S + 2);
nmi_pc = 0x805C;
nmi_poll("b6_entry_8006");
dmc_span(48);
nmi_pc = 0x805C;
nmi_poll("b6_entry_8006");
b6_entry_805C();
return;
}
static void __attribute__((used)) b6_entry_805C(void) {
nmi_pc = 0x805C;
nmi_poll("b6_entry_805C");
A = RD(0x0337); setZN(A);
cycles += 4;
nmi_pc = 0x805F;
nmi_poll("b6_entry_805C");
WR(0x06, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8061;
nmi_poll("b6_entry_805C");
b6_L8061();
return;
}
static void __attribute__((used)) b6_L8061(void) {
nmi_pc = 0x8061;
nmi_poll("b6_L8061");
Y = RD(0x07); setZN(Y);
cycles += 3;
nmi_pc = 0x8063;
nmi_poll("b6_L8061");
{ uint8_t _v = (uint8_t)(RD(0x07) + 1); WR(0x07, _v); setZN(_v); }
dmc_span(24);
cycles += 5;
nmi_pc = 0x8065;
nmi_poll("b6_L8061");
{ _cycpp = (uint16_t)(RD(0x0) | ((uint16_t)RD((uint16_t)(((0x0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8067;
nmi_poll("b6_L8061");
stk[S] = A; S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8068;
nmi_poll("b6_L8061");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x8069;
nmi_poll("b6_L8061");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x806A;
nmi_poll("b6_L8061");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x806B;
nmi_poll("b6_L8061");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x806C;
nmi_poll("b6_L8061");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x806D;
nmi_poll("b6_L8061");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x806E;
nmi_poll("b6_L8061");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x806F;
nmi_poll("b6_L8061");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x8070;
nmi_poll("b6_L8061");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x8071;
nmi_poll("b6_L8061");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x8072;
nmi_poll("b6_L8061");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x8073;
nmi_poll("b6_L8061");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x8074;
nmi_poll("b6_L8061");
{ uint8_t _m = RD(0x02); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x8076;
nmi_poll("b6_L8061");
WR(0x08, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8078;
nmi_poll("b6_L8061");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x8079;
nmi_poll("b6_L8061");
{ uint8_t _m = RD(0x03); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x807B;
nmi_poll("b6_L8061");
WR(0x09, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x807D;
nmi_poll("b6_L8061");
Y = 0x00; setZN(Y);
cycles += 2;
nmi_pc = 0x807F;
nmi_poll("b6_L8061");
b6_entry_807F();
return;
}
static void __attribute__((used)) b6_entry_807F(void) {
b6_entry_807F_top:;
nmi_pc = 0x807F;
nmi_poll("b6_entry_807F");
{ _cycpp = (uint16_t)(RD(0x8) | ((uint16_t)RD((uint16_t)(((0x8) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8081;
nmi_poll("b6_entry_807F");
WR(0x2007, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8084;
nmi_poll("b6_entry_807F");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8085;
nmi_poll("b6_entry_807F");
{ uint8_t _m = 0x08; uint8_t _r = (uint8_t)(Y - _m); P = (uint8_t)((P & 0x7C) | (Y >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x8087;
nmi_poll("b6_entry_807F");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b6_L8095(); }
nmi_pc = 0x8089;
nmi_poll("b6_entry_807F");
{ uint8_t _m = 0x04; uint8_t _r = (uint8_t)(Y - _m); P = (uint8_t)((P & 0x7C) | (Y >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x808B;
nmi_poll("b6_entry_807F");
cycles += 2;
nmi_pc = 0x807F;
if ((!(P & 0x02))) { cycles += 1; nmi_poll("b6_entry_807F"); goto b6_entry_807F_top; }
nmi_pc = 0x808D;
nmi_poll("b6_entry_807F");
A = 0x20; setZN(A);
cycles += 2;
nmi_pc = 0x808F;
nmi_poll("b6_entry_807F");
nmi_poll("b6_entry_807F");
dmc_span(48); cycles += 6;
stk[S] = 0x80; S = (uint8_t)(S - 1);
stk[S] = 0x91; S = (uint8_t)(S - 1);
win_L81B5();
S = (uint8_t)(S + 2);
nmi_pc = 0x8092;
nmi_poll("b6_entry_807F");
dmc_span(48);
nmi_pc = 0x8092;
nmi_poll("b6_entry_807F");
nmi_poll("b6_entry_807F");
cycles += 3;
__attribute__((musttail)) return win_L807F();
nmi_pc = 0x8095;
nmi_poll("b6_entry_807F");
}
static void __attribute__((used)) b6_L8095(void) {
nmi_pc = 0x8095;
nmi_poll("b6_L8095");
nmi_poll("b6_L8095");
dmc_span(48); cycles += 6;
stk[S] = 0x80; S = (uint8_t)(S - 1);
stk[S] = 0x97; S = (uint8_t)(S - 1);
win_L81E5();
S = (uint8_t)(S + 2);
nmi_pc = 0x8098;
nmi_poll("b6_L8095");
dmc_span(48);
nmi_pc = 0x8098;
nmi_poll("b6_L8095");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x8099;
nmi_poll("b6_L8095");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x809A;
nmi_poll("b6_L8095");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x809B;
nmi_poll("b6_L8095");
{ _cycpp = (uint16_t)(RD(0x4) | ((uint16_t)RD((uint16_t)(((0x4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x809D;
nmi_poll("b6_L8095");
cycles += 2;
if (((P & 0x01))) { cycles += 1; __attribute__((musttail)) return b6_L80A3(); }
nmi_pc = 0x809F;
nmi_poll("b6_L8095");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x80A0;
nmi_poll("b6_L8095");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x80A1;
nmi_poll("b6_L8095");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x80A2;
nmi_poll("b6_L8095");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x80A3;
nmi_poll("b6_L8095");
b6_L80A3();
return;
}
static void __attribute__((used)) b6_L80A3(void) {
nmi_pc = 0x80A3;
nmi_poll("b6_L80A3");
{ uint8_t _m = 0x0F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x80A5;
nmi_poll("b6_L80A3");
Y = 0xF0; setZN(Y);
cycles += 2;
nmi_pc = 0x80A7;
nmi_poll("b6_L80A3");
{ uint8_t _m = RD(0x0389); P = (uint8_t)((P & 0x3D) | (_m & 0xC0) | (((A & _m) == 0) ? 0x02 : 0)); }
cycles += 4;
nmi_pc = 0x80AA;
nmi_poll("b6_L80A3");
cycles += 2;
if ((!(P & 0x80))) { cycles += 1; __attribute__((musttail)) return b6_L80B2(); }
nmi_pc = 0x80AC;
nmi_poll("b6_L80A3");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x80AD;
nmi_poll("b6_L80A3");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x80AE;
nmi_poll("b6_L80A3");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x80AF;
nmi_poll("b6_L80A3");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x80B0;
nmi_poll("b6_L80A3");
Y = 0x0F; setZN(Y);
cycles += 2;
nmi_pc = 0x80B2;
nmi_poll("b6_L80A3");
b6_L80B2();
return;
}
static void __attribute__((used)) b6_L80B2(void) {
nmi_pc = 0x80B2;
nmi_poll("b6_L80B2");
WR(0x033A, Y);
dmc_span(8);
cycles += 4;
nmi_pc = 0x80B5;
nmi_poll("b6_L80B2");
{ uint8_t _m = RD(0x0389); P = (uint8_t)((P & 0x3D) | (_m & 0xC0) | (((A & _m) == 0) ? 0x02 : 0)); }
cycles += 4;
nmi_pc = 0x80B8;
nmi_poll("b6_L80B2");
cycles += 2;
if (((P & 0x40))) { cycles += 1; __attribute__((musttail)) return b6_L80F2(); }
nmi_pc = 0x80BA;
nmi_poll("b6_L80B2");
nmi_poll("b6_L80B2");
dmc_span(48); cycles += 6;
stk[S] = 0x80; S = (uint8_t)(S - 1);
stk[S] = 0xBC; S = (uint8_t)(S - 1);
win_L81A4();
S = (uint8_t)(S + 2);
nmi_pc = 0x80BD;
nmi_poll("b6_L80B2");
dmc_span(48);
nmi_pc = 0x80BD;
nmi_poll("b6_L80B2");
WR(0x0339, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x80C0;
nmi_poll("b6_L80B2");
A = RD(0x2007); setZN(A);
cycles += 4;
nmi_pc = 0x80C3;
nmi_poll("b6_L80B2");
A = RD(0x2007); setZN(A);
cycles += 4;
nmi_pc = 0x80C6;
nmi_poll("b6_L80B2");
X = RD(0x2002); setZN(X);
cycles += 4;
nmi_pc = 0x80C9;
nmi_poll("b6_L80B2");
X = RD(0x0D); setZN(X);
cycles += 3;
nmi_pc = 0x80CB;
nmi_poll("b6_L80B2");
WR(0x2006, X);
dmc_span(8);
cycles += 4;
nmi_pc = 0x80CE;
nmi_poll("b6_L80B2");
X = RD(0x0C); setZN(X);
cycles += 3;
nmi_pc = 0x80D0;
nmi_poll("b6_L80B2");
WR(0x2006, X);
dmc_span(8);
cycles += 4;
nmi_pc = 0x80D3;
nmi_poll("b6_L80B2");
X = RD(0x2007); setZN(X);
cycles += 4;
nmi_pc = 0x80D6;
nmi_poll("b6_L80B2");
{ uint8_t _m = RD(0x2007); A = (uint8_t)(A | _m); setZN(A); }
cycles += 4;
nmi_pc = 0x80D9;
nmi_poll("b6_L80B2");
{ uint8_t _m = RD(0x033A); A = (uint8_t)(A & _m); setZN(A); }
cycles += 4;
nmi_pc = 0x80DC;
nmi_poll("b6_L80B2");
{ uint8_t _m = RD(0x0339); A = (uint8_t)(A | _m); setZN(A); }
cycles += 4;
nmi_pc = 0x80DF;
nmi_poll("b6_L80B2");
X = RD(0x2002); setZN(X);
cycles += 4;
nmi_pc = 0x80E2;
nmi_poll("b6_L80B2");
X = RD(0x0D); setZN(X);
cycles += 3;
nmi_pc = 0x80E4;
nmi_poll("b6_L80B2");
WR(0x2006, X);
dmc_span(8);
cycles += 4;
nmi_pc = 0x80E7;
nmi_poll("b6_L80B2");
X = RD(0x0C); setZN(X);
cycles += 3;
nmi_pc = 0x80E9;
nmi_poll("b6_L80B2");
WR(0x2006, X);
dmc_span(8);
cycles += 4;
nmi_pc = 0x80EC;
nmi_poll("b6_L80B2");
WR(0x2007, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x80EF;
nmi_poll("b6_L80B2");
nmi_poll("b6_L80B2");
cycles += 3;
__attribute__((musttail)) return win_L812A();
nmi_pc = 0x80F2;
nmi_poll("b6_L80B2");
}
static void __attribute__((used)) b6_L80F2(void) {
nmi_pc = 0x80F2;
nmi_poll("b6_L80F2");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x80F3;
nmi_poll("b6_L80F2");
{ uint8_t _m = 0xCC; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x80F5;
nmi_poll("b6_L80F2");
WR(0x0339, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x80F8;
nmi_poll("b6_L80F2");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x80F9;
nmi_poll("b6_L80F2");
{ uint8_t _m = 0x33; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x80FB;
nmi_poll("b6_L80F2");
WR(0x033B, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x80FE;
nmi_poll("b6_L80F2");
A = RD(0x2007); setZN(A);
cycles += 4;
nmi_pc = 0x8101;
nmi_poll("b6_L80F2");
A = RD(0x033A); setZN(A);
cycles += 4;
nmi_pc = 0x8104;
nmi_poll("b6_L80F2");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x8105;
nmi_poll("b6_L80F2");
{ uint8_t _m = 0x33; A = (uint8_t)(A | _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8107;
nmi_poll("b6_L80F2");
{ uint8_t _m = RD(0x2007); A = (uint8_t)(A & _m); setZN(A); }
cycles += 4;
nmi_pc = 0x810A;
nmi_poll("b6_L80F2");
{ uint8_t _m = RD(0x0339); A = (uint8_t)(A | _m); setZN(A); }
cycles += 4;
nmi_pc = 0x810D;
nmi_poll("b6_L80F2");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x810E;
nmi_poll("b6_L80F2");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x810F;
nmi_poll("b6_L80F2");
{ uint8_t _m = 0xCC; A = (uint8_t)(A | _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8111;
nmi_poll("b6_L80F2");
{ uint8_t _m = RD(0x2007); A = (uint8_t)(A & _m); setZN(A); }
cycles += 4;
nmi_pc = 0x8114;
nmi_poll("b6_L80F2");
{ uint8_t _m = RD(0x033B); A = (uint8_t)(A | _m); setZN(A); }
cycles += 4;
nmi_pc = 0x8117;
nmi_poll("b6_L80F2");
X = RD(0x2002); setZN(X);
cycles += 4;
nmi_pc = 0x811A;
nmi_poll("b6_L80F2");
X = RD(0x0D); setZN(X);
cycles += 3;
nmi_pc = 0x811C;
nmi_poll("b6_L80F2");
WR(0x2006, X);
dmc_span(8);
cycles += 4;
nmi_pc = 0x811F;
nmi_poll("b6_L80F2");
X = RD(0x0C); setZN(X);
cycles += 3;
nmi_pc = 0x8121;
nmi_poll("b6_L80F2");
WR(0x2006, X);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8124;
nmi_poll("b6_L80F2");
WR(0x2007, Y);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8127;
nmi_poll("b6_L80F2");
WR(0x2007, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x812A;
nmi_poll("b6_L80F2");
b6_entry_812A();
return;
}
static void __attribute__((used)) b6_entry_812A(void) {
nmi_pc = 0x812A;
nmi_poll("b6_entry_812A");
A = 0x04; setZN(A);
cycles += 2;
nmi_pc = 0x812C;
nmi_poll("b6_entry_812A");
nmi_poll("b6_entry_812A");
dmc_span(48); cycles += 6;
stk[S] = 0x81; S = (uint8_t)(S - 1);
stk[S] = 0x2E; S = (uint8_t)(S - 1);
win_L81C8();
S = (uint8_t)(S + 2);
nmi_pc = 0x812F;
nmi_poll("b6_entry_812A");
dmc_span(48);
nmi_pc = 0x812F;
nmi_poll("b6_entry_812A");
{ uint8_t _v = (uint8_t)(RD(0x06) - 1); WR(0x06, _v); setZN(_v); }
dmc_span(24);
cycles += 5;
nmi_pc = 0x8131;
nmi_poll("b6_entry_812A");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b6_L8136(); }
nmi_pc = 0x8133;
nmi_poll("b6_entry_812A");
nmi_poll("b6_entry_812A");
cycles += 3;
__attribute__((musttail)) return win_L8061();
nmi_pc = 0x8136;
nmi_poll("b6_entry_812A");
}
static void __attribute__((used)) b6_L8136(void) {
nmi_pc = 0x8136;
nmi_poll("b6_L8136");
A = RD(0x000E); setZN(A);
cycles += 3;
nmi_pc = 0x8138;
nmi_poll("b6_L8136");
nmi_poll("b6_L8136");
dmc_span(48); cycles += 6;
stk[S] = 0x81; S = (uint8_t)(S - 1);
stk[S] = 0x3A; S = (uint8_t)(S - 1);
win_L81C8();
S = (uint8_t)(S + 2);
nmi_pc = 0x813B;
nmi_poll("b6_L8136");
dmc_span(48);
nmi_pc = 0x813B;
nmi_poll("b6_L8136");
{ uint8_t _v = (uint8_t)(RD(0x0338) - 1); WR(0x0338, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x813E;
nmi_poll("b6_L8136");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b6_L8143(); }
nmi_pc = 0x8140;
nmi_poll("b6_L8136");
nmi_poll("b6_L8136");
cycles += 3;
__attribute__((musttail)) return win_L805C();
nmi_pc = 0x8143;
nmi_poll("b6_L8136");
}
static void __attribute__((used)) b6_L8143(void) {
nmi_pc = 0x8143;
nmi_poll("b6_L8143");
A = 0x3F; setZN(A);
cycles += 2;
nmi_pc = 0x8145;
nmi_poll("b6_L8143");
WR(0x2006, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8148;
nmi_poll("b6_L8143");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x814A;
nmi_poll("b6_L8143");
WR(0x2006, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x814D;
nmi_poll("b6_L8143");
WR(0x2006, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8150;
nmi_poll("b6_L8143");
WR(0x2006, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8153;
nmi_poll("b6_L8143");
nmi_poll("b6_L8143");
dmc_span(48); cycles += 6;
stk[S] = 0x81; S = (uint8_t)(S - 1);
stk[S] = 0x55; S = (uint8_t)(S - 1);
win_L8166();
S = (uint8_t)(S + 2);
nmi_pc = 0x8156;
nmi_poll("b6_L8143");
dmc_span(48);
nmi_pc = 0x8156;
nmi_poll("b6_L8143");
cycles += 6;
return;
nmi_pc = 0x8157;
nmi_poll("b6_L8143");
}
static void __attribute__((used)) b6_entry_8157(void) {
nmi_pc = 0x8157;
nmi_poll("b6_entry_8157");
A = RD(0x1C); setZN(A);
cycles += 3;
nmi_pc = 0x8159;
nmi_poll("b6_entry_8157");
{ uint8_t _m = 0x7F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x815B;
nmi_poll("b6_entry_8157");
WR(0x2000, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x815E;
nmi_poll("b6_entry_8157");
A = RD(0x1D); setZN(A);
cycles += 3;
nmi_pc = 0x8160;
nmi_poll("b6_entry_8157");
{ uint8_t _m = 0xE6; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8162;
nmi_poll("b6_entry_8157");
WR(0x2001, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8165;
nmi_poll("b6_entry_8157");
cycles += 6;
return;
nmi_pc = 0x8166;
nmi_poll("b6_entry_8157");
}
static void __attribute__((used)) b6_entry_8166(void) {
nmi_pc = 0x8166;
nmi_poll("b6_entry_8166");
A = RD(0x1C); setZN(A);
cycles += 3;
nmi_pc = 0x8168;
nmi_poll("b6_entry_8166");
WR(0x2000, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x816B;
nmi_poll("b6_entry_8166");
A = RD(0x1D); setZN(A);
cycles += 3;
nmi_pc = 0x816D;
nmi_poll("b6_entry_8166");
WR(0x2001, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8170;
nmi_poll("b6_entry_8166");
cycles += 6;
return;
nmi_pc = 0x8171;
nmi_poll("b6_entry_8166");
}
static void __attribute__((used)) b6_entry_8171(void) {
nmi_pc = 0x8171;
nmi_poll("b6_entry_8171");
A = RD(0x0387); setZN(A);
cycles += 4;
nmi_pc = 0x8174;
nmi_poll("b6_entry_8171");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b6_L8181(); }
nmi_pc = 0x8176;
nmi_poll("b6_entry_8171");
A = 0x03; setZN(A);
cycles += 2;
nmi_pc = 0x8178;
nmi_poll("b6_entry_8171");
WR(0x2C, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x817A;
nmi_poll("b6_entry_8171");
A = 0xC3; setZN(A);
cycles += 2;
nmi_pc = 0x817C;
nmi_poll("b6_entry_8171");
WR(0x2B, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x817E;
nmi_poll("b6_entry_8171");
{ uint8_t _v = (uint8_t)(RD(0x0387) + 1); WR(0x0387, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x8181;
nmi_poll("b6_entry_8171");
b6_L8181();
return;
}
static void __attribute__((used)) b6_L8181(void) {
nmi_pc = 0x8181;
nmi_poll("b6_L8181");
cycles += 6;
return;
nmi_pc = 0x8182;
nmi_poll("b6_L8181");
}
static void __attribute__((used)) b6_L818E(void) {
nmi_pc = 0x818E;
nmi_poll("b6_L818E");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x818F;
nmi_poll("b6_L818E");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x8190;
nmi_poll("b6_L818E");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x8191;
nmi_poll("b6_L818E");
WR(0x000E, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8193;
nmi_poll("b6_L818E");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x8194;
nmi_poll("b6_L818E");
WR(0x0F, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8196;
nmi_poll("b6_L818E");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8197;
nmi_poll("b6_L818E");
{ _cycpp = (uint16_t)(RD(0xE) | ((uint16_t)RD((uint16_t)(((0xE) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8199;
nmi_poll("b6_L818E");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x819A;
nmi_poll("b6_L818E");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x819B;
nmi_poll("b6_L818E");
{ _cycpp = (uint16_t)(RD(0xE) | ((uint16_t)RD((uint16_t)(((0xE) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x819D;
nmi_poll("b6_L818E");
WR(0x0F, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x819F;
nmi_poll("b6_L818E");
WR(0x000E, X);
dmc_span(4);
cycles += 3;
nmi_pc = 0x81A1;
nmi_poll("b6_L818E");
nmi_poll("b6_L818E");
cycles += 5;
__attribute__((musttail)) return b6_vec_000E();
nmi_pc = 0x81A4;
nmi_poll("b6_L818E");
}
static void __attribute__((used)) b6_entry_81A4(void) {
nmi_pc = 0x81A4;
nmi_poll("b6_entry_81A4");
stk[S] = A; S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x81A5;
nmi_poll("b6_entry_81A4");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x81A6;
nmi_poll("b6_entry_81A4");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x81A7;
nmi_poll("b6_entry_81A4");
{ uint8_t _m = 0x33; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x81A9;
nmi_poll("b6_entry_81A4");
WR(0x0339, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x81AC;
nmi_poll("b6_entry_81A4");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x81AD;
nmi_poll("b6_entry_81A4");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x81AE;
nmi_poll("b6_entry_81A4");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x81AF;
nmi_poll("b6_entry_81A4");
{ uint8_t _m = 0xCC; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x81B1;
nmi_poll("b6_entry_81A4");
{ uint8_t _m = RD(0x0339); A = (uint8_t)(A | _m); setZN(A); }
cycles += 4;
nmi_pc = 0x81B4;
nmi_poll("b6_entry_81A4");
cycles += 6;
return;
nmi_pc = 0x81B5;
nmi_poll("b6_entry_81A4");
}
static void __attribute__((used)) b6_L81B5(void) {
nmi_pc = 0x81B5;
nmi_poll("b6_L81B5");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x81B6;
nmi_poll("b6_L81B5");
{ uint8_t _m = RD(0xE4); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x81B8;
nmi_poll("b6_L81B5");
stk[S] = A; S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x81B9;
nmi_poll("b6_L81B5");
A = RD(0xE5); setZN(A);
cycles += 3;
nmi_pc = 0x81BB;
nmi_poll("b6_L81B5");
{ uint8_t _m = 0x00; uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x81BD;
nmi_poll("b6_L81B5");
{ uint8_t _m = RD(0x2002); P = (uint8_t)((P & 0x3D) | (_m & 0xC0) | (((A & _m) == 0) ? 0x02 : 0)); }
cycles += 4;
nmi_pc = 0x81C0;
nmi_poll("b6_L81B5");
WR(0x2006, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x81C3;
nmi_poll("b6_L81B5");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x81C4;
nmi_poll("b6_L81B5");
WR(0x2006, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x81C7;
nmi_poll("b6_L81B5");
cycles += 6;
return;
nmi_pc = 0x81C8;
nmi_poll("b6_L81B5");
}
static void __attribute__((used)) b6_L81C8(void) {
nmi_pc = 0x81C8;
nmi_poll("b6_L81C8");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x81C9;
nmi_poll("b6_L81C8");
{ uint8_t _m = RD(0xE4); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x81CB;
nmi_poll("b6_L81C8");
WR(0xE4, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x81CD;
nmi_poll("b6_L81C8");
A = RD(0xE5); setZN(A);
cycles += 3;
nmi_pc = 0x81CF;
nmi_poll("b6_L81C8");
{ uint8_t _m = 0x00; uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x81D1;
nmi_poll("b6_L81C8");
WR(0xE5, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x81D3;
nmi_poll("b6_L81C8");
nmi_poll("b6_L81C8");
dmc_span(48); cycles += 6;
stk[S] = 0x81; S = (uint8_t)(S - 1);
stk[S] = 0xD5; S = (uint8_t)(S - 1);
win_L81D7();
S = (uint8_t)(S + 2);
nmi_pc = 0x81D6;
nmi_poll("b6_L81C8");
dmc_span(48);
nmi_pc = 0x81D6;
nmi_poll("b6_L81C8");
cycles += 6;
return;
nmi_pc = 0x81D7;
nmi_poll("b6_L81C8");
}
static void __attribute__((used)) b6_L81D7(void) {
nmi_pc = 0x81D7;
nmi_poll("b6_L81D7");
{ uint8_t _m = RD(0x2002); P = (uint8_t)((P & 0x3D) | (_m & 0xC0) | (((A & _m) == 0) ? 0x02 : 0)); }
cycles += 4;
nmi_pc = 0x81DA;
nmi_poll("b6_L81D7");
A = RD(0xE5); setZN(A);
cycles += 3;
nmi_pc = 0x81DC;
nmi_poll("b6_L81D7");
WR(0x2006, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x81DF;
nmi_poll("b6_L81D7");
A = RD(0xE4); setZN(A);
cycles += 3;
nmi_pc = 0x81E1;
nmi_poll("b6_L81D7");
WR(0x2006, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x81E4;
nmi_poll("b6_L81D7");
cycles += 6;
return;
nmi_pc = 0x81E5;
nmi_poll("b6_L81D7");
}
static void __attribute__((used)) b6_L81E5(void) {
nmi_pc = 0x81E5;
nmi_poll("b6_L81E5");
{ uint8_t _m = RD(0x2002); P = (uint8_t)((P & 0x3D) | (_m & 0xC0) | (((A & _m) == 0) ? 0x02 : 0)); }
cycles += 4;
nmi_pc = 0x81E8;
nmi_poll("b6_L81E5");
A = RD(0xE5); setZN(A);
cycles += 3;
nmi_pc = 0x81EA;
nmi_poll("b6_L81E5");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x81EB;
nmi_poll("b6_L81E5");
{ uint8_t _m = 0x03; A = (uint8_t)(A | _m); setZN(A); }
cycles += 2;
nmi_pc = 0x81ED;
nmi_poll("b6_L81E5");
WR(0x2006, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x81F0;
nmi_poll("b6_L81E5");
WR(0x0D, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x81F2;
nmi_poll("b6_L81E5");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x81F3;
nmi_poll("b6_L81E5");
{ uint8_t _m = 0x03; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x81F5;
nmi_poll("b6_L81E5");
WR(0x0339, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x81F8;
nmi_poll("b6_L81E5");
A = RD(0xE4); setZN(A);
cycles += 3;
nmi_pc = 0x81FA;
nmi_poll("b6_L81E5");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x81FB;
nmi_poll("b6_L81E5");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x81FC;
nmi_poll("b6_L81E5");
{ uint8_t _v = RD(0x0339); uint8_t _c = (uint8_t)(P & 1); P = (uint8_t)((P & 0xFE) | (_v >> 7)); _v = (uint8_t)((_v << 1) | _c); WR(0x0339, _v); setZN(_v); }
dmc_span(48);
cycles += 6;
nmi_pc = 0x81FF;
nmi_poll("b6_L81E5");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x8200;
nmi_poll("b6_L81E5");
stk[S] = (uint8_t)(P | 0x30); S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8201;
nmi_poll("b6_L81E5");
A = RD(0x0339); setZN(A);
cycles += 4;
nmi_pc = 0x8204;
nmi_poll("b6_L81E5");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x8205;
nmi_poll("b6_L81E5");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x8206;
nmi_poll("b6_L81E5");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x8207;
nmi_poll("b6_L81E5");
WR(0x0339, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x820A;
nmi_poll("b6_L81E5");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x820B;
nmi_poll("b6_L81E5");
{ uint8_t _m = 0x1F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x820D;
nmi_poll("b6_L81E5");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x820E;
nmi_poll("b6_L81E5");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x820F;
nmi_poll("b6_L81E5");
{ uint8_t _m = RD(0x0339); A = (uint8_t)(A | _m); setZN(A); }
cycles += 4;
nmi_pc = 0x8212;
nmi_poll("b6_L81E5");
{ uint8_t _m = 0xC0; A = (uint8_t)(A | _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8214;
nmi_poll("b6_L81E5");
WR(0x2006, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8217;
nmi_poll("b6_L81E5");
WR(0x0C, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8219;
nmi_poll("b6_L81E5");
{ uint8_t _c = (uint8_t)((P & 1) << 7); P = (uint8_t)((P & 0xFE) | (A & 1)); A = (uint8_t)(_c | (A >> 1)); setZN(A); }
cycles += 2;
nmi_pc = 0x821A;
nmi_poll("b6_L81E5");
S = (uint8_t)(S + 1); P = (uint8_t)(stk[S] | 0x30);
cycles += 4;
nmi_pc = 0x821B;
nmi_poll("b6_L81E5");
{ uint8_t _c = (uint8_t)((P & 1) << 7); P = (uint8_t)((P & 0xFE) | (A & 1)); A = (uint8_t)(_c | (A >> 1)); setZN(A); }
cycles += 2;
nmi_pc = 0x821C;
nmi_poll("b6_L81E5");
{ uint8_t _m = 0xC0; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x821E;
nmi_poll("b6_L81E5");
WR(0x0389, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8221;
nmi_poll("b6_L81E5");
cycles += 6;
return;
nmi_pc = 0x8222;
nmi_poll("b6_L81E5");
}
static void __attribute__((used)) b6_entry_8222(void) {
nmi_pc = 0x8222;
nmi_poll("b6_entry_8222");
X = 0x00; setZN(X);
cycles += 2;
nmi_pc = 0x8224;
nmi_poll("b6_entry_8222");
WR(0x0C, X);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8226;
nmi_poll("b6_entry_8222");
A = 0x10; setZN(A);
cycles += 2;
nmi_pc = 0x8228;
nmi_poll("b6_entry_8222");
WR(0x56, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x822B;
nmi_poll("b6_entry_8222");
A = 0x87; setZN(A);
cycles += 2;
nmi_pc = 0x822D;
nmi_poll("b6_entry_8222");
WR(0x0200, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8230;
nmi_poll("b6_entry_8222");
WR(0x0204, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8233;
nmi_poll("b6_entry_8222");
A = 0x90; setZN(A);
cycles += 2;
nmi_pc = 0x8235;
nmi_poll("b6_entry_8222");
WR(0x1C, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8237;
nmi_poll("b6_entry_8222");
WR(0x0203, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x823A;
nmi_poll("b6_entry_8222");
A = 0x98; setZN(A);
cycles += 2;
nmi_pc = 0x823C;
nmi_poll("b6_entry_8222");
WR(0x0207, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x823F;
nmi_poll("b6_entry_8222");
WR(0x0202, X);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8242;
nmi_poll("b6_entry_8222");
WR(0x0206, X);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8245;
nmi_poll("b6_entry_8222");
A = 0x0A; setZN(A);
cycles += 2;
nmi_pc = 0x8247;
nmi_poll("b6_entry_8222");
WR(0x03C3, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x824A;
nmi_poll("b6_entry_8222");
A = 0x22; setZN(A);
cycles += 2;
nmi_pc = 0x824C;
nmi_poll("b6_entry_8222");
WR(0x03C5, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x824F;
nmi_poll("b6_entry_8222");
A = 0x2B; setZN(A);
cycles += 2;
nmi_pc = 0x8251;
nmi_poll("b6_entry_8222");
WR(0x03C4, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8254;
nmi_poll("b6_entry_8222");
WR(0x03D0, X);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8257;
nmi_poll("b6_entry_8222");
b6_L8257();
return;
}
static void __attribute__((used)) b6_L8257(void) {
b6_L8257_top:;
nmi_pc = 0x8257;
nmi_poll("b6_L8257");
A = RD((uint16_t)(0x82CA + X)); setZN(A);
cycles += 4 + ((((0x82CA + X) & 0xFF00) != 0x8200) ? 1 : 0);
nmi_pc = 0x825A;
nmi_poll("b6_L8257");
WR((uint16_t)(0x03C6 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x825D;
nmi_poll("b6_L8257");
X = (uint8_t)(X + 1); setZN(X);
cycles += 2;
nmi_pc = 0x825E;
nmi_poll("b6_L8257");
{ uint8_t _m = 0x0A; uint8_t _r = (uint8_t)(X - _m); P = (uint8_t)((P & 0x7C) | (X >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x8260;
nmi_poll("b6_L8257");
cycles += 2;
nmi_pc = 0x8257;
if ((!(P & 0x02))) { cycles += 1; nmi_poll("b6_L8257"); goto b6_L8257_top; }
nmi_pc = 0x8262;
nmi_poll("b6_L8257");
nmi_poll("b6_L8257");
dmc_span(48); cycles += 6;
stk[S] = 0x82; S = (uint8_t)(S - 1);
stk[S] = 0x64; S = (uint8_t)(S - 1);
win_L8171();
S = (uint8_t)(S + 2);
nmi_pc = 0x8265;
nmi_poll("b6_L8257");
dmc_span(48);
nmi_pc = 0x8265;
nmi_poll("b6_L8257");
b6_L8265();
return;
}
static void __attribute__((used)) b6_L8265(void) {
b6_L8265_top:;
nmi_pc = 0x8265;
nmi_poll("b6_L8265");
X = RD(0x1F); setZN(X);
cycles += 3;
nmi_pc = 0x8267;
nmi_poll("b6_L8265");
cycles += 2;
nmi_pc = 0x8265;
if (((P & 0x02))) { cycles += 1; nmi_poll("b6_L8265"); goto b6_L8265_top; }
nmi_pc = 0x8269;
nmi_poll("b6_L8265");
X = (uint8_t)(X + 1); setZN(X);
cycles += 2;
nmi_pc = 0x826A;
nmi_poll("b6_L8265");
WR(0x1F, X);
dmc_span(4);
cycles += 3;
nmi_pc = 0x826C;
nmi_poll("b6_L8265");
WR(0x0387, X);
dmc_span(8);
cycles += 4;
nmi_pc = 0x826F;
nmi_poll("b6_L8265");
nmi_poll("b6_L8265");
dmc_span(48); cycles += 6;
stk[S] = 0x82; S = (uint8_t)(S - 1);
stk[S] = 0x71; S = (uint8_t)(S - 1);
win_L82BE();
S = (uint8_t)(S + 2);
nmi_pc = 0x8272;
nmi_poll("b6_L8265");
dmc_span(48);
nmi_pc = 0x8272;
nmi_poll("b6_L8265");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8273;
nmi_poll("b6_L8265");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8274;
nmi_poll("b6_L8265");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8275;
nmi_poll("b6_L8265");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b6_L8279(); }
nmi_pc = 0x8277;
nmi_poll("b6_L8265");
{ uint8_t _v = (uint8_t)(RD(0x0C) - 1); WR(0x0C, _v); setZN(_v); }
dmc_span(24);
cycles += 5;
nmi_pc = 0x8279;
nmi_poll("b6_L8265");
b6_L8279();
return;
}
static void __attribute__((used)) b6_L8279(void) {
nmi_pc = 0x8279;
nmi_poll("b6_L8279");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x827A;
nmi_poll("b6_L8279");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b6_L827E(); }
nmi_pc = 0x827C;
nmi_poll("b6_L8279");
{ uint8_t _v = (uint8_t)(RD(0x0C) + 1); WR(0x0C, _v); setZN(_v); }
dmc_span(24);
cycles += 5;
nmi_pc = 0x827E;
nmi_poll("b6_L8279");
b6_L827E();
return;
}
static void __attribute__((used)) b6_L827E(void) {
nmi_pc = 0x827E;
nmi_poll("b6_L827E");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x827F;
nmi_poll("b6_L827E");
A = RD(0x0C); setZN(A);
cycles += 3;
nmi_pc = 0x8281;
nmi_poll("b6_L827E");
cycles += 2;
if ((!(P & 0x80))) { cycles += 1; __attribute__((musttail)) return b6_L8287(); }
nmi_pc = 0x8283;
nmi_poll("b6_L827E");
A = 0x4F; setZN(A);
cycles += 2;
nmi_pc = 0x8285;
nmi_poll("b6_L827E");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b6_L828D(); }
nmi_pc = 0x8287;
nmi_poll("b6_L827E");
b6_L8287();
return;
}
static void __attribute__((used)) b6_L8287(void) {
nmi_pc = 0x8287;
nmi_poll("b6_L8287");
{ uint8_t _m = 0x50; uint8_t _r = (uint8_t)(A - _m); P = (uint8_t)((P & 0x7C) | (A >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x8289;
nmi_poll("b6_L8287");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b6_L828D(); }
nmi_pc = 0x828B;
nmi_poll("b6_L8287");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x828D;
nmi_poll("b6_L8287");
b6_L828D();
return;
}
static void __attribute__((used)) b6_L828D(void) {
nmi_pc = 0x828D;
nmi_poll("b6_L828D");
WR(0x0C, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x828F;
nmi_poll("b6_L828D");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x8290;
nmi_poll("b6_L828D");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8291;
nmi_poll("b6_L828D");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b6_L8296(); }
nmi_pc = 0x8293;
nmi_poll("b6_L828D");
nmi_poll("b6_L828D");
cycles += 3;
__attribute__((musttail)) return b7_entry_FFDA();
nmi_pc = 0x8296;
nmi_poll("b6_L828D");
}
static void __attribute__((used)) b6_L8296(void) {
nmi_pc = 0x8296;
nmi_poll("b6_L8296");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8297;
nmi_poll("b6_L8296");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8298;
nmi_poll("b6_L8296");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b6_L829F(); }
nmi_pc = 0x829A;
nmi_poll("b6_L8296");
X = 0x02; setZN(X);
cycles += 2;
nmi_pc = 0x829C;
nmi_poll("b6_L8296");
WR(0x0600, X);
dmc_span(8);
cycles += 4;
nmi_pc = 0x829F;
nmi_poll("b6_L8296");
b6_L829F();
return;
}
static void __attribute__((used)) b6_L829F(void) {
nmi_pc = 0x829F;
nmi_poll("b6_L829F");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x82A0;
nmi_poll("b6_L829F");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b6_L82A7(); }
nmi_pc = 0x82A2;
nmi_poll("b6_L829F");
A = RD(0x0C); setZN(A);
cycles += 3;
nmi_pc = 0x82A4;
nmi_poll("b6_L829F");
WR(0x0600, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x82A7;
nmi_poll("b6_L829F");
b6_L82A7();
return;
}
static void __attribute__((used)) b6_L82A7(void) {
nmi_pc = 0x82A7;
nmi_poll("b6_L82A7");
A = RD(0x0C); setZN(A);
cycles += 3;
nmi_pc = 0x82A9;
nmi_poll("b6_L82A7");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x82AA;
nmi_poll("b6_L82A7");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x82AB;
nmi_poll("b6_L82A7");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x82AC;
nmi_poll("b6_L82A7");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x82AD;
nmi_poll("b6_L82A7");
{ uint8_t _m = 0xC0; A = (uint8_t)(A | _m); setZN(A); }
cycles += 2;
nmi_pc = 0x82AF;
nmi_poll("b6_L82A7");
WR(0x0201, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x82B2;
nmi_poll("b6_L82A7");
A = RD(0x0C); setZN(A);
cycles += 3;
nmi_pc = 0x82B4;
nmi_poll("b6_L82A7");
{ uint8_t _m = 0x0F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x82B6;
nmi_poll("b6_L82A7");
{ uint8_t _m = 0xC0; A = (uint8_t)(A | _m); setZN(A); }
cycles += 2;
nmi_pc = 0x82B8;
nmi_poll("b6_L82A7");
WR(0x0205, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x82BB;
nmi_poll("b6_L82A7");
nmi_poll("b6_L82A7");
cycles += 3;
__attribute__((musttail)) return win_L8265();
nmi_pc = 0x82BE;
nmi_poll("b6_L82A7");
}
static void __attribute__((used)) b6_entry_82BE(void) {
nmi_pc = 0x82BE;
nmi_poll("b6_entry_82BE");
A = RD(0x28); setZN(A);
cycles += 3;
nmi_pc = 0x82C0;
nmi_poll("b6_entry_82BE");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x82C1;
nmi_poll("b6_entry_82BE");
{ uint8_t _m = 0xFF; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x82C3;
nmi_poll("b6_entry_82BE");
{ uint8_t _m = RD(0xEA); A = (uint8_t)(A ^ _m); setZN(A); }
cycles += 3;
nmi_pc = 0x82C5;
nmi_poll("b6_entry_82BE");
{ uint8_t _m = RD(0x28); A = (uint8_t)(A & _m); setZN(A); }
cycles += 3;
nmi_pc = 0x82C7;
nmi_poll("b6_entry_82BE");
WR(0xEA, X);
dmc_span(4);
cycles += 3;
nmi_pc = 0x82C9;
nmi_poll("b6_entry_82BE");
cycles += 6;
return;
nmi_pc = 0x82CA;
nmi_poll("b6_entry_82BE");
}
static void __attribute__((used)) b6_entry_BFB3(void) {
nmi_pc = 0xBFB3;
nmi_poll("b6_entry_BFB3");
nmi_poll("b6_entry_BFB3");
dmc_span(48); cycles += 6;
stk[S] = 0xBF; S = (uint8_t)(S - 1);
stk[S] = 0xB5; S = (uint8_t)(S - 1);
__attribute__((musttail)) return win_L818E();
cycles += 7;
{ __builtin_trap(); return; }
nmi_pc = 0xBFB7;
nmi_poll("b6_entry_BFB3");
}
static void b6_L8003(void) { __builtin_trap(); }
static void b6_L8009(void) { __builtin_trap(); }
static void b6_L800C(void) { __builtin_trap(); }
static void b6_L8210(void) { __builtin_trap(); }
static void b6_L8270(void) { __builtin_trap(); }
static void b6_L8276(void) { __builtin_trap(); }
static void b6_L82B0(void) { __builtin_trap(); }
static void b6_L82CB(void) { __builtin_trap(); }
static void b6_L82D1(void) { __builtin_trap(); }
static void b6_L82F6(void) { __builtin_trap(); }
static void b6_L830D(void) { __builtin_trap(); }
static void b6_L8327(void) { __builtin_trap(); }
#ifndef WIN_L8006_DEF
#define WIN_L8006_DEF 1
static void win_L8006(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x4: __attribute__((musttail)) return b4_L8006();
case 0x5: __attribute__((musttail)) return b5_entry_8006();
case 0x6: __attribute__((musttail)) return b6_entry_8006();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L805C_DEF
#define WIN_L805C_DEF 1
static void win_L805C(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x6: __attribute__((musttail)) return b6_entry_805C();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8061_DEF
#define WIN_L8061_DEF 1
static void win_L8061(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x6: __attribute__((musttail)) return b6_L8061();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L807F_DEF
#define WIN_L807F_DEF 1
static void win_L807F(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x6: __attribute__((musttail)) return b6_entry_807F();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L812A_DEF
#define WIN_L812A_DEF 1
static void win_L812A(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x3: __attribute__((musttail)) return b3_L812A();
case 0x6: __attribute__((musttail)) return b6_entry_812A();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8157_DEF
#define WIN_L8157_DEF 1
static void win_L8157(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x6: __attribute__((musttail)) return b6_entry_8157();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8166_DEF
#define WIN_L8166_DEF 1
static void win_L8166(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x6: __attribute__((musttail)) return b6_entry_8166();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8171_DEF
#define WIN_L8171_DEF 1
static void win_L8171(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x6: __attribute__((musttail)) return b6_entry_8171();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L818E_DEF
#define WIN_L818E_DEF 1
static void win_L818E(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x6: __attribute__((musttail)) return b6_L818E();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L81A4_DEF
#define WIN_L81A4_DEF 1
static void win_L81A4(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x6: __attribute__((musttail)) return b6_entry_81A4();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L81B5_DEF
#define WIN_L81B5_DEF 1
static void win_L81B5(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x6: __attribute__((musttail)) return b6_L81B5();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L81C8_DEF
#define WIN_L81C8_DEF 1
static void win_L81C8(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x4: __attribute__((musttail)) return b4_L81C8();
case 0x6: __attribute__((musttail)) return b6_L81C8();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L81D7_DEF
#define WIN_L81D7_DEF 1
static void win_L81D7(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x6: __attribute__((musttail)) return b6_L81D7();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L81E5_DEF
#define WIN_L81E5_DEF 1
static void win_L81E5(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x6: __attribute__((musttail)) return b6_L81E5();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8265_DEF
#define WIN_L8265_DEF 1
static void win_L8265(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x6: __attribute__((musttail)) return b6_L8265();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L82BE_DEF
#define WIN_L82BE_DEF 1
static void win_L82BE(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x4: __attribute__((musttail)) return b4_L82BE();
case 0x6: __attribute__((musttail)) return b6_entry_82BE();
default: __builtin_trap();
}
}
#endif
static void b6_vec_000E(void) {
uint16_t _v = (uint16_t)(RD(0x000E) | ((uint16_t)RD(0x000F) << 8));
switch (_v) {
case 0x8003: b6_L8003(); break;
case 0x8006: b6_entry_8006(); break;
case 0x8009: b6_L8009(); break;
case 0x800C: b6_L800C(); break;
case 0x8210: b6_L8210(); break;
case 0x8270: b6_L8270(); break;
case 0x8276: b6_L8276(); break;
case 0x8296: b6_L8296(); break;
case 0x82B0: b6_L82B0(); break;
case 0x82CB: b6_L82CB(); break;
case 0x82D1: b6_L82D1(); break;
case 0x82F6: b6_L82F6(); break;
case 0x830D: b6_L830D(); break;
case 0x8327: b6_L8327(); break;
case 0x8000: b6_entry_8000(); break;
default: { printf("VECUNK %s _v=%04X wall=%llu\n", __func__, (unsigned)_v, (unsigned long long)wall_no); __builtin_trap(); }
}
}

#include "runtime.h"
static void b3_L8002(void);
static void b3_L8044(void);
static void b3_L8047(void);
static void b3_L804A(void);
static void b3_L805A(void);
static void b3_L8062(void);
static void b3_L8071(void);
static void b3_L8099(void);
static void b3_L809C(void);
static void b3_L80C1(void);
static void b3_L80D9(void);
static void b3_L80DC(void);
static void b3_L810F(void);
static void b3_L812A(void);
static void b3_L812D(void);
static void b3_L8150(void);
static void b3_L8160(void);
static void b3_L8174(void);
static void b3_L8198(void);
static void b3_L81B4(void);
static void b3_L81C0(void);
static void b3_L81CF(void);
static void b3_L81F2(void);
static void b3_L8222(void);
static void b3_L8243(void);
static void b3_L825A(void);
static void b3_L8266(void);
static void b3_L82AC(void);
static void b3_L82CD(void);
static void b3_L82DB(void);
static void b3_L82E2(void);
static void b3_L82F2(void);
static void b3_L8310(void);
static void b3_L831C(void);
static void b3_L8323(void);
static void b3_L832D(void);
static void b3_L8343(void);
static void b3_L834A(void);
static void b3_L8366(void);
static void b3_L848F(void);
static void b3_L8531(void);
static void b3_L853A(void);
static void b3_entry_8000(void);
static void b3_entry_80F4(void);
static void b3_entry_8137(void);
static void b3_entry_8161(void);
static void b3_entry_81F0(void);
static void b3_entry_8205(void);
static void b3_entry_820A(void);
static void b3_entry_8217(void);
static void b3_entry_8225(void);
static void b3_entry_822B(void);
static void b3_entry_823A(void);
static void b3_entry_82B9(void);
static void b3_entry_837A(void);
static void b3_entry_83CB(void);
static void b3_entry_83E6(void);
static void b3_entry_83FA(void);
static void b3_entry_8407(void);
static void b3_entry_8431(void);
static void b3_entry_8448(void);
static void b3_entry_8471(void);
static void b3_entry_8499(void);
static void b3_entry_84C3(void);
static void b3_entry_84D7(void);
static void b3_entry_84F2(void);
static void b3_entry_8500(void);
static void b3_entry_850D(void);
static void b3_entry_8516(void);
static void b3_entry_851C(void);
static void b3_entry_8525(void);
static void b3_entry_8535(void);
static void b3_entry_8557(void);
static void b3_entry_8568(void);
static void b3_entry_856A(void);
static void b3_L81F2(void);
static void b3_L8243(void);
static void b3_entry_80F4(void);
static void b3_entry_8137(void);
static void b3_entry_8161(void);
static void b3_entry_8217(void);
static void b3_entry_822B(void);
static void b3_entry_82B9(void);
static void b3_entry_837A(void);
static void b4_L8217(void);
static void win_L80F4(void);
static void win_L8137(void);
static void win_L8161(void);
static void win_L81F2(void);
static void win_L8217(void);
static void win_L822B(void);
static void win_L8243(void);
static void win_L82B9(void);
static void win_L837A(void);
static void b3_vec_00F6(void);
static void b3_vec_00F9(void);
static void b3_entry_8000(void);
static void b3_entry_81F0(void);
static void b3_entry_8205(void);
static void b3_entry_820A(void);
static void b3_entry_8225(void);
static void b3_entry_823A(void);
static void b3_entry_83CB(void);
static void b3_entry_83E6(void);
static void b3_entry_83FA(void);
static void b3_entry_8407(void);
static void b3_entry_8431(void);
static void b3_entry_8448(void);
static void b3_entry_8471(void);
static void b3_entry_8499(void);
static void b3_entry_84C3(void);
static void b3_entry_84D7(void);
static void b3_entry_84F2(void);
static void b3_entry_8500(void);
static void b3_entry_850D(void);
static void b3_entry_8516(void);
static void b3_entry_851C(void);
static void b3_entry_8525(void);
static void b3_entry_8535(void);
static void b3_entry_8557(void);
static void b3_entry_8568(void);
static void b3_entry_856A(void);
static void b7_entry_D784(void);
static void __attribute__((used)) b3_entry_8000(void) {
nmi_pc = 0x8000;
nmi_poll("b3_entry_8000");
X = 0x05; setZN(X);
cycles += 2;
nmi_pc = 0x8002;
nmi_poll("b3_entry_8000");
b3_L8002();
return;
}
static void __attribute__((used)) b3_L8002(void) {
nmi_pc = 0x8002;
nmi_poll("b3_L8002");
Y = RD((uint16_t)(0x0600 + X)); setZN(Y);
cycles += 4 + ((((0x600 + X) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x8005;
nmi_poll("b3_L8002");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8047(); }
nmi_pc = 0x8007;
nmi_poll("b3_L8002");
{ uint8_t _m = 0x25; uint8_t _r = (uint8_t)(Y - _m); P = (uint8_t)((P & 0x7C) | (Y >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x8009;
nmi_poll("b3_L8002");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8044(); }
nmi_pc = 0x800B;
nmi_poll("b3_L8002");
A = 0x40; setZN(A);
cycles += 2;
nmi_pc = 0x800D;
nmi_poll("b3_L8002");
WR(0x06C7, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8010;
nmi_poll("b3_L8002");
WR(0x06C8, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8013;
nmi_poll("b3_L8002");
WR(0x06C9, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8016;
nmi_poll("b3_L8002");
WR(0x06CA, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8019;
nmi_poll("b3_L8002");
WR(0x06CB, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x801C;
nmi_poll("b3_L8002");
WR(0x06CC, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x801F;
nmi_poll("b3_L8002");
WR(0x06CD, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8022;
nmi_poll("b3_L8002");
WR(0x06CE, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8025;
nmi_poll("b3_L8002");
WR(0x06CF, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8028;
nmi_poll("b3_L8002");
WR(0x06D0, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x802B;
nmi_poll("b3_L8002");
WR(0x06D1, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x802E;
nmi_poll("b3_L8002");
WR(0x06D2, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8031;
nmi_poll("b3_L8002");
WR(0x06D3, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8034;
nmi_poll("b3_L8002");
WR(0x06D4, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8037;
nmi_poll("b3_L8002");
WR(0x06D5, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x803A;
nmi_poll("b3_L8002");
WR(0x06D6, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x803D;
nmi_poll("b3_L8002");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x803F;
nmi_poll("b3_L8002");
WR((uint16_t)(0x0600 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8042;
nmi_poll("b3_L8002");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L804A(); }
nmi_pc = 0x8044;
nmi_poll("b3_L8002");
b3_L8044();
return;
}
static void __attribute__((used)) b3_L8044(void) {
nmi_pc = 0x8044;
nmi_poll("b3_L8044");
nmi_poll("b3_L8044");
dmc_span(48); cycles += 6;
stk[S] = 0x80; S = (uint8_t)(S - 1);
stk[S] = 0x46; S = (uint8_t)(S - 1);
win_L8243();
S = (uint8_t)(S + 2);
nmi_pc = 0x8047;
nmi_poll("b3_L8044");
dmc_span(48);
nmi_pc = 0x8047;
nmi_poll("b3_L8044");
b3_L8047();
return;
}
static void __attribute__((used)) b3_L8047(void) {
nmi_pc = 0x8047;
nmi_poll("b3_L8047");
X = (uint8_t)(X - 1); setZN(X);
cycles += 2;
nmi_pc = 0x8048;
nmi_poll("b3_L8047");
cycles += 2;
if ((!(P & 0x80))) { cycles += 1; __attribute__((musttail)) return b3_L8002(); }
nmi_pc = 0x804A;
nmi_poll("b3_L8047");
b3_L804A();
return;
}
static void __attribute__((used)) b3_L804A(void) {
nmi_pc = 0x804A;
nmi_poll("b3_L804A");
A = 0x27; setZN(A);
cycles += 2;
nmi_pc = 0x804C;
nmi_poll("b3_L804A");
WR(0xF0, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x804E;
nmi_poll("b3_L804A");
A = 0x06; setZN(A);
cycles += 2;
nmi_pc = 0x8050;
nmi_poll("b3_L804A");
WR(0xF1, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8052;
nmi_poll("b3_L804A");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8054;
nmi_poll("b3_L804A");
WR(0xF2, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8056;
nmi_poll("b3_L804A");
Y = 0x08; setZN(Y);
cycles += 2;
nmi_pc = 0x8058;
nmi_poll("b3_L804A");
WR(0xF3, Y);
dmc_span(4);
cycles += 3;
nmi_pc = 0x805A;
nmi_poll("b3_L804A");
b3_L805A();
return;
}
static void __attribute__((used)) b3_L805A(void) {
nmi_pc = 0x805A;
nmi_poll("b3_L805A");
A = RD(0x0606); setZN(A);
cycles += 4;
nmi_pc = 0x805D;
nmi_poll("b3_L805A");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x805E;
nmi_poll("b3_L805A");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b3_L8062(); }
nmi_pc = 0x8060;
nmi_poll("b3_L805A");
{ uint8_t _m = 0x80; A = (uint8_t)(A | _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8062;
nmi_poll("b3_L805A");
b3_L8062();
return;
}
static void __attribute__((used)) b3_L8062(void) {
nmi_pc = 0x8062;
nmi_poll("b3_L8062");
WR(0x0606, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8065;
nmi_poll("b3_L8062");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b3_L809C(); }
nmi_pc = 0x8067;
nmi_poll("b3_L8062");
X = RD(0xF2); setZN(X);
cycles += 3;
nmi_pc = 0x8069;
nmi_poll("b3_L8062");
{ uint8_t _v = (uint8_t)(RD((uint16_t)(0x0607 + X)) - 1); WR((uint16_t)(0x0607 + X), _v); setZN(_v); }
dmc_span(96);
cycles += 7;
nmi_pc = 0x806C;
nmi_poll("b3_L8062");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8071(); }
nmi_pc = 0x806E;
nmi_poll("b3_L8062");
nmi_poll("b3_L8062");
dmc_span(48); cycles += 6;
stk[S] = 0x80; S = (uint8_t)(S - 1);
stk[S] = 0x70; S = (uint8_t)(S - 1);
win_L82B9();
S = (uint8_t)(S + 2);
nmi_pc = 0x8071;
nmi_poll("b3_L8062");
dmc_span(48);
nmi_pc = 0x8071;
nmi_poll("b3_L8062");
b3_L8071();
return;
}
static void __attribute__((used)) b3_L8071(void) {
nmi_pc = 0x8071;
nmi_poll("b3_L8071");
X = RD(0xF2); setZN(X);
cycles += 3;
nmi_pc = 0x8073;
nmi_poll("b3_L8071");
{ uint8_t _v = (uint8_t)(RD((uint16_t)(0x0609 + X)) - 1); WR((uint16_t)(0x0609 + X), _v); setZN(_v); }
dmc_span(96);
cycles += 7;
nmi_pc = 0x8076;
nmi_poll("b3_L8071");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8099(); }
nmi_pc = 0x8078;
nmi_poll("b3_L8071");
Y = 0x02; setZN(Y);
cycles += 2;
nmi_pc = 0x807A;
nmi_poll("b3_L8071");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x807C;
nmi_poll("b3_L8071");
WR(0x00F6, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x807E;
nmi_poll("b3_L8071");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x807F;
nmi_poll("b3_L8071");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8081;
nmi_poll("b3_L8071");
WR(0xF7, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8083;
nmi_poll("b3_L8071");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8084;
nmi_poll("b3_L8071");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8086;
nmi_poll("b3_L8071");
stk[S] = A; S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8087;
nmi_poll("b3_L8071");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x8088;
nmi_poll("b3_L8071");
{ uint8_t _m = 0x02; uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x808A;
nmi_poll("b3_L8071");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x808C;
nmi_poll("b3_L8071");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x808D;
nmi_poll("b3_L8071");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x808E;
nmi_poll("b3_L8071");
{ _cycpp = (uint16_t)(RD(0xF6) | ((uint16_t)RD((uint16_t)(((0xF6) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8090;
nmi_poll("b3_L8071");
WR((uint16_t)(0x0609 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8093;
nmi_poll("b3_L8071");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8094;
nmi_poll("b3_L8071");
{ _cycpp = (uint16_t)(RD(0xF6) | ((uint16_t)RD((uint16_t)(((0xF6) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8096;
nmi_poll("b3_L8071");
WR((uint16_t)(0x060A + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8099;
nmi_poll("b3_L8071");
b3_L8099();
return;
}
static void __attribute__((used)) b3_L8099(void) {
nmi_pc = 0x8099;
nmi_poll("b3_L8099");
nmi_poll("b3_L8099");
dmc_span(48); cycles += 6;
stk[S] = 0x80; S = (uint8_t)(S - 1);
stk[S] = 0x9B; S = (uint8_t)(S - 1);
win_L8161();
S = (uint8_t)(S + 2);
nmi_pc = 0x809C;
nmi_poll("b3_L8099");
dmc_span(48);
nmi_pc = 0x809C;
nmi_poll("b3_L8099");
b3_L809C();
return;
}
static void __attribute__((used)) b3_L809C(void) {
nmi_pc = 0x809C;
nmi_poll("b3_L809C");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x809D;
nmi_poll("b3_L809C");
A = 0x10; setZN(A);
cycles += 2;
nmi_pc = 0x809F;
nmi_poll("b3_L809C");
{ uint8_t _m = RD(0xF0); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x80A1;
nmi_poll("b3_L809C");
WR(0xF0, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80A3;
nmi_poll("b3_L809C");
A = 0x04; setZN(A);
cycles += 2;
nmi_pc = 0x80A5;
nmi_poll("b3_L809C");
{ uint8_t _m = RD(0xF2); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x80A7;
nmi_poll("b3_L809C");
WR(0xF2, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80A9;
nmi_poll("b3_L809C");
{ uint8_t _v = (uint8_t)(RD(0xF3) - 1); WR(0xF3, _v); setZN(_v); }
dmc_span(24);
cycles += 5;
nmi_pc = 0x80AB;
nmi_poll("b3_L809C");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L805A(); }
nmi_pc = 0x80AD;
nmi_poll("b3_L809C");
A = 0x27; setZN(A);
cycles += 2;
nmi_pc = 0x80AF;
nmi_poll("b3_L809C");
WR(0xF0, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80B1;
nmi_poll("b3_L809C");
WR(0xFC, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80B3;
nmi_poll("b3_L809C");
A = 0x06; setZN(A);
cycles += 2;
nmi_pc = 0x80B5;
nmi_poll("b3_L809C");
WR(0xF1, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80B7;
nmi_poll("b3_L809C");
WR(0xFD, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80B9;
nmi_poll("b3_L809C");
A = 0x03; setZN(A);
cycles += 2;
nmi_pc = 0x80BB;
nmi_poll("b3_L809C");
WR(0xF2, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80BD;
nmi_poll("b3_L809C");
A = 0x11; setZN(A);
cycles += 2;
nmi_pc = 0x80BF;
nmi_poll("b3_L809C");
WR(0xF3, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80C1;
nmi_poll("b3_L809C");
b3_L80C1();
return;
}
static void __attribute__((used)) b3_L80C1(void) {
nmi_pc = 0x80C1;
nmi_poll("b3_L80C1");
A = RD(0x0606); setZN(A);
cycles += 4;
nmi_pc = 0x80C4;
nmi_poll("b3_L80C1");
{ uint8_t _m = RD(0xF3); A = (uint8_t)(A & _m); setZN(A); }
cycles += 3;
nmi_pc = 0x80C6;
nmi_poll("b3_L80C1");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L80DC(); }
nmi_pc = 0x80C8;
nmi_poll("b3_L80C1");
{ uint8_t _m = 0x0F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x80CA;
nmi_poll("b3_L80C1");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L80D9(); }
nmi_pc = 0x80CC;
nmi_poll("b3_L80C1");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x80CD;
nmi_poll("b3_L80C1");
A = 0x40; setZN(A);
cycles += 2;
nmi_pc = 0x80CF;
nmi_poll("b3_L80C1");
{ uint8_t _m = RD(0xF0); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x80D1;
nmi_poll("b3_L80C1");
WR(0xF0, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80D3;
nmi_poll("b3_L80C1");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x80D5;
nmi_poll("b3_L80C1");
{ uint8_t _m = RD(0xF1); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x80D7;
nmi_poll("b3_L80C1");
WR(0xF1, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80D9;
nmi_poll("b3_L80C1");
b3_L80D9();
return;
}
static void __attribute__((used)) b3_L80D9(void) {
nmi_pc = 0x80D9;
nmi_poll("b3_L80D9");
nmi_poll("b3_L80D9");
dmc_span(48); cycles += 6;
stk[S] = 0x80; S = (uint8_t)(S - 1);
stk[S] = 0xDB; S = (uint8_t)(S - 1);
win_L80F4();
S = (uint8_t)(S + 2);
nmi_pc = 0x80DC;
nmi_poll("b3_L80D9");
dmc_span(48);
nmi_pc = 0x80DC;
nmi_poll("b3_L80D9");
b3_L80DC();
return;
}
static void __attribute__((used)) b3_L80DC(void) {
nmi_pc = 0x80DC;
nmi_poll("b3_L80DC");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x80DD;
nmi_poll("b3_L80DC");
A = 0x10; setZN(A);
cycles += 2;
nmi_pc = 0x80DF;
nmi_poll("b3_L80DC");
{ uint8_t _m = RD(0xFC); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x80E1;
nmi_poll("b3_L80DC");
WR(0xFC, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80E3;
nmi_poll("b3_L80DC");
WR(0xF0, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80E5;
nmi_poll("b3_L80DC");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x80E7;
nmi_poll("b3_L80DC");
{ uint8_t _m = RD(0xFD); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x80E9;
nmi_poll("b3_L80DC");
WR(0xFD, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80EB;
nmi_poll("b3_L80DC");
WR(0xF1, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x80ED;
nmi_poll("b3_L80DC");
{ uint8_t _v = RD(0xF3); P = (uint8_t)((P & 0xFE) | (_v >> 7)); _v = (uint8_t)(_v << 1); WR(0xF3, _v); setZN(_v); }
dmc_span(24);
cycles += 5;
nmi_pc = 0x80EF;
nmi_poll("b3_L80DC");
{ uint8_t _v = (uint8_t)(RD(0xF2) - 1); WR(0xF2, _v); setZN(_v); }
dmc_span(24);
cycles += 5;
nmi_pc = 0x80F1;
nmi_poll("b3_L80DC");
cycles += 2;
if ((!(P & 0x80))) { cycles += 1; __attribute__((musttail)) return b3_L80C1(); }
nmi_pc = 0x80F3;
nmi_poll("b3_L80DC");
cycles += 6;
return;
nmi_pc = 0x80F4;
nmi_poll("b3_L80DC");
}
static void __attribute__((used)) b3_entry_80F4(void) {
nmi_pc = 0x80F4;
nmi_poll("b3_entry_80F4");
A = 0x03; setZN(A);
cycles += 2;
nmi_pc = 0x80F6;
nmi_poll("b3_entry_80F4");
{ uint8_t _m = RD(0xF2); A = (uint8_t)(A ^ _m); setZN(A); }
cycles += 3;
nmi_pc = 0x80F8;
nmi_poll("b3_entry_80F4");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x80F9;
nmi_poll("b3_entry_80F4");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x80FA;
nmi_poll("b3_entry_80F4");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x80FB;
nmi_poll("b3_entry_80F4");
Y = 0x06; setZN(Y);
cycles += 2;
nmi_pc = 0x80FD;
nmi_poll("b3_entry_80F4");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x80FF;
nmi_poll("b3_entry_80F4");
stk[S] = A; S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8100;
nmi_poll("b3_entry_80F4");
A = RD(0xF2); setZN(A);
cycles += 3;
nmi_pc = 0x8102;
nmi_poll("b3_entry_80F4");
WR(0xFB, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8104;
nmi_poll("b3_entry_80F4");
{ uint8_t _m = 0x01; uint8_t _r = (uint8_t)(A - _m); P = (uint8_t)((P & 0x7C) | (A >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x8106;
nmi_poll("b3_entry_80F4");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L810F(); }
nmi_pc = 0x8108;
nmi_poll("b3_entry_80F4");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x8109;
nmi_poll("b3_entry_80F4");
{ uint8_t _m = 0x0F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x810B;
nmi_poll("b3_entry_80F4");
{ uint8_t _m = 0x80; A = (uint8_t)(A | _m); setZN(A); }
cycles += 2;
nmi_pc = 0x810D;
nmi_poll("b3_entry_80F4");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L812A(); }
nmi_pc = 0x810F;
nmi_poll("b3_entry_80F4");
b3_L810F();
return;
}
static void __attribute__((used)) b3_L810F(void) {
nmi_pc = 0x810F;
nmi_poll("b3_L810F");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x8110;
nmi_poll("b3_L810F");
{ uint8_t _m = 0x30; A = (uint8_t)(A | _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8112;
nmi_poll("b3_L810F");
WR((uint16_t)(0x4000 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8115;
nmi_poll("b3_L810F");
A = 0x10; setZN(A);
cycles += 2;
nmi_pc = 0x8117;
nmi_poll("b3_L810F");
Y = 0x05; setZN(Y);
cycles += 2;
nmi_pc = 0x8119;
nmi_poll("b3_L810F");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
{ uint8_t _m = RD((uint16_t)(_cycpp + Y)); A = (uint8_t)(A & _m); setZN(A); }
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x811B;
nmi_poll("b3_L810F");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L812D(); }
nmi_pc = 0x811D;
nmi_poll("b3_L810F");
A = 0x08; setZN(A);
cycles += 2;
nmi_pc = 0x811F;
nmi_poll("b3_L810F");
Y = RD(0xFB); setZN(Y);
cycles += 3;
nmi_pc = 0x8121;
nmi_poll("b3_L810F");
WR((uint16_t)(0x06DB + Y), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8124;
nmi_poll("b3_L810F");
WR((uint16_t)(0x4001 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8127;
nmi_poll("b3_L810F");
nmi_poll("b3_L810F");
cycles += 3;
__attribute__((musttail)) return win_L8137();
nmi_pc = 0x812A;
nmi_poll("b3_L810F");
}
static void __attribute__((used)) b3_L812A(void) {
nmi_pc = 0x812A;
nmi_poll("b3_L812A");
WR((uint16_t)(0x4000 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x812D;
nmi_poll("b3_L812A");
b3_L812D();
return;
}
static void __attribute__((used)) b3_L812D(void) {
nmi_pc = 0x812D;
nmi_poll("b3_L812D");
Y = 0x08; setZN(Y);
cycles += 2;
nmi_pc = 0x812F;
nmi_poll("b3_L812D");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8131;
nmi_poll("b3_L812D");
cycles += 2;
if ((!(P & 0x80))) { cycles += 1; __attribute__((musttail)) return b3_L8160(); }
nmi_pc = 0x8133;
nmi_poll("b3_L812D");
{ uint8_t _m = 0x7F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8135;
nmi_poll("b3_L812D");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8137;
nmi_poll("b3_L812D");
b3_entry_8137();
return;
}
static void __attribute__((used)) b3_entry_8137(void) {
nmi_pc = 0x8137;
nmi_poll("b3_entry_8137");
Y = 0x07; setZN(Y);
cycles += 2;
nmi_pc = 0x8139;
nmi_poll("b3_entry_8137");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x813B;
nmi_poll("b3_entry_8137");
WR((uint16_t)(0x4002 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x813E;
nmi_poll("b3_entry_8137");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x813F;
nmi_poll("b3_entry_8137");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8141;
nmi_poll("b3_entry_8137");
{ uint8_t _m = 0x18; A = (uint8_t)(A | _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8143;
nmi_poll("b3_entry_8137");
Y = RD(0xFB); setZN(Y);
cycles += 3;
nmi_pc = 0x8145;
nmi_poll("b3_entry_8137");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8150(); }
nmi_pc = 0x8147;
nmi_poll("b3_entry_8137");
{ uint8_t _m = 0x01; uint8_t _r = (uint8_t)(Y - _m); P = (uint8_t)((P & 0x7C) | (Y >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x8149;
nmi_poll("b3_entry_8137");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8150(); }
nmi_pc = 0x814B;
nmi_poll("b3_entry_8137");
{ uint8_t _m = RD((uint16_t)(0x06D7 + Y)); uint8_t _r = (uint8_t)(A - _m); P = (uint8_t)((P & 0x7C) | (A >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 4 + ((((0x6D7 + Y) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x814E;
nmi_poll("b3_entry_8137");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8160(); }
nmi_pc = 0x8150;
nmi_poll("b3_entry_8137");
b3_L8150();
return;
}
static void __attribute__((used)) b3_L8150(void) {
nmi_pc = 0x8150;
nmi_poll("b3_L8150");
WR((uint16_t)(0x4003 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8153;
nmi_poll("b3_L8150");
WR((uint16_t)(0x06D7 + Y), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8156;
nmi_poll("b3_L8150");
A = RD((uint16_t)(0x06DB + Y)); setZN(A);
cycles += 4 + ((((0x6DB + Y) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x8159;
nmi_poll("b3_L8150");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8160(); }
nmi_pc = 0x815B;
nmi_poll("b3_L8150");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x815D;
nmi_poll("b3_L8150");
WR((uint16_t)(0x06D7 + Y), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8160;
nmi_poll("b3_L8150");
b3_L8160();
return;
}
static void __attribute__((used)) b3_L8160(void) {
nmi_pc = 0x8160;
nmi_poll("b3_L8160");
cycles += 6;
return;
nmi_pc = 0x8161;
nmi_poll("b3_L8160");
}
static void __attribute__((used)) b3_entry_8161(void) {
nmi_pc = 0x8161;
nmi_poll("b3_entry_8161");
Y = 0x05; setZN(Y);
cycles += 2;
nmi_pc = 0x8163;
nmi_poll("b3_entry_8161");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8165;
nmi_poll("b3_entry_8161");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x8166;
nmi_poll("b3_entry_8161");
{ uint8_t _m = 0xF0; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8168;
nmi_poll("b3_entry_8161");
WR(0x00F6, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x816A;
nmi_poll("b3_entry_8161");
{ uint8_t _m = 0x20; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x816C;
nmi_poll("b3_entry_8161");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8174(); }
nmi_pc = 0x816E;
nmi_poll("b3_entry_8161");
A = 0x0F; setZN(A);
cycles += 2;
nmi_pc = 0x8170;
nmi_poll("b3_entry_8161");
WR(0xF7, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8172;
nmi_poll("b3_entry_8161");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L81B4(); }
nmi_pc = 0x8174;
nmi_poll("b3_entry_8161");
b3_L8174();
return;
}
static void __attribute__((used)) b3_L8174(void) {
nmi_pc = 0x8174;
nmi_poll("b3_L8174");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x8175;
nmi_poll("b3_L8174");
{ uint8_t _m = 0x0F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8177;
nmi_poll("b3_L8174");
WR(0xF7, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8179;
nmi_poll("b3_L8174");
Y = RD(0xF3); setZN(Y);
cycles += 3;
nmi_pc = 0x817B;
nmi_poll("b3_L8174");
Y = (uint8_t)(Y - 1); setZN(Y);
cycles += 2;
nmi_pc = 0x817C;
nmi_poll("b3_L8174");
X = RD((uint16_t)(0x06C7 + Y)); setZN(X);
cycles += 4 + ((((0x6C7 + Y) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x817F;
nmi_poll("b3_L8174");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L81B4(); }
nmi_pc = 0x8181;
nmi_poll("b3_L8174");
X = (uint8_t)(X - 1); setZN(X);
cycles += 2;
nmi_pc = 0x8182;
nmi_poll("b3_L8174");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x8183;
nmi_poll("b3_L8174");
WR((uint16_t)(0x06C7 + Y), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8186;
nmi_poll("b3_L8174");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L81B4(); }
nmi_pc = 0x8188;
nmi_poll("b3_L8174");
A = RD(0xF7); setZN(A);
cycles += 3;
nmi_pc = 0x818A;
nmi_poll("b3_L8174");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x818B;
nmi_poll("b3_L8174");
{ uint8_t _m = 0x01; uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x818D;
nmi_poll("b3_L8174");
{ uint8_t _m = 0x0F; uint8_t _r = (uint8_t)(A - _m); P = (uint8_t)((P & 0x7C) | (A >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x818F;
nmi_poll("b3_L8174");
WR(0xF7, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8191;
nmi_poll("b3_L8174");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8198(); }
nmi_pc = 0x8193;
nmi_poll("b3_L8174");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8195;
nmi_poll("b3_L8174");
WR((uint16_t)(0x06CF + Y), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8198;
nmi_poll("b3_L8174");
b3_L8198();
return;
}
static void __attribute__((used)) b3_L8198(void) {
nmi_pc = 0x8198;
nmi_poll("b3_L8198");
A = RD(0xF7); setZN(A);
cycles += 3;
nmi_pc = 0x819A;
nmi_poll("b3_L8198");
{ uint8_t _m = RD(0x00F6); A = (uint8_t)(A | _m); setZN(A); }
cycles += 3;
nmi_pc = 0x819C;
nmi_poll("b3_L8198");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x819D;
nmi_poll("b3_L8198");
Y = 0x05; setZN(Y);
cycles += 2;
nmi_pc = 0x819F;
nmi_poll("b3_L8198");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x81A1;
nmi_poll("b3_L8198");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x81A2;
nmi_poll("b3_L8198");
{ uint8_t _m = 0x0F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x81A4;
nmi_poll("b3_L8198");
WR(0xF7, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x81A6;
nmi_poll("b3_L8198");
Y = RD(0xF3); setZN(Y);
cycles += 3;
nmi_pc = 0x81A8;
nmi_poll("b3_L8198");
Y = (uint8_t)(Y - 1); setZN(Y);
cycles += 2;
nmi_pc = 0x81A9;
nmi_poll("b3_L8198");
X = RD((uint16_t)(0x06C7 + Y)); setZN(X);
cycles += 4 + ((((0x6C7 + Y) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x81AC;
nmi_poll("b3_L8198");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L81B4(); }
nmi_pc = 0x81AE;
nmi_poll("b3_L8198");
A = RD((uint16_t)(0x06CF + Y)); setZN(A);
cycles += 4 + ((((0x6CF + Y) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x81B1;
nmi_poll("b3_L8198");
WR((uint16_t)(0x06C7 + Y), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x81B4;
nmi_poll("b3_L8198");
b3_L81B4();
return;
}
static void __attribute__((used)) b3_L81B4(void) {
nmi_pc = 0x81B4;
nmi_poll("b3_L81B4");
X = RD(0xF2); setZN(X);
cycles += 3;
nmi_pc = 0x81B6;
nmi_poll("b3_L81B4");
A = RD((uint16_t)(0x060A + X)); setZN(A);
cycles += 4 + ((((0x60A + X) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x81B9;
nmi_poll("b3_L81B4");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x81BA;
nmi_poll("b3_L81B4");
{ uint8_t _m = RD(0xF7); uint16_t _r = (uint16_t)A - _m - ((P & 1) ? 0 : 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0 : 0x01) | ((((A ^ _m) & (A ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x81BC;
nmi_poll("b3_L81B4");
cycles += 2;
if ((!(P & 0x80))) { cycles += 1; __attribute__((musttail)) return b3_L81C0(); }
nmi_pc = 0x81BE;
nmi_poll("b3_L81B4");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x81C0;
nmi_poll("b3_L81B4");
b3_L81C0();
return;
}
static void __attribute__((used)) b3_L81C0(void) {
nmi_pc = 0x81C0;
nmi_poll("b3_L81C0");
{ uint8_t _m = RD(0x00F6); A = (uint8_t)(A | _m); setZN(A); }
cycles += 3;
nmi_pc = 0x81C2;
nmi_poll("b3_L81C0");
Y = 0x06; setZN(Y);
cycles += 2;
nmi_pc = 0x81C4;
nmi_poll("b3_L81C0");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x81C6;
nmi_poll("b3_L81C0");
X = RD(0xF3); setZN(X);
cycles += 3;
nmi_pc = 0x81C8;
nmi_poll("b3_L81C0");
X = (uint8_t)(X - 1); setZN(X);
cycles += 2;
nmi_pc = 0x81C9;
nmi_poll("b3_L81C0");
A = RD((uint16_t)(0x06AF + X)); setZN(A);
cycles += 4 + ((((0x6AF + X) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x81CC;
nmi_poll("b3_L81C0");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L81CF(); }
nmi_pc = 0x81CE;
nmi_poll("b3_L81C0");
cycles += 6;
return;
nmi_pc = 0x81CF;
nmi_poll("b3_L81C0");
}
static void __attribute__((used)) b3_L81CF(void) {
nmi_pc = 0x81CF;
nmi_poll("b3_L81CF");
A = RD(0xF8); setZN(A);
cycles += 3;
nmi_pc = 0x81D1;
nmi_poll("b3_L81CF");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x81D2;
nmi_poll("b3_L81CF");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x81D3;
nmi_poll("b3_L81CF");
A = RD((uint16_t)(0x81E0 + Y)); setZN(A);
cycles += 4 + ((((0x81E0 + Y) & 0xFF00) != 0x8100) ? 1 : 0);
nmi_pc = 0x81D6;
nmi_poll("b3_L81CF");
WR(0x00F9, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x81D8;
nmi_poll("b3_L81CF");
A = RD((uint16_t)(0x81E1 + Y)); setZN(A);
cycles += 4 + ((((0x81E1 + Y) & 0xFF00) != 0x8100) ? 1 : 0);
nmi_pc = 0x81DB;
nmi_poll("b3_L81CF");
WR(0xFA, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x81DD;
nmi_poll("b3_L81CF");
nmi_poll("b3_L81CF");
cycles += 5;
__attribute__((musttail)) return b3_vec_00F9();
nmi_pc = 0x81E0;
nmi_poll("b3_L81CF");
}
static void __attribute__((used)) b3_entry_81F0(void) {
nmi_pc = 0x81F0;
nmi_poll("b3_entry_81F0");
A = 0x01; setZN(A);
cycles += 2;
nmi_pc = 0x81F2;
nmi_poll("b3_entry_81F0");
b3_L81F2();
return;
}
static void __attribute__((used)) b3_L81F2(void) {
nmi_pc = 0x81F2;
nmi_poll("b3_L81F2");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x81F3;
nmi_poll("b3_L81F2");
{ uint8_t _m = RD((uint16_t)(0x06B7 + X)); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4 + ((((0x6B7 + X) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x81F6;
nmi_poll("b3_L81F2");
Y = 0x07; setZN(Y);
cycles += 2;
nmi_pc = 0x81F8;
nmi_poll("b3_L81F2");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x81FA;
nmi_poll("b3_L81F2");
A = RD((uint16_t)(0x06BF + X)); setZN(A);
cycles += 4 + ((((0x6BF + X) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x81FD;
nmi_poll("b3_L81F2");
{ uint8_t _m = 0x00; uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x81FF;
nmi_poll("b3_L81F2");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8200;
nmi_poll("b3_L81F2");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8202;
nmi_poll("b3_L81F2");
nmi_poll("b3_L81F2");
cycles += 3;
__attribute__((musttail)) return win_L8217();
nmi_pc = 0x8205;
nmi_poll("b3_L81F2");
}
static void __attribute__((used)) b3_entry_8205(void) {
nmi_pc = 0x8205;
nmi_poll("b3_entry_8205");
A = 0x02; setZN(A);
cycles += 2;
nmi_pc = 0x8207;
nmi_poll("b3_entry_8205");
nmi_poll("b3_entry_8205");
cycles += 3;
__attribute__((musttail)) return win_L81F2();
nmi_pc = 0x820A;
nmi_poll("b3_entry_8205");
}
static void __attribute__((used)) b3_entry_820A(void) {
nmi_pc = 0x820A;
nmi_poll("b3_entry_820A");
A = RD((uint16_t)(0x06B7 + X)); setZN(A);
cycles += 4 + ((((0x6B7 + X) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x820D;
nmi_poll("b3_entry_820A");
Y = 0x07; setZN(Y);
cycles += 2;
nmi_pc = 0x820F;
nmi_poll("b3_entry_820A");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8211;
nmi_poll("b3_entry_820A");
A = RD((uint16_t)(0x06BF + X)); setZN(A);
cycles += 4 + ((((0x6BF + X) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x8214;
nmi_poll("b3_entry_820A");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8215;
nmi_poll("b3_entry_820A");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8217;
nmi_poll("b3_entry_820A");
b3_entry_8217();
return;
}
static void __attribute__((used)) b3_entry_8217(void) {
nmi_pc = 0x8217;
nmi_poll("b3_entry_8217");
A = RD(0xF8); setZN(A);
cycles += 3;
nmi_pc = 0x8219;
nmi_poll("b3_entry_8217");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x821A;
nmi_poll("b3_entry_8217");
{ uint8_t _m = 0x01; uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x821C;
nmi_poll("b3_entry_8217");
{ uint8_t _m = 0x08; uint8_t _r = (uint8_t)(A - _m); P = (uint8_t)((P & 0x7C) | (A >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x821E;
nmi_poll("b3_entry_8217");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8222(); }
nmi_pc = 0x8220;
nmi_poll("b3_entry_8217");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8222;
nmi_poll("b3_entry_8217");
b3_L8222();
return;
}
static void __attribute__((used)) b3_L8222(void) {
nmi_pc = 0x8222;
nmi_poll("b3_L8222");
WR(0xF8, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8224;
nmi_poll("b3_L8222");
cycles += 6;
return;
nmi_pc = 0x8225;
nmi_poll("b3_L8222");
}
static void __attribute__((used)) b3_entry_8225(void) {
nmi_pc = 0x8225;
nmi_poll("b3_entry_8225");
A = RD((uint16_t)(0x06B7 + X)); setZN(A);
cycles += 4 + ((((0x6B7 + X) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x8228;
nmi_poll("b3_entry_8225");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x8229;
nmi_poll("b3_entry_8225");
{ uint8_t _m = 0x01; uint16_t _r = (uint16_t)A - _m - ((P & 1) ? 0 : 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0 : 0x01) | ((((A ^ _m) & (A ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x822B;
nmi_poll("b3_entry_8225");
b3_entry_822B();
return;
}
static void __attribute__((used)) b3_entry_822B(void) {
nmi_pc = 0x822B;
nmi_poll("b3_entry_822B");
Y = 0x07; setZN(Y);
cycles += 2;
nmi_pc = 0x822D;
nmi_poll("b3_entry_822B");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x822F;
nmi_poll("b3_entry_822B");
A = RD((uint16_t)(0x06BF + X)); setZN(A);
cycles += 4 + ((((0x6BF + X) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x8232;
nmi_poll("b3_entry_822B");
{ uint8_t _m = 0x00; uint16_t _r = (uint16_t)A - _m - ((P & 1) ? 0 : 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0 : 0x01) | ((((A ^ _m) & (A ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x8234;
nmi_poll("b3_entry_822B");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8235;
nmi_poll("b3_entry_822B");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8237;
nmi_poll("b3_entry_822B");
nmi_poll("b3_entry_822B");
cycles += 3;
__attribute__((musttail)) return win_L8217();
nmi_pc = 0x823A;
nmi_poll("b3_entry_822B");
}
static void __attribute__((used)) b3_entry_823A(void) {
nmi_pc = 0x823A;
nmi_poll("b3_entry_823A");
A = RD((uint16_t)(0x06B7 + X)); setZN(A);
cycles += 4 + ((((0x6B7 + X) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x823D;
nmi_poll("b3_entry_823A");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x823E;
nmi_poll("b3_entry_823A");
{ uint8_t _m = 0x02; uint16_t _r = (uint16_t)A - _m - ((P & 1) ? 0 : 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0 : 0x01) | ((((A ^ _m) & (A ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x8240;
nmi_poll("b3_entry_823A");
nmi_poll("b3_entry_823A");
cycles += 3;
__attribute__((musttail)) return win_L822B();
nmi_pc = 0x8243;
nmi_poll("b3_entry_823A");
}
static void __attribute__((used)) b3_L8243(void) {
nmi_pc = 0x8243;
nmi_poll("b3_L8243");
WR(0xF5, X);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8245;
nmi_poll("b3_L8243");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8247;
nmi_poll("b3_L8243");
WR((uint16_t)(0x0600 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x824A;
nmi_poll("b3_L8243");
Y = (uint8_t)(Y - 1); setZN(Y);
cycles += 2;
nmi_pc = 0x824B;
nmi_poll("b3_L8243");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x824C;
nmi_poll("b3_L8243");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x824D;
nmi_poll("b3_L8243");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x824E;
nmi_poll("b3_L8243");
A = RD((uint16_t)(0x877D + Y)); setZN(A);
cycles += 4 + ((((0x877D + Y) & 0xFF00) != 0x8700) ? 1 : 0);
nmi_pc = 0x8251;
nmi_poll("b3_L8243");
WR(0xF0, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8253;
nmi_poll("b3_L8243");
A = RD((uint16_t)(0x877E + Y)); setZN(A);
cycles += 4 + ((((0x877E + Y) & 0xFF00) != 0x8700) ? 1 : 0);
nmi_pc = 0x8256;
nmi_poll("b3_L8243");
WR(0xF1, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8258;
nmi_poll("b3_L8243");
Y = 0x00; setZN(Y);
cycles += 2;
nmi_pc = 0x825A;
nmi_poll("b3_L8243");
b3_L825A();
return;
}
static void __attribute__((used)) b3_L825A(void) {
nmi_pc = 0x825A;
nmi_poll("b3_L825A");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x825C;
nmi_poll("b3_L825A");
cycles += 2;
if ((!(P & 0x80))) { cycles += 1; __attribute__((musttail)) return b3_L8266(); }
nmi_pc = 0x825E;
nmi_poll("b3_L825A");
X = 0x0F; setZN(X);
cycles += 2;
nmi_pc = 0x8260;
nmi_poll("b3_L825A");
sync_dots(); dmc_poll();
cycles += 3; sync_dots();
dmc_apply_4015(X);
dmc_span(1); cycles += 1; sync_dots();
nmi_pc = 0x8263;
nmi_poll("b3_L825A");
X = RD(0xF5); setZN(X);
cycles += 3;
nmi_pc = 0x8265;
nmi_poll("b3_L825A");
cycles += 6;
return;
nmi_pc = 0x8266;
nmi_poll("b3_L825A");
}
static void __attribute__((used)) b3_L8266(void) {
nmi_pc = 0x8266;
nmi_poll("b3_L8266");
WR(0xF4, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8268;
nmi_poll("b3_L8266");
A = 0x08; setZN(A);
cycles += 2;
nmi_pc = 0x826A;
nmi_poll("b3_L8266");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x826B;
nmi_poll("b3_L8266");
{ uint8_t _m = RD(0xF4); uint16_t _r = (uint16_t)A - _m - ((P & 1) ? 0 : 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0 : 0x01) | ((((A ^ _m) & (A ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x826D;
nmi_poll("b3_L8266");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x826E;
nmi_poll("b3_L8266");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8270;
nmi_poll("b3_L8266");
WR((uint16_t)(0x06A7 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8273;
nmi_poll("b3_L8266");
WR((uint16_t)(0x06AF + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8276;
nmi_poll("b3_L8266");
WR(0x06DA, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8279;
nmi_poll("b3_L8266");
WR(0x06D9, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x827C;
nmi_poll("b3_L8266");
WR((uint16_t)(0x06C7 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x827F;
nmi_poll("b3_L8266");
WR((uint16_t)(0x06CF + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8282;
nmi_poll("b3_L8266");
A = RD(0xF4); setZN(A);
cycles += 3;
nmi_pc = 0x8284;
nmi_poll("b3_L8266");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x8285;
nmi_poll("b3_L8266");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x8286;
nmi_poll("b3_L8266");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x8287;
nmi_poll("b3_L8266");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x8288;
nmi_poll("b3_L8266");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x8289;
nmi_poll("b3_L8266");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x828A;
nmi_poll("b3_L8266");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x828C;
nmi_poll("b3_L8266");
WR((uint16_t)(0x0627 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x828F;
nmi_poll("b3_L8266");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8290;
nmi_poll("b3_L8266");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8292;
nmi_poll("b3_L8266");
WR((uint16_t)(0x0628 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8295;
nmi_poll("b3_L8266");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8297;
nmi_poll("b3_L8266");
WR((uint16_t)(0x062C + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x829A;
nmi_poll("b3_L8266");
A = 0x0F; setZN(A);
cycles += 2;
nmi_pc = 0x829C;
nmi_poll("b3_L8266");
WR((uint16_t)(0x0630 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x829F;
nmi_poll("b3_L8266");
A = RD(0xF4); setZN(A);
cycles += 3;
nmi_pc = 0x82A1;
nmi_poll("b3_L8266");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x82A2;
nmi_poll("b3_L8266");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x82A3;
nmi_poll("b3_L8266");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x82A4;
nmi_poll("b3_L8266");
A = 0x01; setZN(A);
cycles += 2;
nmi_pc = 0x82A6;
nmi_poll("b3_L8266");
WR((uint16_t)(0x0607 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x82A9;
nmi_poll("b3_L8266");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x82AA;
nmi_poll("b3_L8266");
X = RD(0xF4); setZN(X);
cycles += 3;
nmi_pc = 0x82AC;
nmi_poll("b3_L8266");
b3_L82AC();
return;
}
static void __attribute__((used)) b3_L82AC(void) {
b3_L82AC_top:;
nmi_pc = 0x82AC;
nmi_poll("b3_L82AC");
{ uint8_t _c = (uint8_t)(P & 1); P = (uint8_t)((P & 0xFE) | (A >> 7)); A = (uint8_t)((A << 1) | _c); setZN(A); }
cycles += 2;
nmi_pc = 0x82AD;
nmi_poll("b3_L82AC");
X = (uint8_t)(X - 1); setZN(X);
cycles += 2;
nmi_pc = 0x82AE;
nmi_poll("b3_L82AC");
cycles += 2;
nmi_pc = 0x82AC;
if ((!(P & 0x80))) { cycles += 1; nmi_poll("b3_L82AC"); goto b3_L82AC_top; }
nmi_pc = 0x82B0;
nmi_poll("b3_L82AC");
{ uint8_t _m = RD(0x0606); A = (uint8_t)(A | _m); setZN(A); }
cycles += 4;
nmi_pc = 0x82B3;
nmi_poll("b3_L82AC");
WR(0x0606, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x82B6;
nmi_poll("b3_L82AC");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x82B7;
nmi_poll("b3_L82AC");
cycles += 2;
if ((!(P & 0x80))) { cycles += 1; __attribute__((musttail)) return b3_L825A(); }
nmi_pc = 0x82B9;
nmi_poll("b3_L82AC");
b3_entry_82B9();
return;
}
static void __attribute__((used)) b3_entry_82B9(void) {
nmi_pc = 0x82B9;
nmi_poll("b3_entry_82B9");
A = 0xCF; setZN(A);
cycles += 2;
nmi_pc = 0x82BB;
nmi_poll("b3_entry_82B9");
Y = 0x05; setZN(Y);
cycles += 2;
nmi_pc = 0x82BD;
nmi_poll("b3_entry_82B9");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
{ uint8_t _m = RD((uint16_t)(_cycpp + Y)); A = (uint8_t)(A & _m); setZN(A); }
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x82BF;
nmi_poll("b3_entry_82B9");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x82C1;
nmi_poll("b3_entry_82B9");
Y = 0x00; setZN(Y);
cycles += 2;
nmi_pc = 0x82C3;
nmi_poll("b3_entry_82B9");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x82C5;
nmi_poll("b3_entry_82B9");
WR(0xF4, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x82C7;
nmi_poll("b3_entry_82B9");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x82C8;
nmi_poll("b3_entry_82B9");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x82CA;
nmi_poll("b3_entry_82B9");
WR(0xF5, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x82CC;
nmi_poll("b3_entry_82B9");
Y = (uint8_t)(Y - 1); setZN(Y);
cycles += 2;
nmi_pc = 0x82CD;
nmi_poll("b3_entry_82B9");
b3_L82CD();
return;
}
static void __attribute__((used)) b3_L82CD(void) {
b3_L82CD_top:;
nmi_pc = 0x82CD;
nmi_poll("b3_L82CD");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x82CF;
nmi_poll("b3_L82CD");
cycles += 2;
if ((!(P & 0x80))) { cycles += 1; __attribute__((musttail)) return b3_L82F2(); }
nmi_pc = 0x82D1;
nmi_poll("b3_L82CD");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x82D2;
nmi_poll("b3_L82CD");
{ uint8_t _m = 0xE0; uint8_t _r = (uint8_t)(A - _m); P = (uint8_t)((P & 0x7C) | (A >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x82D4;
nmi_poll("b3_L82CD");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b3_L82DB(); }
nmi_pc = 0x82D6;
nmi_poll("b3_L82CD");
nmi_poll("b3_L82CD");
dmc_span(48); cycles += 6;
stk[S] = 0x82; S = (uint8_t)(S - 1);
stk[S] = 0xD8; S = (uint8_t)(S - 1);
{ uint8_t _uw_s = S; win_L837A(); if (S != _uw_s) return; }
S = (uint8_t)(S + 2);
nmi_pc = 0x82D9;
nmi_poll("b3_L82CD");
dmc_span(48);
nmi_pc = 0x82D9;
nmi_poll("b3_L82CD");
cycles += 2;
nmi_pc = 0x82CD;
if ((!(P & 0x80))) { cycles += 1; nmi_poll("b3_L82CD"); goto b3_L82CD_top; }
nmi_pc = 0x82DB;
nmi_poll("b3_L82CD");
b3_L82DB();
return;
}
static void __attribute__((used)) b3_L82DB(void) {
nmi_pc = 0x82DB;
nmi_poll("b3_L82DB");
{ uint8_t _m = 0xB0; uint8_t _r = (uint8_t)(A - _m); P = (uint8_t)((P & 0x7C) | (A >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x82DD;
nmi_poll("b3_L82DB");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b3_L82E2(); }
nmi_pc = 0x82DF;
nmi_poll("b3_L82DB");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x82E0;
nmi_poll("b3_L82DB");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L82CD(); }
nmi_pc = 0x82E2;
nmi_poll("b3_L82DB");
b3_L82E2();
return;
}
static void __attribute__((used)) b3_L82E2(void) {
nmi_pc = 0x82E2;
nmi_poll("b3_L82E2");
{ uint8_t _m = 0x3F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x82E4;
nmi_poll("b3_L82E2");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x82E5;
nmi_poll("b3_L82E2");
A = RD((uint16_t)(0x8586 + X)); setZN(A);
cycles += 4 + ((((0x8586 + X) & 0xFF00) != 0x8500) ? 1 : 0);
nmi_pc = 0x82E8;
nmi_poll("b3_L82E2");
X = RD(0xF2); setZN(X);
cycles += 3;
nmi_pc = 0x82EA;
nmi_poll("b3_L82E2");
WR((uint16_t)(0x0607 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x82ED;
nmi_poll("b3_L82E2");
WR((uint16_t)(0x0608 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x82F0;
nmi_poll("b3_L82E2");
cycles += 2;
if ((!(P & 0x80))) { cycles += 1; __attribute__((musttail)) return b3_L82CD(); }
nmi_pc = 0x82F2;
nmi_poll("b3_L82E2");
b3_L82F2();
return;
}
static void __attribute__((used)) b3_L82F2(void) {
nmi_pc = 0x82F2;
nmi_poll("b3_L82F2");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x82F3;
nmi_poll("b3_L82F2");
stk[S] = A; S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x82F4;
nmi_poll("b3_L82F2");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x82F5;
nmi_poll("b3_L82F2");
Y = 0x00; setZN(Y);
cycles += 2;
nmi_pc = 0x82F7;
nmi_poll("b3_L82F2");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x82F8;
nmi_poll("b3_L82F2");
{ uint8_t _m = RD(0xF4); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x82FA;
nmi_poll("b3_L82F2");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x82FC;
nmi_poll("b3_L82F2");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x82FD;
nmi_poll("b3_L82F2");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x82FF;
nmi_poll("b3_L82F2");
{ uint8_t _m = RD(0xF5); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x8301;
nmi_poll("b3_L82F2");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8303;
nmi_poll("b3_L82F2");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x8304;
nmi_poll("b3_L82F2");
X = 0x05; setZN(X);
cycles += 2;
nmi_pc = 0x8306;
nmi_poll("b3_L82F2");
{ uint8_t _m = RD(0xF3); uint8_t _r = (uint8_t)(X - _m); P = (uint8_t)((P & 0x7C) | (X >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 3;
nmi_pc = 0x8308;
nmi_poll("b3_L82F2");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8310(); }
nmi_pc = 0x830A;
nmi_poll("b3_L82F2");
X = 0x01; setZN(X);
cycles += 2;
nmi_pc = 0x830C;
nmi_poll("b3_L82F2");
{ uint8_t _m = RD(0xF3); uint8_t _r = (uint8_t)(X - _m); P = (uint8_t)((P & 0x7C) | (X >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 3;
nmi_pc = 0x830E;
nmi_poll("b3_L82F2");
cycles += 2;
if ((!(P & 0x01))) { cycles += 1; __attribute__((musttail)) return b3_L831C(); }
nmi_pc = 0x8310;
nmi_poll("b3_L82F2");
b3_L8310();
return;
}
static void __attribute__((used)) b3_L8310(void) {
nmi_pc = 0x8310;
nmi_poll("b3_L8310");
{ uint8_t _m = 0x10; uint8_t _r = (uint8_t)(A - _m); P = (uint8_t)((P & 0x7C) | (A >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x8312;
nmi_poll("b3_L8310");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8323(); }
nmi_pc = 0x8314;
nmi_poll("b3_L8310");
WR(0xF4, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8316;
nmi_poll("b3_L8310");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8318;
nmi_poll("b3_L8310");
WR(0xF5, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x831A;
nmi_poll("b3_L8310");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L834A(); }
nmi_pc = 0x831C;
nmi_poll("b3_L8310");
b3_L831C();
return;
}
static void __attribute__((used)) b3_L831C(void) {
nmi_pc = 0x831C;
nmi_poll("b3_L831C");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x831D;
nmi_poll("b3_L831C");
{ uint8_t _m = 0x0F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x831F;
nmi_poll("b3_L831C");
{ uint8_t _m = 0x0C; uint8_t _r = (uint8_t)(A - _m); P = (uint8_t)((P & 0x7C) | (A >= _m ? 1 : 0) | (_r == 0 ? 2 : 0) | (_r & 0x80)); }
cycles += 2;
nmi_pc = 0x8321;
nmi_poll("b3_L831C");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L832D(); }
nmi_pc = 0x8323;
nmi_poll("b3_L831C");
b3_L8323();
return;
}
static void __attribute__((used)) b3_L8323(void) {
nmi_pc = 0x8323;
nmi_poll("b3_L8323");
Y = 0x05; setZN(Y);
cycles += 2;
nmi_pc = 0x8325;
nmi_poll("b3_L8323");
A = 0x20; setZN(A);
cycles += 2;
nmi_pc = 0x8327;
nmi_poll("b3_L8323");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
{ uint8_t _m = RD((uint16_t)(_cycpp + Y)); A = (uint8_t)(A | _m); setZN(A); }
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8329;
nmi_poll("b3_L8323");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x832B;
nmi_poll("b3_L8323");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8366(); }
nmi_pc = 0x832D;
nmi_poll("b3_L8323");
b3_L832D();
return;
}
static void __attribute__((used)) b3_L832D(void) {
nmi_pc = 0x832D;
nmi_poll("b3_L832D");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x832E;
nmi_poll("b3_L832D");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x832F;
nmi_poll("b3_L832D");
A = RD((uint16_t)(0x856E + Y)); setZN(A);
cycles += 4 + ((((0x856E + Y) & 0xFF00) != 0x8500) ? 1 : 0);
nmi_pc = 0x8332;
nmi_poll("b3_L832D");
WR(0xF4, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8334;
nmi_poll("b3_L832D");
A = RD((uint16_t)(0x856F + Y)); setZN(A);
cycles += 4 + ((((0x856F + Y) & 0xFF00) != 0x8500) ? 1 : 0);
nmi_pc = 0x8337;
nmi_poll("b3_L832D");
WR(0xF5, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8339;
nmi_poll("b3_L832D");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x833A;
nmi_poll("b3_L832D");
{ uint8_t _m = 0xF0; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x833C;
nmi_poll("b3_L832D");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x833D;
nmi_poll("b3_L832D");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x833E;
nmi_poll("b3_L832D");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x833F;
nmi_poll("b3_L832D");
P = (uint8_t)((P & 0x7C) | (A & 1)); A = (uint8_t)(A >> 1); setZN(A);
cycles += 2;
nmi_pc = 0x8340;
nmi_poll("b3_L832D");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x8341;
nmi_poll("b3_L832D");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L834A(); }
nmi_pc = 0x8343;
nmi_poll("b3_L832D");
b3_L8343();
return;
}
static void __attribute__((used)) b3_L8343(void) {
b3_L8343_top:;
nmi_pc = 0x8343;
nmi_poll("b3_L8343");
{ uint8_t _v = RD(0xF5); P = (uint8_t)((P & 0xFE) | (_v & 1)); _v = (uint8_t)(_v >> 1); WR(0xF5, _v); setZN(_v); }
dmc_span(24);
cycles += 5;
nmi_pc = 0x8345;
nmi_poll("b3_L8343");
{ uint8_t _v = RD(0xF4); uint8_t _c = (uint8_t)((P & 1) << 7); P = (uint8_t)((P & 0xFE) | (_v & 1)); _v = (uint8_t)(_c | (_v >> 1)); WR(0xF4, _v); setZN(_v); }
dmc_span(24);
cycles += 5;
nmi_pc = 0x8347;
nmi_poll("b3_L8343");
X = (uint8_t)(X - 1); setZN(X);
cycles += 2;
nmi_pc = 0x8348;
nmi_poll("b3_L8343");
cycles += 2;
nmi_pc = 0x8343;
if ((!(P & 0x02))) { cycles += 1; nmi_poll("b3_L8343"); goto b3_L8343_top; }
nmi_pc = 0x834A;
nmi_poll("b3_L8343");
b3_L834A();
return;
}
static void __attribute__((used)) b3_L834A(void) {
nmi_pc = 0x834A;
nmi_poll("b3_L834A");
A = RD(0xF4); setZN(A);
cycles += 3;
nmi_pc = 0x834C;
nmi_poll("b3_L834A");
X = RD(0xF3); setZN(X);
cycles += 3;
nmi_pc = 0x834E;
nmi_poll("b3_L834A");
X = (uint8_t)(X - 1); setZN(X);
cycles += 2;
nmi_pc = 0x834F;
nmi_poll("b3_L834A");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x8350;
nmi_poll("b3_L834A");
{ uint8_t _m = RD((uint16_t)(0x06A7 + X)); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 4 + ((((0x6A7 + X) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x8353;
nmi_poll("b3_L834A");
Y = 0x07; setZN(Y);
cycles += 2;
nmi_pc = 0x8355;
nmi_poll("b3_L834A");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8357;
nmi_poll("b3_L834A");
WR((uint16_t)(0x06B7 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x835A;
nmi_poll("b3_L834A");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x835B;
nmi_poll("b3_L834A");
A = RD(0xF5); setZN(A);
cycles += 3;
nmi_pc = 0x835D;
nmi_poll("b3_L834A");
{ uint8_t _m = 0x00; uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x835F;
nmi_poll("b3_L834A");
{ uint8_t _m = 0x80; A = (uint8_t)(A | _m); setZN(A); }
cycles += 2;
nmi_pc = 0x8361;
nmi_poll("b3_L834A");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8363;
nmi_poll("b3_L834A");
WR((uint16_t)(0x06BF + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8366;
nmi_poll("b3_L834A");
b3_L8366();
return;
}
static void __attribute__((used)) b3_L8366(void) {
nmi_pc = 0x8366;
nmi_poll("b3_L8366");
X = RD(0xF2); setZN(X);
cycles += 3;
nmi_pc = 0x8368;
nmi_poll("b3_L8366");
A = RD((uint16_t)(0x0608 + X)); setZN(A);
cycles += 4 + ((((0x608 + X) & 0xFF00) != 0x600) ? 1 : 0);
nmi_pc = 0x836B;
nmi_poll("b3_L8366");
WR((uint16_t)(0x0607 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x836E;
nmi_poll("b3_L8366");
A = 0x01; setZN(A);
cycles += 2;
nmi_pc = 0x8370;
nmi_poll("b3_L8366");
WR((uint16_t)(0x0609 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8373;
nmi_poll("b3_L8366");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8375;
nmi_poll("b3_L8366");
Y = 0x04; setZN(Y);
cycles += 2;
nmi_pc = 0x8377;
nmi_poll("b3_L8366");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8379;
nmi_poll("b3_L8366");
cycles += 6;
return;
nmi_pc = 0x837A;
nmi_poll("b3_L8366");
}
static void __attribute__((used)) b3_entry_837A(void) {
nmi_pc = 0x837A;
nmi_poll("b3_entry_837A");
{ uint8_t _m = 0x1F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x837C;
nmi_poll("b3_entry_837A");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x837D;
nmi_poll("b3_entry_837A");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x837E;
nmi_poll("b3_entry_837A");
A = RD((uint16_t)(0x838B + X)); setZN(A);
cycles += 4 + ((((0x838B + X) & 0xFF00) != 0x8300) ? 1 : 0);
nmi_pc = 0x8381;
nmi_poll("b3_entry_837A");
WR(0x00F6, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8383;
nmi_poll("b3_entry_837A");
A = RD((uint16_t)(0x838C + X)); setZN(A);
cycles += 4 + ((((0x838C + X) & 0xFF00) != 0x8300) ? 1 : 0);
nmi_pc = 0x8386;
nmi_poll("b3_entry_837A");
WR(0xF7, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8388;
nmi_poll("b3_entry_837A");
nmi_poll("b3_entry_837A");
cycles += 5;
__attribute__((musttail)) return b3_vec_00F6();
nmi_pc = 0x838B;
nmi_poll("b3_entry_837A");
}
static void __attribute__((used)) b3_entry_83CB(void) {
nmi_pc = 0x83CB;
nmi_poll("b3_entry_83CB");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x83CD;
nmi_poll("b3_entry_83CB");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x83CE;
nmi_poll("b3_entry_83CB");
WR(0x00F6, Y);
dmc_span(4);
cycles += 3;
nmi_pc = 0x83D0;
nmi_poll("b3_entry_83CB");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x83D1;
nmi_poll("b3_entry_83CB");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x83D2;
nmi_poll("b3_entry_83CB");
A = RD((uint16_t)(0x85B1 + X)); setZN(A);
cycles += 4 + ((((0x85B1 + X) & 0xFF00) != 0x8500) ? 1 : 0);
nmi_pc = 0x83D5;
nmi_poll("b3_entry_83CB");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x83D6;
nmi_poll("b3_entry_83CB");
A = RD((uint16_t)(0x85B2 + X)); setZN(A);
cycles += 4 + ((((0x85B2 + X) & 0xFF00) != 0x8500) ? 1 : 0);
nmi_pc = 0x83D9;
nmi_poll("b3_entry_83CB");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x83DA;
nmi_poll("b3_entry_83CB");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x83DB;
nmi_poll("b3_entry_83CB");
Y = 0x02; setZN(Y);
cycles += 2;
nmi_pc = 0x83DD;
nmi_poll("b3_entry_83CB");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x83DF;
nmi_poll("b3_entry_83CB");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x83E0;
nmi_poll("b3_entry_83CB");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x83E1;
nmi_poll("b3_entry_83CB");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x83E3;
nmi_poll("b3_entry_83CB");
Y = RD(0x00F6); setZN(Y);
cycles += 3;
nmi_pc = 0x83E5;
nmi_poll("b3_entry_83CB");
cycles += 6;
return;
nmi_pc = 0x83E6;
nmi_poll("b3_entry_83CB");
}
static void __attribute__((used)) b3_entry_83E6(void) {
nmi_pc = 0x83E6;
nmi_poll("b3_entry_83E6");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x83E8;
nmi_poll("b3_entry_83E6");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x83E9;
nmi_poll("b3_entry_83E6");
WR(0x00F6, Y);
dmc_span(4);
cycles += 3;
nmi_pc = 0x83EB;
nmi_poll("b3_entry_83E6");
WR(0xF7, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x83ED;
nmi_poll("b3_entry_83E6");
A = 0xF0; setZN(A);
cycles += 2;
nmi_pc = 0x83EF;
nmi_poll("b3_entry_83E6");
Y = 0x05; setZN(Y);
cycles += 2;
nmi_pc = 0x83F1;
nmi_poll("b3_entry_83E6");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
{ uint8_t _m = RD((uint16_t)(_cycpp + Y)); A = (uint8_t)(A & _m); setZN(A); }
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x83F3;
nmi_poll("b3_entry_83E6");
{ uint8_t _m = RD(0xF7); A = (uint8_t)(A | _m); setZN(A); }
cycles += 3;
nmi_pc = 0x83F5;
nmi_poll("b3_entry_83E6");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x83F7;
nmi_poll("b3_entry_83E6");
Y = RD(0x00F6); setZN(Y);
cycles += 3;
nmi_pc = 0x83F9;
nmi_poll("b3_entry_83E6");
cycles += 6;
return;
nmi_pc = 0x83FA;
nmi_poll("b3_entry_83E6");
}
static void __attribute__((used)) b3_entry_83FA(void) {
nmi_pc = 0x83FA;
nmi_poll("b3_entry_83FA");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x83FC;
nmi_poll("b3_entry_83FA");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x83FD;
nmi_poll("b3_entry_83FA");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x83FE;
nmi_poll("b3_entry_83FA");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8400;
nmi_poll("b3_entry_83FA");
WR(0xF4, X);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8402;
nmi_poll("b3_entry_83FA");
WR(0xF5, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8404;
nmi_poll("b3_entry_83FA");
Y = 0x00; setZN(Y);
cycles += 2;
nmi_pc = 0x8406;
nmi_poll("b3_entry_83FA");
cycles += 6;
return;
nmi_pc = 0x8407;
nmi_poll("b3_entry_83FA");
}
static void __attribute__((used)) b3_entry_8407(void) {
nmi_pc = 0x8407;
nmi_poll("b3_entry_8407");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8409;
nmi_poll("b3_entry_8407");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x840A;
nmi_poll("b3_entry_8407");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x840B;
nmi_poll("b3_entry_8407");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x840D;
nmi_poll("b3_entry_8407");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x840E;
nmi_poll("b3_entry_8407");
stk[S] = A; S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x840F;
nmi_poll("b3_entry_8407");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x8410;
nmi_poll("b3_entry_8407");
stk[S] = A; S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8411;
nmi_poll("b3_entry_8407");
Y = 0x09; setZN(Y);
cycles += 2;
nmi_pc = 0x8413;
nmi_poll("b3_entry_8407");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8415;
nmi_poll("b3_entry_8407");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x8416;
nmi_poll("b3_entry_8407");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x8417;
nmi_poll("b3_entry_8407");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x8418;
nmi_poll("b3_entry_8407");
{ uint8_t _m = RD(0xF4); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x841A;
nmi_poll("b3_entry_8407");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x841C;
nmi_poll("b3_entry_8407");
Y = (uint8_t)(Y - 1); setZN(Y);
cycles += 2;
nmi_pc = 0x841D;
nmi_poll("b3_entry_8407");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x841F;
nmi_poll("b3_entry_8407");
{ uint8_t _m = RD(0xF5); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x8421;
nmi_poll("b3_entry_8407");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8423;
nmi_poll("b3_entry_8407");
Y = (uint8_t)(Y - 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8424;
nmi_poll("b3_entry_8407");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x8425;
nmi_poll("b3_entry_8407");
Y = 0x09; setZN(Y);
cycles += 2;
nmi_pc = 0x8427;
nmi_poll("b3_entry_8407");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8429;
nmi_poll("b3_entry_8407");
WR(0xF4, X);
dmc_span(4);
cycles += 3;
nmi_pc = 0x842B;
nmi_poll("b3_entry_8407");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x842C;
nmi_poll("b3_entry_8407");
WR(0xF5, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x842E;
nmi_poll("b3_entry_8407");
Y = 0x00; setZN(Y);
cycles += 2;
nmi_pc = 0x8430;
nmi_poll("b3_entry_8407");
cycles += 6;
return;
nmi_pc = 0x8431;
nmi_poll("b3_entry_8407");
}
static void __attribute__((used)) b3_entry_8431(void) {
nmi_pc = 0x8431;
nmi_poll("b3_entry_8431");
Y = 0x09; setZN(Y);
cycles += 2;
nmi_pc = 0x8433;
nmi_poll("b3_entry_8431");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8435;
nmi_poll("b3_entry_8431");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x8436;
nmi_poll("b3_entry_8431");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8437;
nmi_poll("b3_entry_8431");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8439;
nmi_poll("b3_entry_8431");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x843A;
nmi_poll("b3_entry_8431");
WR(0xF5, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x843C;
nmi_poll("b3_entry_8431");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x843E;
nmi_poll("b3_entry_8431");
WR(0xF4, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8440;
nmi_poll("b3_entry_8431");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x8441;
nmi_poll("b3_entry_8431");
Y = 0x09; setZN(Y);
cycles += 2;
nmi_pc = 0x8443;
nmi_poll("b3_entry_8431");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8445;
nmi_poll("b3_entry_8431");
Y = 0x00; setZN(Y);
cycles += 2;
nmi_pc = 0x8447;
nmi_poll("b3_entry_8431");
cycles += 6;
return;
nmi_pc = 0x8448;
nmi_poll("b3_entry_8431");
}
static void __attribute__((used)) b3_entry_8448(void) {
nmi_pc = 0x8448;
nmi_poll("b3_entry_8448");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x844A;
nmi_poll("b3_entry_8448");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x844B;
nmi_poll("b3_entry_8448");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x844C;
nmi_poll("b3_entry_8448");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x844D;
nmi_poll("b3_entry_8448");
stk[S] = A; S = (uint8_t)(S - 1);
dmc_span(4);
cycles += 3;
nmi_pc = 0x844E;
nmi_poll("b3_entry_8448");
Y = 0x09; setZN(Y);
cycles += 2;
nmi_pc = 0x8450;
nmi_poll("b3_entry_8448");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8452;
nmi_poll("b3_entry_8448");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x8453;
nmi_poll("b3_entry_8448");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x8454;
nmi_poll("b3_entry_8448");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x8455;
nmi_poll("b3_entry_8448");
{ uint8_t _m = RD(0xF4); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x8457;
nmi_poll("b3_entry_8448");
WR(0xF4, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8459;
nmi_poll("b3_entry_8448");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x845B;
nmi_poll("b3_entry_8448");
Y = (uint8_t)(Y - 1); setZN(Y);
cycles += 2;
nmi_pc = 0x845C;
nmi_poll("b3_entry_8448");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x845E;
nmi_poll("b3_entry_8448");
{ uint8_t _m = RD(0xF5); uint16_t _r = (uint16_t)A + _m + (P & 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0x01 : 0) | ((((A ^ _R) & (_m ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 3;
nmi_pc = 0x8460;
nmi_poll("b3_entry_8448");
WR(0xF5, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8462;
nmi_poll("b3_entry_8448");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8464;
nmi_poll("b3_entry_8448");
Y = (uint8_t)(Y - 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8465;
nmi_poll("b3_entry_8448");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x8466;
nmi_poll("b3_entry_8448");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8468;
nmi_poll("b3_entry_8448");
Y = (uint8_t)(Y - 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8469;
nmi_poll("b3_entry_8448");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x846A;
nmi_poll("b3_entry_8448");
Y = 0x09; setZN(Y);
cycles += 2;
nmi_pc = 0x846C;
nmi_poll("b3_entry_8448");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x846E;
nmi_poll("b3_entry_8448");
Y = 0x00; setZN(Y);
cycles += 2;
nmi_pc = 0x8470;
nmi_poll("b3_entry_8448");
cycles += 6;
return;
nmi_pc = 0x8471;
nmi_poll("b3_entry_8448");
}
static void __attribute__((used)) b3_entry_8471(void) {
nmi_pc = 0x8471;
nmi_poll("b3_entry_8471");
WR(0x00F6, Y);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8473;
nmi_poll("b3_entry_8471");
Y = 0x09; setZN(Y);
cycles += 2;
nmi_pc = 0x8475;
nmi_poll("b3_entry_8471");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8477;
nmi_poll("b3_entry_8471");
Y = A; setZN(Y);
cycles += 2;
nmi_pc = 0x8478;
nmi_poll("b3_entry_8471");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8479;
nmi_poll("b3_entry_8471");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x847B;
nmi_poll("b3_entry_8471");
P = (uint8_t)(P & 0xFE);
cycles += 2;
nmi_pc = 0x847C;
nmi_poll("b3_entry_8471");
{ uint8_t _m = 0x00; uint16_t _r = (uint16_t)A - _m - ((P & 1) ? 0 : 1); uint8_t _R = (uint8_t)_r; P = (uint8_t)((P & 0x3C) | (_R == 0 ? 0x02 : 0) | (_R & 0x80) | ((_r & 0x100) ? 0 : 0x01) | ((((A ^ _m) & (A ^ _R)) & 0x80) ? 0x40 : 0)); A = _R; }
cycles += 2;
nmi_pc = 0x847E;
nmi_poll("b3_entry_8471");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8480;
nmi_poll("b3_entry_8471");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L848F(); }
nmi_pc = 0x8482;
nmi_poll("b3_entry_8471");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8483;
nmi_poll("b3_entry_8471");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8485;
nmi_poll("b3_entry_8471");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8486;
nmi_poll("b3_entry_8471");
WR(0xF5, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x8488;
nmi_poll("b3_entry_8471");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x848A;
nmi_poll("b3_entry_8471");
WR(0xF4, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x848C;
nmi_poll("b3_entry_8471");
Y = 0x00; setZN(Y);
cycles += 2;
nmi_pc = 0x848E;
nmi_poll("b3_entry_8471");
cycles += 6;
return;
nmi_pc = 0x848F;
nmi_poll("b3_entry_8471");
}
static void __attribute__((used)) b3_L848F(void) {
nmi_pc = 0x848F;
nmi_poll("b3_L848F");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8490;
nmi_poll("b3_L848F");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8491;
nmi_poll("b3_L848F");
A = Y; setZN(A);
cycles += 2;
nmi_pc = 0x8492;
nmi_poll("b3_L848F");
Y = 0x09; setZN(Y);
cycles += 2;
nmi_pc = 0x8494;
nmi_poll("b3_L848F");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x8496;
nmi_poll("b3_L848F");
Y = RD(0x00F6); setZN(Y);
cycles += 3;
nmi_pc = 0x8498;
nmi_poll("b3_L848F");
cycles += 6;
return;
nmi_pc = 0x8499;
nmi_poll("b3_L848F");
}
static void __attribute__((used)) b3_entry_8499(void) {
nmi_pc = 0x8499;
nmi_poll("b3_entry_8499");
WR(0x00F6, Y);
dmc_span(4);
cycles += 3;
nmi_pc = 0x849B;
nmi_poll("b3_entry_8499");
Y = 0x05; setZN(Y);
cycles += 2;
nmi_pc = 0x849D;
nmi_poll("b3_entry_8499");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x849F;
nmi_poll("b3_entry_8499");
{ uint8_t _m = 0x10; A = (uint8_t)(A | _m); setZN(A); }
cycles += 2;
nmi_pc = 0x84A1;
nmi_poll("b3_entry_8499");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x84A3;
nmi_poll("b3_entry_8499");
X = RD(0xF3); setZN(X);
cycles += 3;
nmi_pc = 0x84A5;
nmi_poll("b3_entry_8499");
X = (uint8_t)(X - 1); setZN(X);
cycles += 2;
nmi_pc = 0x84A6;
nmi_poll("b3_entry_8499");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x84A7;
nmi_poll("b3_entry_8499");
{ uint8_t _m = 0x07; A = (uint8_t)(A ^ _m); setZN(A); }
cycles += 2;
nmi_pc = 0x84A9;
nmi_poll("b3_entry_8499");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x84AA;
nmi_poll("b3_entry_8499");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x84AB;
nmi_poll("b3_entry_8499");
{ uint8_t _m = 0x0F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x84AD;
nmi_poll("b3_entry_8499");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x84AE;
nmi_poll("b3_entry_8499");
Y = RD(0x00F6); setZN(Y);
cycles += 3;
nmi_pc = 0x84B0;
nmi_poll("b3_entry_8499");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x84B2;
nmi_poll("b3_entry_8499");
WR((uint16_t)(0x4001 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x84B5;
nmi_poll("b3_entry_8499");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x84B6;
nmi_poll("b3_entry_8499");
X = RD(0xF3); setZN(X);
cycles += 3;
nmi_pc = 0x84B8;
nmi_poll("b3_entry_8499");
X = (uint8_t)(X - 1); setZN(X);
cycles += 2;
nmi_pc = 0x84B9;
nmi_poll("b3_entry_8499");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x84BA;
nmi_poll("b3_entry_8499");
{ uint8_t _m = 0x03; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x84BC;
nmi_poll("b3_entry_8499");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x84BD;
nmi_poll("b3_entry_8499");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x84BF;
nmi_poll("b3_entry_8499");
WR((uint16_t)(0x06DB + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x84C2;
nmi_poll("b3_entry_8499");
cycles += 6;
return;
nmi_pc = 0x84C3;
nmi_poll("b3_entry_8499");
}
static void __attribute__((used)) b3_entry_84C3(void) {
nmi_pc = 0x84C3;
nmi_poll("b3_entry_84C3");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x84C5;
nmi_poll("b3_entry_84C3");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x84C6;
nmi_poll("b3_entry_84C3");
WR(0x00F6, Y);
dmc_span(4);
cycles += 3;
nmi_pc = 0x84C8;
nmi_poll("b3_entry_84C3");
WR(0xF7, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x84CA;
nmi_poll("b3_entry_84C3");
Y = 0x05; setZN(Y);
cycles += 2;
nmi_pc = 0x84CC;
nmi_poll("b3_entry_84C3");
A = 0x3F; setZN(A);
cycles += 2;
nmi_pc = 0x84CE;
nmi_poll("b3_entry_84C3");
{ _cycpp = (uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)(((0xF0) + 1) & 0xFF)) << 8)); }
{ uint8_t _m = RD((uint16_t)(_cycpp + Y)); A = (uint8_t)(A & _m); setZN(A); }
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x84D0;
nmi_poll("b3_entry_84C3");
{ uint8_t _m = RD(0xF7); A = (uint8_t)(A | _m); setZN(A); }
cycles += 3;
nmi_pc = 0x84D2;
nmi_poll("b3_entry_84C3");
WR((uint16_t)(RD(0xF0) | ((uint16_t)RD((uint16_t)((0xF0 + 1) & 0xFF)) << 8)) + Y, A);
dmc_span(32);
cycles += 6;
nmi_pc = 0x84D4;
nmi_poll("b3_entry_84C3");
Y = RD(0x00F6); setZN(Y);
cycles += 3;
nmi_pc = 0x84D6;
nmi_poll("b3_entry_84C3");
cycles += 6;
return;
nmi_pc = 0x84D7;
nmi_poll("b3_entry_84C3");
}
static void __attribute__((used)) b3_entry_84D7(void) {
nmi_pc = 0x84D7;
nmi_poll("b3_entry_84D7");
A = 0x7F; setZN(A);
cycles += 2;
nmi_pc = 0x84D9;
nmi_poll("b3_entry_84D7");
{ uint8_t _m = RD(0x0606); A = (uint8_t)(A & _m); setZN(A); }
cycles += 4;
nmi_pc = 0x84DC;
nmi_poll("b3_entry_84D7");
WR(0x0606, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x84DF;
nmi_poll("b3_entry_84D7");
X = RD(0xF3); setZN(X);
cycles += 3;
nmi_pc = 0x84E1;
nmi_poll("b3_entry_84D7");
X = (uint8_t)(X - 1); setZN(X);
cycles += 2;
nmi_pc = 0x84E2;
nmi_poll("b3_entry_84D7");
A = X; setZN(A);
cycles += 2;
nmi_pc = 0x84E3;
nmi_poll("b3_entry_84D7");
{ uint8_t _m = 0x07; A = (uint8_t)(A ^ _m); setZN(A); }
cycles += 2;
nmi_pc = 0x84E5;
nmi_poll("b3_entry_84D7");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x84E6;
nmi_poll("b3_entry_84D7");
P = (uint8_t)((P & 0x7C) | ((A & 0x80) ? 1 : 0)); A = (uint8_t)(A << 1); setZN(A);
cycles += 2;
nmi_pc = 0x84E7;
nmi_poll("b3_entry_84D7");
{ uint8_t _m = 0x0F; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x84E9;
nmi_poll("b3_entry_84D7");
X = A; setZN(X);
cycles += 2;
nmi_pc = 0x84EA;
nmi_poll("b3_entry_84D7");
A = 0x30; setZN(A);
cycles += 2;
nmi_pc = 0x84EC;
nmi_poll("b3_entry_84D7");
WR((uint16_t)(0x4000 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x84EF;
nmi_poll("b3_entry_84D7");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x84F0;
nmi_poll("b3_entry_84D7");
S = (uint8_t)(S + 1); A = stk[S]; setZN(A);
cycles += 4;
nmi_pc = 0x84F1;
nmi_poll("b3_entry_84D7");
cycles += 6;
return;
nmi_pc = 0x84F2;
nmi_poll("b3_entry_84D7");
}
static void __attribute__((used)) b3_entry_84F2(void) {
nmi_pc = 0x84F2;
nmi_poll("b3_entry_84F2");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x84F4;
nmi_poll("b3_entry_84F2");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x84F5;
nmi_poll("b3_entry_84F2");
WR(0x00F6, Y);
dmc_span(4);
cycles += 3;
nmi_pc = 0x84F7;
nmi_poll("b3_entry_84F2");
X = RD(0xF3); setZN(X);
cycles += 3;
nmi_pc = 0x84F9;
nmi_poll("b3_entry_84F2");
X = (uint8_t)(X - 1); setZN(X);
cycles += 2;
nmi_pc = 0x84FA;
nmi_poll("b3_entry_84F2");
WR((uint16_t)(0x06A7 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x84FD;
nmi_poll("b3_entry_84F2");
Y = RD(0x00F6); setZN(Y);
cycles += 3;
nmi_pc = 0x84FF;
nmi_poll("b3_entry_84F2");
cycles += 6;
return;
nmi_pc = 0x8500;
nmi_poll("b3_entry_84F2");
}
static void __attribute__((used)) b3_entry_8500(void) {
nmi_pc = 0x8500;
nmi_poll("b3_entry_8500");
X = RD(0xF3); setZN(X);
cycles += 3;
nmi_pc = 0x8502;
nmi_poll("b3_entry_8500");
X = (uint8_t)(X - 1); setZN(X);
cycles += 2;
nmi_pc = 0x8503;
nmi_poll("b3_entry_8500");
A = 0x01; setZN(A);
cycles += 2;
nmi_pc = 0x8505;
nmi_poll("b3_entry_8500");
WR((uint16_t)(0x06AF + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8508;
nmi_poll("b3_entry_8500");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x850A;
nmi_poll("b3_entry_8500");
WR(0xF8, A);
dmc_span(4);
cycles += 3;
nmi_pc = 0x850C;
nmi_poll("b3_entry_8500");
cycles += 6;
return;
nmi_pc = 0x850D;
nmi_poll("b3_entry_8500");
}
static void __attribute__((used)) b3_entry_850D(void) {
nmi_pc = 0x850D;
nmi_poll("b3_entry_850D");
X = RD(0xF3); setZN(X);
cycles += 3;
nmi_pc = 0x850F;
nmi_poll("b3_entry_850D");
X = (uint8_t)(X - 1); setZN(X);
cycles += 2;
nmi_pc = 0x8510;
nmi_poll("b3_entry_850D");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8512;
nmi_poll("b3_entry_850D");
WR((uint16_t)(0x06AF + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8515;
nmi_poll("b3_entry_850D");
cycles += 6;
return;
nmi_pc = 0x8516;
nmi_poll("b3_entry_850D");
}
static void __attribute__((used)) b3_entry_8516(void) {
nmi_pc = 0x8516;
nmi_poll("b3_entry_8516");
A = 0x00; setZN(A);
cycles += 2;
nmi_pc = 0x8518;
nmi_poll("b3_entry_8516");
WR(0x06DF, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x851B;
nmi_poll("b3_entry_8516");
cycles += 6;
return;
nmi_pc = 0x851C;
nmi_poll("b3_entry_8516");
}
static void __attribute__((used)) b3_entry_851C(void) {
nmi_pc = 0x851C;
nmi_poll("b3_entry_851C");
A = 0x0F; setZN(A);
cycles += 2;
nmi_pc = 0x851E;
nmi_poll("b3_entry_851C");
sync_dots(); dmc_poll();
cycles += 3; sync_dots();
dmc_apply_4015(A);
dmc_span(1); cycles += 1; sync_dots();
nmi_pc = 0x8521;
nmi_poll("b3_entry_851C");
WR(0x06DF, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8524;
nmi_poll("b3_entry_851C");
cycles += 6;
return;
nmi_pc = 0x8525;
nmi_poll("b3_entry_851C");
}
static void __attribute__((used)) b3_entry_8525(void) {
nmi_pc = 0x8525;
nmi_poll("b3_entry_8525");
A = RD(0x06DF); setZN(A);
cycles += 4;
nmi_pc = 0x8528;
nmi_poll("b3_entry_8525");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8531(); }
nmi_pc = 0x852A;
nmi_poll("b3_entry_8525");
A = RD(0x4015); setZN(A);
cycles += 4;
nmi_pc = 0x852D;
nmi_poll("b3_entry_8525");
{ uint8_t _m = 0x10; A = (uint8_t)(A & _m); setZN(A); }
cycles += 2;
nmi_pc = 0x852F;
nmi_poll("b3_entry_8525");
cycles += 2;
if (((P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L853A(); }
nmi_pc = 0x8531;
nmi_poll("b3_entry_8525");
b3_L8531();
return;
}
static void __attribute__((used)) b3_L8531(void) {
nmi_pc = 0x8531;
nmi_poll("b3_L8531");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8532;
nmi_poll("b3_L8531");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8533;
nmi_poll("b3_L8531");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8534;
nmi_poll("b3_L8531");
cycles += 6;
return;
nmi_pc = 0x8535;
nmi_poll("b3_L8531");
}
static void __attribute__((used)) b3_entry_8535(void) {
nmi_pc = 0x8535;
nmi_poll("b3_entry_8535");
A = RD(0x06DF); setZN(A);
cycles += 4;
nmi_pc = 0x8538;
nmi_poll("b3_entry_8535");
cycles += 2;
if ((!(P & 0x02))) { cycles += 1; __attribute__((musttail)) return b3_L8531(); }
nmi_pc = 0x853A;
nmi_poll("b3_entry_8535");
b3_L853A();
return;
}
static void __attribute__((used)) b3_L853A(void) {
nmi_pc = 0x853A;
nmi_poll("b3_L853A");
A = 0x0F; setZN(A);
cycles += 2;
nmi_pc = 0x853C;
nmi_poll("b3_L853A");
sync_dots(); dmc_poll();
cycles += 3; sync_dots();
dmc_apply_4015(A);
dmc_span(1); cycles += 1; sync_dots();
nmi_pc = 0x853F;
nmi_poll("b3_L853A");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8541;
nmi_poll("b3_L853A");
WR(0x4010, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8544;
nmi_poll("b3_L853A");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8545;
nmi_poll("b3_L853A");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8547;
nmi_poll("b3_L853A");
WR(0x4012, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x854A;
nmi_poll("b3_L853A");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x854B;
nmi_poll("b3_L853A");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x854D;
nmi_poll("b3_L853A");
WR(0x4013, A);
dmc_span(8);
cycles += 4;
nmi_pc = 0x8550;
nmi_poll("b3_L853A");
A = 0x1F; setZN(A);
cycles += 2;
nmi_pc = 0x8552;
nmi_poll("b3_L853A");
sync_dots(); dmc_poll();
cycles += 3; sync_dots();
dmc_apply_4015(A);
dmc_span(1); cycles += 1; sync_dots();
nmi_pc = 0x8555;
nmi_poll("b3_L853A");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8556;
nmi_poll("b3_L853A");
cycles += 6;
return;
nmi_pc = 0x8557;
nmi_poll("b3_L853A");
}
static void __attribute__((used)) b3_entry_8557(void) {
nmi_pc = 0x8557;
nmi_poll("b3_entry_8557");
{ _cycpp = (uint16_t)(RD(0xF4) | ((uint16_t)RD((uint16_t)(((0xF4) + 1) & 0xFF)) << 8)); }
A = RD((uint16_t)(_cycpp + Y)); setZN(A);
cycles += 5 + ((((_cycpp + Y) & 0xFF00) != (_cycpp & 0xFF00)) ? 1 : 0);
nmi_pc = 0x8559;
nmi_poll("b3_entry_8557");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x855A;
nmi_poll("b3_entry_8557");
WR(0x00F6, Y);
dmc_span(4);
cycles += 3;
nmi_pc = 0x855C;
nmi_poll("b3_entry_8557");
X = RD(0xF3); setZN(X);
cycles += 3;
nmi_pc = 0x855E;
nmi_poll("b3_entry_8557");
X = (uint8_t)(X - 1); setZN(X);
cycles += 2;
nmi_pc = 0x855F;
nmi_poll("b3_entry_8557");
WR((uint16_t)(0x06C7 + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8562;
nmi_poll("b3_entry_8557");
WR((uint16_t)(0x06CF + X), A);
dmc_span(16);
cycles += 5;
nmi_pc = 0x8565;
nmi_poll("b3_entry_8557");
Y = RD(0x00F6); setZN(Y);
cycles += 3;
nmi_pc = 0x8567;
nmi_poll("b3_entry_8557");
cycles += 6;
return;
nmi_pc = 0x8568;
nmi_poll("b3_entry_8557");
}
static void __attribute__((used)) b3_entry_8568(void) {
nmi_pc = 0x8568;
nmi_poll("b3_entry_8568");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x8569;
nmi_poll("b3_entry_8568");
cycles += 6;
return;
nmi_pc = 0x856A;
nmi_poll("b3_entry_8568");
}
static void __attribute__((used)) b3_entry_856A(void) {
nmi_pc = 0x856A;
nmi_poll("b3_entry_856A");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x856B;
nmi_poll("b3_entry_856A");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x856C;
nmi_poll("b3_entry_856A");
Y = (uint8_t)(Y + 1); setZN(Y);
cycles += 2;
nmi_pc = 0x856D;
nmi_poll("b3_entry_856A");
cycles += 6;
return;
nmi_pc = 0x856E;
nmi_poll("b3_entry_856A");
}
#ifndef WIN_L80F4_DEF
#define WIN_L80F4_DEF 1
static void win_L80F4(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x3: __attribute__((musttail)) return b3_entry_80F4();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8137_DEF
#define WIN_L8137_DEF 1
static void win_L8137(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x3: __attribute__((musttail)) return b3_entry_8137();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8161_DEF
#define WIN_L8161_DEF 1
static void win_L8161(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x3: __attribute__((musttail)) return b3_entry_8161();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L81F2_DEF
#define WIN_L81F2_DEF 1
static void win_L81F2(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x3: __attribute__((musttail)) return b3_L81F2();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8217_DEF
#define WIN_L8217_DEF 1
static void win_L8217(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x3: __attribute__((musttail)) return b3_entry_8217();
case 0x4: __attribute__((musttail)) return b4_L8217();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L822B_DEF
#define WIN_L822B_DEF 1
static void win_L822B(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x3: __attribute__((musttail)) return b3_entry_822B();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L8243_DEF
#define WIN_L8243_DEF 1
static void win_L8243(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x3: __attribute__((musttail)) return b3_L8243();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L82B9_DEF
#define WIN_L82B9_DEF 1
static void win_L82B9(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x3: __attribute__((musttail)) return b3_entry_82B9();
default: __builtin_trap();
}
}
#endif
#ifndef WIN_L837A_DEF
#define WIN_L837A_DEF 1
static void win_L837A(void) {
uint8_t _wb = (uint8_t)((swbank - prg[0]) >> 14);
switch (_wb) {
case 0x3: __attribute__((musttail)) return b3_entry_837A();
default: __builtin_trap();
}
}
#endif
static void b3_vec_00F6(void) {
uint16_t _v = (uint16_t)(RD(0x00F6) | ((uint16_t)RD(0x00F7) << 8));
switch (_v) {
case 0x83CB: b3_entry_83CB(); break;
case 0x83E6: b3_entry_83E6(); break;
case 0x83FA: b3_entry_83FA(); break;
case 0x8407: b3_entry_8407(); break;
case 0x8431: b3_entry_8431(); break;
case 0x8448: b3_entry_8448(); break;
case 0x8471: b3_entry_8471(); break;
case 0x8499: b3_entry_8499(); break;
case 0x84C3: b3_entry_84C3(); break;
case 0x84D7: b3_entry_84D7(); break;
case 0x84F2: b3_entry_84F2(); break;
case 0x8500: b3_entry_8500(); break;
case 0x850D: b3_entry_850D(); break;
case 0x8516: b3_entry_8516(); break;
case 0x851C: b3_entry_851C(); break;
case 0x8525: b3_entry_8525(); break;
case 0x8535: b3_entry_8535(); break;
case 0x8557: b3_entry_8557(); break;
case 0x8568: b3_entry_8568(); break;
case 0x856A: b3_entry_856A(); break;
case 0xD784: b7_entry_D784(); break;
default: { printf("VECUNK %s _v=%04X wall=%llu\n", __func__, (unsigned)_v, (unsigned long long)wall_no); __builtin_trap(); }
}
}
static void b3_vec_00F9(void) {
uint16_t _v = (uint16_t)(RD(0x00F9) | ((uint16_t)RD(0x00FA) << 8));
switch (_v) {
case 0x8000: b3_entry_8000(); break;
case 0x81F0: b3_entry_81F0(); break;
case 0x8205: b3_entry_8205(); break;
case 0x820A: b3_entry_820A(); break;
case 0x8225: b3_entry_8225(); break;
case 0x823A: b3_entry_823A(); break;
default: { printf("VECUNK %s _v=%04X wall=%llu\n", __func__, (unsigned)_v, (unsigned long long)wall_no); __builtin_trap(); }
}
}

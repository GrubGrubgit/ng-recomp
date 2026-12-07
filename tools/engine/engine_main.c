#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <setjmp.h>
#include <signal.h>
#include <unistd.h>
#include <pthread.h>
/* engine_main.c -- NG pilot engine driver (banks 3+4+5+6+7, base variant;
   Redux (4-byte tune) runs on the same lift; tweak flags: --redux/--base/--bird=N/--knock=N/--drift=N/--wrap=N).
   Appended INSIDE the combined TU (sees runtime.h globals). */
static void b7_entry_FFDA(void);
static void b7_entry_F91A(void);
static void sigdie(int s) {
    char b[128]; int n = 0;
    const char *m = "DIED sig=";
    while (*m) b[n++] = *m++;
    b[n++] = '0' + (s/10)%10; b[n++] = '0' + s%10; b[n++] = '\n';
    (void)write(2, b, (unsigned)n);
    _exit(42);
}
extern uint64_t cycles; extern uint16_t nmi_pc;
extern uint64_t wall_no;
static void sigalrm(int s) {
    (void)s;
    char b[160]; int n = 0, i;
    unsigned long long v[3];
    v[0]=nmi_pc; v[1]=wall_no; v[2]=cycles;
    const char *m = "WATCH pc=";
    while (*m) b[n++] = *m++;
    for (i = 0; i < 3; i++) {
        int d = 0; unsigned long long t = v[i]; char tmp[24]; int k = 0;
        if (t == 0) tmp[k++] = '0';
        while (t > 0) { tmp[k++] = '0' + (t % 10); t /= 10; }
        while (k > 0) b[n++] = tmp[--k];
        b[n++] = i < 2 ? ' ' : 10; /* newline */
    }
    (void)write(2, b, (unsigned)n);
    alarm(10);
}
static void sigsetup(void) {
    signal(11, sigdie); signal(4, sigdie); signal(7, sigdie); signal(6, sigdie);
    signal(14, sigalrm); alarm(10);
}
static jmp_buf eng_jb;
static const char *trap_site;
static int trap_count;
static int target_frames;
static FILE *snapf;
static void engine_trap(const char *site) {
    if (++trap_count > 12) { printf("TRAP-STORM stop at %s\n", site); exit(3); }
    printf("TRAP %s (nmi_pc=%04X wall=%llu)\n", site, (unsigned)nmi_pc, (unsigned long long)wall_no);
    longjmp(eng_jb, 1);
}
/* Tape as (wall,mask) run list (tracer-style): no wall cap. The old
   wall-indexed tape_pad[65536] silently returned 0 past wall 8191, which ate
   all inputs on long runs (e.g. the 34200 Start). */
static int tape_n;
static int tape_fr[65536];
static uint8_t tape_mk[65536];
static void load_tape(const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) { printf("no tape %s\n", path); exit(2); }
    int fr; unsigned mk;
    tape_n = 0;
    while (tape_n < 65536 && fscanf(f, "%d %x", &fr, &mk) == 2) {
        tape_fr[tape_n] = fr; tape_mk[tape_n] = (uint8_t)mk; tape_n++;
    }
    fclose(f);
}
static uint8_t pad_sample(uint64_t wall) {
    uint8_t m = 0;
    int i;
    for (i = 0; i < tape_n && (uint64_t)tape_fr[i] <= wall; i++) m = tape_mk[i];
    return m;
}
static int dump_every = 30;
static int dump_nmi = 0;
static void load_pads_bin(const char *path) {
    FILE *f = fopen(path, "rb");
    static uint8_t buf[131072];
    size_t n;
    if (!f) { printf("no pads %s\n", path); exit(2); }
    n = fread(buf, 1, sizeof(buf), f);
    fclose(f);
    tas_pads = buf; tas_n = (uint64_t)n;
    printf("pads %s n=%llu\n", path, (unsigned long long)n);
}
static void dump_snap(int fr) {
    fwrite(presnap2_ram, 1, 0x800, snapf); fwrite(vram, 1, 0x800, snapf);
    uint8_t ftr[64]; int i;
    for (i = 0; i < 32; i++) ftr[i] = pal[i];
    ftr[32]=scx; ftr[33]=scy; ftr[34]=reg2000; ftr[35]=chr0; ftr[36]=chr1; ftr[37]=mmc_ctrl;
    for (i = 38; i < 64; i++) ftr[i] = 0;
    ftr[38]=(uint8_t)(nmi_pc&0xFF); ftr[39]=(uint8_t)(nmi_pc>>8);
    ftr[40]=A; ftr[41]=X; ftr[42]=Y; ftr[43]=S; ftr[44]=P;
    ftr[45]=(uint8_t)((swbank-prg[0])>>14); ftr[46]=(uint8_t)(fr&0xFF); ftr[47]=(uint8_t)((fr>>8)&0xFF);
    ftr[48]=(uint8_t)(dump_nmi&0xFF); ftr[49]=(uint8_t)((dump_nmi>>8)&0xFF);
    ftr[50]=(uint8_t)((dump_nmi>>16)&0xFF); ftr[51]=(uint8_t)((dump_nmi>>24)&0xFF);
    fwrite(ftr, 1, 64, snapf);
}
/* TAS pre-NMI snapshot (phase-aligned vs Mesen frame-end dumps). */
static uint8_t tas_ram[2048];
static uint8_t tas_vram[2048];
static uint8_t tas_A, tas_X, tas_Y, tas_S, tas_P;
static uint16_t tas_pc;
static uint64_t tas_wall;
static int tas_dumps;
static uint8_t *mes_bf; static uint64_t mes_bf_n;
static uint8_t *mes_2c; static uint64_t mes_2c_n;
static uint8_t mes_poll_buf1[131072]; static uint8_t mes_poll_buf2[131072];
static void load_mesbf(const char *path) {
    FILE *f = fopen(path, "rb");
    static uint8_t buf[131072];
    size_t n;
    if (!f) { puts("no mesbf"); return; }
    n = fread(buf, 1, sizeof(buf), f);
    fclose(f);
    mes_bf = buf; mes_bf_n = (uint64_t)n;
    puts("mesbf loaded");
}
static void load_mes2c(const char *path) {
    FILE *f = fopen(path, "rb");
    static uint8_t buf2[131072];
    size_t n;
    if (!f) { puts("no mes2c"); return; }
    n = fread(buf2, 1, sizeof(buf2), f);
    fclose(f);
    mes_2c = buf2; mes_2c_n = (uint64_t)n;
    puts("mes2c loaded");
}
static void load_mespoll(const char *path) {
    FILE *f = fopen(path, "rb");
    static uint8_t raw[262144]; size_t n; uint64_t i;
    if (!f) { puts("no mespoll"); return; }
    n = fread(raw, 1, sizeof(raw), f); fclose(f);
    for (i = 0; i < n/2 && i < 131072; i++) { mes_poll_buf1[i] = raw[2*i]; mes_poll_buf2[i] = raw[2*i+1]; }
    mes_poll1 = mes_poll_buf1; mes_poll2 = mes_poll_buf2; mes_poll_n = n/2;
    puts("mespoll loaded");
}
static void dump_snap_tas(void) {
    fwrite(tas_ram, 1, 0x800, snapf); fwrite(tas_vram, 1, 0x800, snapf);
    uint8_t ftr[64]; int i;
    for (i = 0; i < 32; i++) ftr[i] = pal[i];
    ftr[32]=scx; ftr[33]=scy; ftr[34]=reg2000; ftr[35]=chr0; ftr[36]=chr1; ftr[37]=mmc_ctrl;
    for (i = 38; i < 64; i++) ftr[i] = 0;
    ftr[38]=(uint8_t)(tas_pc&0xFF); ftr[39]=(uint8_t)(tas_pc>>8);
    ftr[40]=tas_A; ftr[41]=tas_X; ftr[42]=tas_Y; ftr[43]=tas_S; ftr[44]=tas_P;
    ftr[45]=(uint8_t)((swbank-prg[0])>>14); ftr[46]=(uint8_t)(tas_wall&0xFF); ftr[47]=(uint8_t)((tas_wall>>8)&0xFF);
    ftr[48]=(uint8_t)((tas_dumps+1)&0xFF); ftr[49]=(uint8_t)(((tas_dumps+1)>>8)&0xFF);
    ftr[50]=(uint8_t)(((tas_dumps+1)>>16)&0xFF); ftr[51]=(uint8_t)(((tas_dumps+1)>>24)&0xFF);
    fwrite(ftr, 1, 64, snapf);
}
static void tas_entry_hook(void) {
    int i;
    if (!tas_pads) return;
    if (tas_dumps < 60) { fprintf(stderr, "GAP wall=%llu gap=%llu site=%s cyc=%llu", (unsigned long long)wall_no, (unsigned long long)max_poll_gap, max_gap_site, (unsigned long long)max_gap_cyc); fputc(10, stderr); } max_poll_gap = 0;
    for (i = 0; i < 2048; i++) tas_ram[i] = ram[i];
    for (i = 0; i < 2048; i++) tas_vram[i] = vram[i];
    tas_A=A; tas_X=X; tas_Y=Y; tas_S=S; tas_P=P; tas_pc=nmi_pc; tas_wall=wall_no;
    if (mes_bf && tas_dumps < (int)mes_bf_n) ram[0xBF] = mes_bf[tas_dumps];
    if (mes_bf && tas_dumps < (int)mes_bf_n) tas_ram[0xBF] = mes_bf[tas_dumps];
    if (mes_2c && tas_dumps >= 1 && (tas_dumps-1) < (int)mes_2c_n) ram[0x2C] = mes_2c[tas_dumps-1];
    if (mes_2c && tas_dumps >= 1 && (tas_dumps-1) < (int)mes_2c_n) tas_ram[0x2C] = mes_2c[tas_dumps-1];
    if ((tas_dumps % dump_every) == 0) dump_snap_tas();
    tas_dumps++;
}
static int nmi_seen;
static void nmi_hook(const char *site, uint64_t frame) {
    (void)site;
    nmi_seen++;
    if (tas_pads && mes_bf && tas_dumps < (int)mes_bf_n) ram[0xBF] = mes_bf[tas_dumps];
    if (!tas_pads && (nmi_seen % dump_every) == 0) { dump_nmi = nmi_seen; dump_snap((int)frame); }
    if (nmi_seen >= target_frames) longjmp(eng_jb, 2);
}
/* The lift models each 6502 JMP to another function as a C call, so the
   game's infinite main loops (C085->E3B4->D5B3->LE347->C085 and the E902
   per-wall setup loop) nest ~1KB of C stack per wall. The 6502 state stays
   exact; only C depth grows. Run on a 1GB-stack thread so long sessions
   survive (only touched pages commit). */
static void *eng_thread(void *u) {
    (void)u;
    int rc = setjmp(eng_jb);
    if (rc == 0) {
        printf("reset: calling b7_entry_FFDA\n");
        b7_entry_FFDA();
        printf("reset returned?! wall=%llu\n",(unsigned long long)wall_no);
    } else if (rc == 1) {
        printf("TRAP-DURING-RUN wall=%llu nmis=%d\n",(unsigned long long)wall_no,nmi_seen);
    } else {
        printf("target frames reached: nmis=%d wall=%llu traps=%d\n",nmi_seen,(unsigned long long)wall_no,trap_count);
        printf("spr0 reads-computed=%llu reads-fallback=%llu\n",(unsigned long long)spr0_n_computed,(unsigned long long)spr0_n_fallback);
    }
    return (void *)(long)rc;
}
int main(int argc, char **argv) {
    setvbuf(stdout, ((void*)0), _IONBF, 0);
    sigsetup();
    const char *romp = argc>1?argv[1]:"ROM";
    const char *tapep = argc>2?argv[2]:"TAPE";
    target_frames = argc>3?atoi(argv[3]):600;
    FILE *rf = fopen(romp,"rb");
    if (!rf) { printf("no rom\n"); return 2; }
    uint8_t hdr[16];
    if (fread(hdr,1,16,rf)!=16||memcmp(hdr,"NES\032",4)!=0){printf("bad rom\n");return 2;}
    for (int i=0;i<8;i++) if(fread(prg[i],1,0x4000,rf)!=0x4000){printf("short rom\n");return 2;}
    if(fread(chr,1,131072,rf)!=131072){printf("short chr\n");return 2;}
    fclose(rf);
    load_tape(tapep);
    tweaks_from_rom();
    for (int ai = 4; ai < argc; ai++) {
        const char *a = argv[ai];
        if (!strcmp(a, "--redux")) tweaks_apply_redux();
        else if (!strcmp(a, "--base")) tweaks_apply_base();
        else if (!strncmp(a, "--bird=", 7)) { tw_bird = (uint8_t)strtoul(a+7, 0, 0); }
        else if (!strncmp(a, "--knock=", 8)) tw_knock = (uint8_t)strtoul(a+8, 0, 0);
        else if (!strncmp(a, "--drift=", 8)) tw_drift = (uint8_t)strtoul(a+8, 0, 0);
        else if (!strncmp(a, "--wrap=", 7)) tw_wrap = (uint8_t)strtoul(a+7, 0, 0);
        else if (!strncmp(a, "--pads=", 7)) { load_pads_bin(a+7); }
        else if (!strncmp(a, "--shift=", 8)) { tas_shift = atoi(a+8); }
        else if (!strncmp(a, "--dumpn=", 8)) { dump_every = atoi(a+8); if (dump_every < 1) dump_every = 1; }
        else if (!strncmp(a, "--mesbf=", 8)) { load_mesbf(a+8); }
        else if (!strncmp(a, "--mes2c=", 8)) { load_mes2c(a+8); }
        else if (!strncmp(a, "--mespoll=", 10)) { load_mespoll(a+10); }
        else if (!strcmp(a, "--wrtrace")) { tas_wr_trace = 1; }
        else { printf("unknown flag %s\n", a); return 2; }
    }
    prg[0][0xB56B - 0x8000] = tw_bird;
    printf("tweaks bird=%02X knock=%02X drift=%02X wrap=%02X\n", tw_bird, tw_knock, tw_drift, tw_wrap);
    A=0;X=0;Y=0;S=0xFD;P=0x24;cycles=7;wall_no=0;ppu_frame=1;
    swbank=prg[0]; synced_cyc=0; mcpu_clk=108; ppu_mclk=0; dmc_clk_prev=(uint64_t)-1; mmc_shift=0; mmc_count=0; mmc_ctrl=0x0C;
    apu_head=0;
    reg2000=0; pad_pos1=8; pad_pos2=8; strobe=0;
    nmi_armed=1; pad_sample_fn=pad_sample; nmi_fire_fn=b7_entry_F91A;
    if (tas_pads) { pad_sample_fn=tas_sample; tas_entry_fn=tas_entry_hook; printf("tas per-frame pads on (shift=%d, dumpn=%d)\n", tas_shift, dump_every); }
    nmi_log_fn=nmi_hook;
    snapf = fopen("eng_snap.bin","wb");
    {
        pthread_t th; pthread_attr_t at; void *trc = 0;
        pthread_attr_init(&at);
        pthread_attr_setstacksize(&at, (size_t)1024*1024*1024);
        if (pthread_create(&th, &at, eng_thread, 0) != 0) { printf("no thread\n"); return 2; }
        pthread_join(th, &trc);
        long rc = (long)trc;
        fclose(snapf);
        return rc == 2 ? 0 : 3;
    }
}

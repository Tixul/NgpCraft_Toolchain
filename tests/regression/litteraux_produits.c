#include "game.h"

unsigned long fz_res[64];
unsigned long fz_emp[64];
unsigned char fz_fait;
int g_i;
short g_v;
short g_a;
short g_b;
unsigned short g_k;
unsigned short g_w;
unsigned long g_l;
long g_sl;
unsigned short tw[8];
unsigned short ta[8];
short ts[8];
short tt[8];
short tc[8];
short *p_s;

static unsigned short e0(void) { return (g_i + 0x9802) >> 1; }
static unsigned long e1(void) { return g_i / 0x9802; }
static unsigned long e2(void) { return (unsigned long)(g_i | 0x8000); }
static unsigned long e3(void) { return (unsigned long)(0x9800 + 2); }
static unsigned short e4(void) { return g_i < 0x9802; }
static unsigned long e5(void) { g_l = ~0x67ff; return g_l; }
static unsigned long e6(void) { unsigned long v = -2; return v + g_w; }
static unsigned long e7(void) { g_sl = ~1; return (unsigned long)g_sl; }
static unsigned short e8(void) { short s = ts[g_w >> 13]; short c = ts[((g_w >> 13) + 3) & 7]; short u = g_a; short v = g_b; unsigned short k = g_k; ta[k] = (unsigned short)(((long)u * (long)s - (long)v * (long)c) >> 13); tc[k] = (short)(((long)u * (long)c + (long)v * (long)s) >> 13); return (unsigned short)(ta[k] ^ tc[k]); }
static unsigned short e9(void) { short s = ts[g_k & 3]; short c = ts[(g_k + 1) & 3]; g_a += (short)((long)g_v * s >> 8); g_b -= (short)((long)g_v * c >> 8); return g_a ^ g_b; }
static unsigned long e10(void) { short s = ts[g_k & 3]; return (unsigned long)(((long)g_v * (long)s - (long)g_i * (long)ts[0]) >> 5); }
static unsigned long e11(void) { return (unsigned long)((long)g_v * *p_s); }
static unsigned short e12(void) { unsigned short k = g_k; short a, b; ta[k] = 0; if (tw[k] == 0) return 1; a = (short)(ts[k] - g_v); b = (short)(tt[k] - g_i); ta[k] = a; tc[k] = b; if (a < b) return ta[k]; ta[k] = 5; return (unsigned short)(ta[k] + tc[k]); }
static unsigned long e13(void) { return (g_l & 0xff00) | (g_w >> 8); }
static unsigned short e14(void) { return (unsigned short)((g_w & 0xff) << 8) | (g_w >> 8); }
static unsigned short e15(void) { return (unsigned short)(g_i >> ((unsigned char)g_k & 15)); }

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 64; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 8; j++) { tw[j] = (unsigned short)(j * 7 & 5); ta[j] = j; ts[j] = (short)(j * 3111 - 9000); tt[j] = (short)(700 - j * 911); tc[j] = 0; }
    g_a = 100; g_b = -77;
    for (j = 0; j < 4; j++) {
        g_i = (int)(j * 9001 - 12345); g_v = (short)(3000 - j * 2500); g_k = (unsigned short)(j + 1); g_w = (unsigned short)(0x9234 + j * 0x101);
        g_l = 0x81234567UL + j; p_s = &ts[j + 2];
        fz_res[j * 16 + 0] = (unsigned long)e0();
        fz_res[j * 16 + 1] = (unsigned long)e1();
        fz_res[j * 16 + 2] = (unsigned long)e2();
        fz_res[j * 16 + 3] = (unsigned long)e3();
        fz_res[j * 16 + 4] = (unsigned long)e4();
        fz_res[j * 16 + 5] = (unsigned long)e5();
        fz_res[j * 16 + 6] = (unsigned long)e6();
        fz_res[j * 16 + 7] = (unsigned long)e7();
        fz_res[j * 16 + 8] = (unsigned long)e8();
        fz_res[j * 16 + 9] = (unsigned long)e9();
        fz_res[j * 16 + 10] = (unsigned long)e10();
        fz_res[j * 16 + 11] = (unsigned long)e11();
        fz_res[j * 16 + 12] = (unsigned long)e12();
        fz_res[j * 16 + 13] = (unsigned long)e13();
        fz_res[j * 16 + 14] = (unsigned long)e14();
        fz_res[j * 16 + 15] = (unsigned long)e15();
    }
    fz_fait = 0x5A;
}

void ngc_game_init(void)
{
    fz_fait = 0;
    fz_run();
}

void ngc_game_tick(void)
{
}

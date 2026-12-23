#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
unsigned char g_c;
unsigned char g_n;
unsigned char g_u;
signed char g_s;

static unsigned long v1(void) { return (unsigned long)(g_c ? ((unsigned char)0x12345UL << (g_n & 7)) : g_s); }
static unsigned long v2(void) { return (unsigned long)(g_c ? (200 << (g_n & 7)) : g_u); }
static unsigned long v3(void) { return (unsigned long)(g_c ? g_u : (((unsigned char)0x45 << (g_n & 7)) + g_u)); }
static unsigned long v4(void) { return (unsigned long)(g_c ? (g_u << (g_n & 7)) : g_s); }
static unsigned long w1(void) { long k = 0x7fffffffL; return (unsigned long)((unsigned short)0x7fffffffUL * (unsigned short)k) >> (g_n & 31); }
static unsigned long w2(void) { long k = 0x7fffffffL; return (unsigned long)((unsigned short)0x7fffffffUL * (unsigned short)k) << (g_n & 7); }
static unsigned long w3(void) { long k = 0x7fffffffL; return (unsigned long)((unsigned short)0x7fffffffUL * (unsigned short)k); }

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++) {
        g_c = (unsigned char)(j & 1); g_n = (unsigned char)(j + 3); g_u = (unsigned char)(0x90 + j); g_s = (signed char)(-5 - j);
        fz_res[j * 8 + 0] = v1();
        fz_res[j * 8 + 1] = v2();
        fz_res[j * 8 + 2] = v3();
        fz_res[j * 8 + 3] = v4();
        fz_res[j * 8 + 4] = w1();
        fz_res[j * 8 + 5] = w2();
        fz_res[j * 8 + 6] = w3();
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

#include "game.h"

unsigned long fz_res[64];
unsigned long fz_emp[64];
unsigned char fz_fait;
unsigned char g_n;
unsigned char g_u;
unsigned char g_t[4];
signed char g_s;
unsigned short g_w;
unsigned long g_l;

static unsigned short e0(void) { return (3 << (g_n & 7)) + g_u; }
static unsigned short e1(void) { return (200 << (g_n & 7)) - g_u; }
static unsigned short e2(void) { return ((unsigned char)0x45 << (g_n & 7)) * g_u; }
static unsigned short e3(void) { return ((unsigned char)0xC5 << (g_n & 7)) / (g_u | 1); }
static unsigned short e4(void) { return (1 << g_n) | g_u; }
static unsigned short e5(void) { return (200 << (g_n & 7)) ^ g_s; }
static unsigned short e6(void) { return g_u + (0x80 >> (g_n & 7)); }
static unsigned short e7(void) { return ((3 << (g_n & 7)) + g_u) >> 1; }
static unsigned char e8(void) { return g_u | (1 << (g_n & 7)); }
static unsigned char e9(void) { return ((3 << (g_n & 7)) + g_u) >> 1; }
static signed char e10(void) { return g_s + (3 << (g_n & 7)); }
static unsigned long e11(void) { return (unsigned long)((200 << (g_n & 7)) + g_u); }
static unsigned long e12(void) { return g_l << g_n; }
static unsigned short e13(void) { return g_w >> (g_n & 7); }
static unsigned short e14(void) { return 1 << (7 - (g_n & 3)); }
static unsigned char e15(void) { return (g_t[g_n >> 3] & (0x80 >> (g_n & 7))) ? 1 : 0; }

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 64; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++) {
        g_n = (unsigned char)(j * 3 + 1); g_u = (unsigned char)(0x90 + j * 37); g_s = (signed char)(-5 - j * 20);
        g_w = (unsigned short)(0x9234 + j); g_l = 0x81234567UL + j; g_t[0] = 0x5a; g_t[1] = 0xc3;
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

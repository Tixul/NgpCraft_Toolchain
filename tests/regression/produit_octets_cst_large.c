#include "game.h"

unsigned long fz_res[64];
unsigned long fz_emp[64];
unsigned char fz_fait;
unsigned char g_a;
unsigned char g_b;
unsigned char g_c;
unsigned char g_d;
signed char g_s;
signed char g_t;
unsigned short g_w;
unsigned char g_n;

static unsigned char vu(unsigned char x) { g_n++; return x; }

static unsigned short e0(void) { return (unsigned short)g_a * (unsigned short)((unsigned char)g_b * (unsigned char)g_c); }
static unsigned short e1(void) { return (unsigned short)((unsigned char)g_b * (unsigned char)g_c) * (unsigned short)g_a; }
static unsigned short e2(void) { return (unsigned short)(g_a * g_b) * (unsigned short)(g_c * g_d); }
static unsigned short e3(void) { return (unsigned short)(g_b * 5) * g_a; }
static unsigned short e4(void) { return (unsigned short)g_a * (unsigned short)(g_b * g_c) + 1; }
static unsigned short e5(void) { return (unsigned short)(unsigned char)(g_a ^ g_b) * (unsigned short)(g_b * g_c); }
static unsigned short e6(void) { return (unsigned short)g_a * (unsigned short)(unsigned char)(g_b + g_c); }
static short e7(void) { return (short)g_s * (short)(g_t * g_t); }
static unsigned short e8(unsigned char k)
{
    signed char v = g_s;
    unsigned short r = 0;
    unsigned char i;
    for (i = 0; i < k; i++) {
        r += (unsigned short)((((unsigned char)v >= 0x80000000UL)) || vu(i));
        r += (unsigned short)((((unsigned char)v < 0x100UL)) && vu(i));
        r += (unsigned short)((((unsigned char)v >= 0x100UL)) && vu(i));
        r += (unsigned short)((((unsigned char)v < 0x12300UL)) || vu(i));
        v = (signed char)(v + vu(3));
    }
    return r;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 64; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++) {
        g_a = (unsigned char)(7 + j * 61); g_b = (unsigned char)(0x90 + j * 37); g_c = (unsigned char)(200 - j * 11);
        g_d = (unsigned char)(33 + j); g_s = (signed char)(-5 - j * 20); g_t = (signed char)(-100 + j * 9);
        g_n = 0;
        fz_res[j * 10 + 0] = (unsigned long)e0();
        fz_res[j * 10 + 1] = (unsigned long)e1();
        fz_res[j * 10 + 2] = (unsigned long)e2();
        fz_res[j * 10 + 3] = (unsigned long)e3();
        fz_res[j * 10 + 4] = (unsigned long)e4();
        fz_res[j * 10 + 5] = (unsigned long)e5();
        fz_res[j * 10 + 6] = (unsigned long)e6();
        fz_res[j * 10 + 7] = (unsigned long)e7();
        fz_res[j * 10 + 8] = (unsigned long)e8((unsigned char)(j + 2));
        fz_res[j * 10 + 9] = (unsigned long)g_n;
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

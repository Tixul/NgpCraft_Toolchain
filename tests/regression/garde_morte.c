#include "game.h"

unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
static unsigned short g_a, g_b, g_c;
static unsigned char grp[16];
static unsigned char joy, joyp;

static unsigned char probe(unsigned short a, unsigned short b, unsigned short c, unsigned char d)
{
    return (unsigned char)((a + b + c + d) & 1u);
}

static unsigned char overlap(void)
{
    return (unsigned char)(g_a & 3u);
}

static void f(unsigned char mask)
{
    unsigned short x0, x1, x2, x3, x4, x5, x6, x7;
    unsigned char hit;
    x0 = g_a; x1 = g_b; x2 = g_c; x3 = g_a + g_b; x4 = g_b + g_c; x5 = g_a ^ g_c; x6 = g_a - 3; x7 = g_c + 9;
    if (mask & 1) {
        if (probe(x0, x1, x2, 0x60)) g_a = x3;
        if (probe(x3, x4, x5, 2)) g_b = x6;
        g_c = x7 + x0 + x1 + x2 + x3 + x4 + x5 + x6;
    }
    if (mask & 4) {
        hit = overlap();
        if (hit != 255u && (grp[hit] & 0x0F)) {
        } else if (joy & 0x10 & joyp) {
            if (hit == 255u) hit = 255u;
        }
    }
    if (mask & 8) {
    }
}

static unsigned short appel(unsigned char mask)
{
    unsigned short garde = 0x1234;
    f(mask);
    return (unsigned short)(garde + g_a + g_b + g_c);
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        g_a = (unsigned short)(j * 7u + 1u); g_b = (unsigned short)(j * 13u + 2u); g_c = (unsigned short)(j * 5u + 3u);
        grp[0] = j; grp[1] = (unsigned char)(j + 1u); grp[2] = 0; grp[3] = 0x10;
        joy = (unsigned char)(0x10u * (j & 1u)); joyp = 0xFF;
        fz_res[j * 4 + 0] = appel(0x0D);
        fz_res[j * 4 + 1] = appel(0x05);
        fz_res[j * 4 + 2] = appel(0x0C);
        fz_res[j * 4 + 3] = appel(0x01);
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

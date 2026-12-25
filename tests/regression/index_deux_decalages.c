#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
#define HAUT ((const unsigned char *)0x00A000)
static const short g_sin[20] = { 0, 98, 181, 237, 256, 237, 181, 98, 0, -98, -181, -237, -256, -237, -181, -98, 0, 98, 181, 237 };
static unsigned short g_dir, g_px, g_py, g_pz;
static unsigned long g_s;

static void f1(void)
{
    unsigned short i, x, y, g, t, a, b;
    x = g_px >> 4; y = g_py >> 4; g = 0;
    for (i = 12; i < 60; i += 12) {
        b = y - ((g_sin[g_dir] * (short)i) >> 4);
        a = x + ((g_sin[(g_dir + 4) & 15] * (short)i) >> 4);
        t = HAUT[(unsigned short)(((b >> 2) & 15) << 8) + ((a >> 2) & 255)];
        if (t > g) g = t;
        g_s = g_s * 3 + t;
    }
    g_pz = g;
}

static void f2(void)
{
    unsigned short i, x, y, g, t, a, b;
    x = g_px >> 4; y = g_py >> 4; g = 0;
    for (i = 12; i < 60; i += 12) {
        b = y - ((g_sin[g_dir] * (short)i) >> 4); a = x + ((g_sin[(g_dir + 4) & 15] * (short)i) >> 4);
        t = HAUT[(unsigned short)(((b >> 2) & 15) << 8) + ((a >> 2) & 255)]; if (t > g) g = t;
    }
    g_pz = g;
}

static void fz_run(void)
{
    unsigned char j;
    unsigned short k;
    for (k = 0; k < 4096; k++) ((unsigned char *)0x00A000)[k] = (unsigned char)(k * 7 + (k >> 8) * 13);
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 10; j++) {
        g_dir = (unsigned short)(j & 15); g_px = (unsigned short)(j * 1777u); g_py = (unsigned short)(j * 911u + 300u);
        g_s = j;
        f1();
        fz_res[j * 2 + 0] = g_s;
        f2();
        fz_res[j * 2 + 1] = g_pz;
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

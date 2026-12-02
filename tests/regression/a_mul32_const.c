/* Regression: 32-bit product by a constant of the form (2^p +/- 1) * 2^k */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
static const short g_dy[4] = { 3, -7, 181, -32000 };
static const unsigned long g_x[4] = { 1UL, 0x12345UL, 0x7FFFFUL, 0xFFFFFFF0UL };

static unsigned long f0(short dy) { return ((unsigned long)(dy * dy)) * 255; }
static unsigned long f1(unsigned long x) { return x * 24 + x * 7 - x * 64; }
static long f2(long x) { return x * 9 - x * 255; }

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        fz_res[j * 2 + 0] = f0(g_dy[j]) ^ f1(g_x[j]);
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 1] = (unsigned long)f2((long)g_x[j]);
        fz_emp[j * 2 + 1] = 0;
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

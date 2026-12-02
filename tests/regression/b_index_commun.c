/* Regression: costly index shared by two tables (cos/sin style) */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;

static const short tc[16] = { 64,59,45,24,0,-24,-45,-59,-64,-59,-45,-24,0,24,45,59 };
static const short ts[16] = { 0,24,45,59,64,59,45,24,0,-24,-45,-59,-64,-59,-45,-24 };
static unsigned long f0(unsigned short a, unsigned short d, unsigned short r)
{
    unsigned short i; unsigned long h = 0; short v;
    for (i = 0; i < 16; i += 3) {
        v = tc[(i + a + d - 5) & 15] * r; h = (h << 2) ^ (unsigned short)v;
        v = ts[(i + a + d - 5) & 15] * r; h = (h << 2) ^ (unsigned short)v;
    }
    return h;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        fz_res[j * 2 + 0] = f0(j, (unsigned short)(j + 3), 5);
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 1] = f0((unsigned short)(7 - j), 2, (unsigned short)(j + 1));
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

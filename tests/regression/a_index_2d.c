/* Regression: 2-D index shared by two reads of the same element (fillLine style) */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
static const unsigned short l1[4][32] = { {0x1001,0x2002,0x0003,0xF004,0x0000,0x1fff}, {0x3005,0,0x0FFF,0x8001}, {7,8,9}, {0xFFFF,0x1234} };
static const unsigned short l0[4][32] = { {0x0101,0,0x2222}, {0x0FF0,0x1111}, {0xF00F,3,4,5}, {9,8,7,6,5,4} };
static const unsigned char p1[16] = { 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16 };
static unsigned short sp1[64], sp2[64];

static unsigned long fill(unsigned short n, unsigned short r, unsigned short ts1, unsigned short ts2)
{
    unsigned short j, f, t; unsigned long h = 0;
    for (j = 0; j < 32; j++) {
        f = l1[r][j] & 0xf000;
        t = l1[r][j] & 0x0fff;
        sp1[n] = f | (t == 0 ? 0 : (t + ts1) | (((unsigned short)p1[(t - 1) & 15]) << 9));
        f = l0[r][j] & 0xf000;
        t = l0[r][j] & 0x0fff;
        sp2[n++] = f | (t == 0 ? 0 : (t + ts2) | (((unsigned short)p1[(t - 1) & 15]) << 9));
        h = (h << 1) ^ sp1[(n - 1) & 63] ^ ((unsigned long)sp2[(n - 1) & 63] << 7);
    }
    return h;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        fz_res[j * 2 + 0] = fill(j, j, 3, 9);
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 1] = fill((unsigned short)(j + 5), (unsigned short)(3 - j), 100, 1);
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

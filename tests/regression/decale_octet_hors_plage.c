#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
unsigned short g[24];
unsigned char nn[2];

static void sonde(unsigned char j, unsigned char n)
{
    unsigned char k = j * 12;
    g[k + 0] = (unsigned char)((unsigned char)0xffffffffUL * (unsigned char)7) >> (n & 15);
    g[k + 1] = (unsigned char)((unsigned char)3 * (unsigned char)5) >> (n & 15);
    g[k + 2] = (unsigned char)((unsigned char)200 + (unsigned char)100) >> (n & 15);
    g[k + 3] = ((unsigned char)200 + (unsigned char)100) >> (n & 15);
    g[k + 4] = (signed char)((signed char)100 + (signed char)100) >> (n & 15);
    g[k + 5] = (signed char)((signed char)-100 - (signed char)100) >> (n & 15);
    g[k + 6] = (unsigned char)((unsigned char)200 * (unsigned char)200) >> (n & 15);
    g[k + 7] = ((unsigned char)200 + (unsigned char)100) << (n & 15);
    g[k + 8] = (1 + 2) << (n & 15);
    g[k + 9] = (100 + 100) << (n & 15);
    g[k + 10] = (100 + 100) >> (n & 15);
    g[k + 11] = (-100 - 100) >> (n & 15);
}

static void fz_run(void)
{
    unsigned char j;
    nn[0] = 3;
    nn[1] = 10;
    for (j = 0; j < 2; j++)
        sonde(j, nn[j]);
    for (j = 0; j < 2; j++) {
        fz_res[j * 16 + 0] = g[j * 12 + 0];
        fz_res[j * 16 + 1] = g[j * 12 + 1];
        fz_res[j * 16 + 2] = g[j * 12 + 2];
        fz_res[j * 16 + 3] = g[j * 12 + 3];
        fz_res[j * 16 + 4] = g[j * 12 + 4];
        fz_res[j * 16 + 5] = g[j * 12 + 5];
        fz_res[j * 16 + 6] = g[j * 12 + 6];
        fz_res[j * 16 + 7] = g[j * 12 + 7];
        fz_res[j * 16 + 8] = g[j * 12 + 8];
        fz_res[j * 16 + 9] = g[j * 12 + 9];
        fz_res[j * 16 + 10] = g[j * 12 + 10];
        fz_res[j * 16 + 11] = g[j * 12 + 11];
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

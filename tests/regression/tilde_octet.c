#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
long g[16];

static void sonde(void)
{
    g[0] = (long)((unsigned char)(~(unsigned char)(0)) << 1);
    g[1] = (long)((unsigned char)(~0) << 1);
    g[2] = (long)((unsigned char)(300) << 1);
    g[3] = (long)((unsigned char)(1+2) << 8);
    g[4] = (long)((1+2) << 8);
    g[5] = (long)((unsigned char)(200+100) << 1);
    g[6] = (long)((unsigned char)((unsigned char)200+(unsigned char)100) << 1);
    g[7] = (long)((unsigned char)(-1) << 1);
    g[8] = (long)((unsigned char)(0-1) << 1);
    g[9] = (long)((signed char)(~0) << 1);
    g[10] = (long)((~(unsigned char)0) << 1);
    g[11] = (long)((unsigned char)(~(unsigned char)(0)) >> 1);
    g[12] = (long)((unsigned char)(255) << 1);
    g[13] = (long)((unsigned char)(-(unsigned char)1) << 1);
    g[14] = (long)((unsigned char)((unsigned char)15 & 0xF) << 4);
    g[15] = (long)((~(signed char)5) << 2);
}

static void fz_run(void)
{
    unsigned char j;
    sonde();
    for (j = 0; j < 2; j++) {
        fz_res[j * 16 + 0] = g[j * 8 + 0];
        fz_res[j * 16 + 1] = g[j * 8 + 1];
        fz_res[j * 16 + 2] = g[j * 8 + 2];
        fz_res[j * 16 + 3] = g[j * 8 + 3];
        fz_res[j * 16 + 4] = g[j * 8 + 4];
        fz_res[j * 16 + 5] = g[j * 8 + 5];
        fz_res[j * 16 + 6] = g[j * 8 + 6];
        fz_res[j * 16 + 7] = g[j * 8 + 7];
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

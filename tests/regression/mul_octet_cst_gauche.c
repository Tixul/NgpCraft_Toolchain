#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
unsigned short g[12];
long s32;
unsigned char cc;

static void sonde(void)
{
    unsigned char k;
    for (k = 0; k < 12; k++)
        g[k] = 0xFFFF;
    g[0] &= (unsigned short)((unsigned char)((unsigned long)(5) - (unsigned long)(0)) * (unsigned char)(s32));
    g[1] &= (unsigned short)((unsigned char)(5) * (unsigned char)(s32));
    g[2] &= (unsigned short)((unsigned char)(5UL) * (unsigned char)(s32));
    g[3] = (unsigned short)((unsigned char)(5UL) * (unsigned char)(s32));
    g[4] = (unsigned short)((unsigned char)(5UL) * cc);
    g[5] = (unsigned short)((unsigned char)(5) * cc);
    g[6] = (unsigned short)((unsigned char)(2 + 3) * cc);
    g[7] = (unsigned short)((unsigned char)((unsigned long)(7) - (unsigned long)(1)) * cc);
    g[8] = (unsigned short)((unsigned char)(2 + 2) * cc);
    g[9] = (unsigned short)((unsigned char)((unsigned long)(4) - (unsigned long)(0)) * cc);
    g[10] = (unsigned short)(cc * (unsigned char)(2 + 2));
    g[11] = (unsigned short)((unsigned char)(1 + 0) * cc);
}

static void fz_run(void)
{
    unsigned char j;
    s32 = 0x123456D7L;
    cc = 0xE9;
    sonde();
    for (j = 0; j < 1; j++) {
        fz_res[j * 12 + 0] = g[j * 12 + 0];
        fz_res[j * 12 + 1] = g[j * 12 + 1];
        fz_res[j * 12 + 2] = g[j * 12 + 2];
        fz_res[j * 12 + 3] = g[j * 12 + 3];
        fz_res[j * 12 + 4] = g[j * 12 + 4];
        fz_res[j * 12 + 5] = g[j * 12 + 5];
        fz_res[j * 12 + 6] = g[j * 12 + 6];
        fz_res[j * 12 + 7] = g[j * 12 + 7];
        fz_res[j * 12 + 8] = g[j * 12 + 8];
        fz_res[j * 12 + 9] = g[j * 12 + 9];
        fz_res[j * 12 + 10] = g[j * 12 + 10];
        fz_res[j * 12 + 11] = g[j * 12 + 11];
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

/* Regression: volatile byte at a fixed address read into a 16-bit variable */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
unsigned char g_lvl;

#define OCT (*(volatile unsigned char *)0x5F00)

static unsigned short f0(unsigned short k)
{
    unsigned short j, n = 0;
    *(volatile unsigned short *)0x5F00 = (unsigned short)(0x5500 | k);
    if ((j = OCT) & 0x40 && (g_lvl < 3)) n = 1;
    while ((j = OCT) & 0x80) { *(volatile unsigned char *)0x5F00 = 0; }
    return j + n;
}

static unsigned short f1(unsigned short k)
{
    unsigned short j;
    *(volatile unsigned short *)0x5F00 = (unsigned short)(0xA700 | k);
    j = OCT;
    return j;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        fz_res[j * 2 + 0] = (unsigned long)f0((unsigned short)(0x41 + j * 0x40));
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 1] = (unsigned long)f1((unsigned short)(0x3C + j));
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

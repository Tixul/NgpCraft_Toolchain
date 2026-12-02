/* Regression: byte value stored to a 16-bit fixed address; k | 0x5500 */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
unsigned char g_lvl;

static unsigned short f0(unsigned char k)
{
    *(volatile unsigned short *)0x5F02 = 0xFFFF;
    *(volatile unsigned short *)0x5F02 = 0x5500 | k;
    return *(volatile unsigned short *)0x5F02;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        fz_res[j * 2 + 0] = (unsigned long)f0((unsigned char)(0x81 + j));
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 1] = (unsigned long)f0((unsigned char)j);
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

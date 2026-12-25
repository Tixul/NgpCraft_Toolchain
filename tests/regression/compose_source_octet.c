#include "game.h"
unsigned long fz_res[18];
unsigned long fz_emp[18];
unsigned char fz_fait;
unsigned char g8[8];
unsigned short g16[8];
short gs;
static unsigned long f(unsigned short y, unsigned short n)
{
    signed char w; unsigned char k = 0;
    if (y > n) w = -1; else w = 1;
    for (; y != n && k < 40; y += w) { k++; g16[k & 7] ^= y; }
    return ((unsigned long)k << 16) | y;
}
static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 8; j++) { g8[j] = (unsigned char)(j * 37); g16[j] = (unsigned short)(j * 1111); }
    gs = 0;
    for (j = 0; j < 18; j++) {
        fz_res[j * 1 + 0] = f((unsigned short)(j * 3), 20);
        fz_emp[j * 1 + 0] = g16[7];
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

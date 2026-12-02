/* Regression: local array plus variable index passed as an argument */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
unsigned char g_lvl;

static unsigned short somme(const char *s)
{
    unsigned short h = 0;
    while (*s) h = (unsigned short)(h * 31 + (unsigned char)*s++);
    return h;
}

static unsigned short f0(unsigned short i)
{
    char buf[10];
    unsigned char j = 9;
    buf[j] = 0;
    do {
        buf[--j] = (char)('0' + (i % 10));
        i /= 10;
    } while (i > 0);
    return somme(buf + j);
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        fz_res[j * 2 + 0] = (unsigned long)f0((unsigned short)(7 + j * 1234));
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 1] = (unsigned long)f0((unsigned short)(j * 3));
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

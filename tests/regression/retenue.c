/* Regression: c = (u32)<expression> + c with c a local 32-bit integer was taken for the
   advance of a byte pointer (the carry was lost). */
#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;

static unsigned short tab[6];

static unsigned long decale(int n, int sh)
{
    unsigned long c = 0UL;
    int i;
    for (i = 0; i < n; i++) {
        c = ((unsigned long)tab[i] << 3) + c;
        tab[i] = (unsigned short)c;
        c = c >> (sh & 15);
    }
    return c;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++) {
        tab[0] = 0x1234; tab[1] = 0x8765; tab[2] = 0xffff; tab[3] = 3; tab[4] = 0xfedc; tab[5] = 9;
        fz_res[j * 8 + 0] = decale(6, 16 - j);
        fz_res[j * 8 + 1] = (unsigned long)tab[0] | ((unsigned long)tab[1] << 16);
        fz_res[j * 8 + 2] = (unsigned long)tab[2] | ((unsigned long)tab[4] << 16);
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

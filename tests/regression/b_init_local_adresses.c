/* Regression: local array / struct initialized with addresses */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
unsigned char g_lvl;

static const unsigned char m0[] = {3, 1, 4};
static const unsigned char m1[] = {1, 5, 9};
static const unsigned char m2[] = {2, 6, 5};
struct S { unsigned char a; unsigned char b; const unsigned char *p; };

static unsigned short f0(unsigned char k)
{
    const unsigned char *t[3] = {m0, m1, m2};
    unsigned short n[3] = {100, 200, 300};
    return (unsigned short)(t[k % 3][k % 3] + n[k % 3]);
}

static unsigned short f1(unsigned char k)
{
    struct S s = {7, 9, m1};
    return (unsigned short)(s.p[k % 3] + s.a * s.b);
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        fz_res[j * 2 + 0] = (unsigned long)f0(j);
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 1] = (unsigned long)f1(j);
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

/* Regression: a structure of 2 or 4 bytes returned by value (div_t) is returned in HL/XHL,
   read from its stack slot. */
#include "game.h"

unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;

typedef struct { int quot; int rem; } div2_t;
typedef struct { unsigned char a; unsigned char b; } p2_t;

static div2_t mydiv(int a, int b)
{
    div2_t r;
    r.quot = a / b;
    r.rem = a % b;
    return r;
}

static p2_t mk(unsigned char x)
{
    p2_t p;
    p.a = x;
    p.b = (unsigned char)(x * 3 + 1);
    return p;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++) {
        div2_t d = mydiv(1000 + j * 77, 7 + j);
        p2_t p = mk((unsigned char)(j * 41 + 5));
        fz_res[j * 8 + 0] = (unsigned long)(unsigned int)d.quot | ((unsigned long)(unsigned int)d.rem << 16);
        fz_res[j * 8 + 1] = (unsigned long)p.a | ((unsigned long)p.b << 8);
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

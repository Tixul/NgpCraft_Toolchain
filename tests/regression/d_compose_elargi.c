/* Regression: compound assignment on a 32-bit target with a narrower operand */
#include "game.h"

unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;

static const unsigned short hv[4] = { 0x8001, 0x1234, 0xFFFF, 7 };
static const unsigned char bv[4] = { 0x81, 0x7F, 0xFF, 2 };
static const short sv[4] = { -2, 300, -32768, 5 };
static unsigned long f0(unsigned char j)
{
    unsigned long acc = 0x12340000UL; unsigned short c = hv[j]; unsigned char b = bv[j];
    acc |= c; acc += b; acc &= 0xFFFF7FFFUL; acc ^= c;
    return acc;
}
static long f1(unsigned char j)
{
    long acc = -100000L; short c = sv[j];
    acc |= c; acc += c; acc -= c;
    return acc;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        fz_res[j * 2 + 0] = f0(j);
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

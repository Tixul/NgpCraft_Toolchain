#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
static short predire(short bx, short by, signed char dvx, signed char dvy, short cible)
{
    short x = bx;
    short y = by;
    signed char vx = dvx;
    signed char vy = dvy;
    unsigned char pas = 0;
    while (pas < 80) {
        x += vx;
        y += vy;
        if (y <= 24) { y = 24; vy = (signed char)(-vy); }
        else if (y >= 151) { y = 151; vy = (signed char)(-vy); }
        if (x <= 0) { x = 0; vx = (signed char)(-vx); }
        else if (x >= 159) { x = 159; vx = (signed char)(-vx); }
        if (vx > 0 && x >= cible) return y;
        pas++;
    }
    return y;
}
static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++)
        fz_res[j * 1 + 0] = (unsigned long)predire((short)(20 + j * 40), (short)(30 + j * 35), (signed char)(3 - j * 2), (signed char)(2 - j), 140);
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

#include "game.h"
unsigned long fz_res[24];
unsigned long fz_emp[24];
unsigned char fz_fait;
typedef struct { short x, z; } Vx;
static Vx gv[3];
static unsigned short h2(Vx *v)
{
    __asm("nop");
    return (unsigned short)(v->z & 1);
}
static short h3(Vx *v, short r)
{
    short q = 6;
    q += r;
    if (!h2(v)) {
    if ((3) >= 4) return (v->x + 100);
    }
    if ((q) <= 4) return 0;
    v->x = (short)(300 ^ v->z);
    return 1;
}
void ngc_game_init(void)
{
    unsigned char j;
    fz_fait = 0;
    for (j = 0; j < 3; j++) { gv[j].x = (short)(j * 77); gv[j].z = j; }
    for (j = 0; j < 12; j++) {
        fz_res[j * 2 + 0] = (unsigned short)h3(&gv[j % 3], (short)(j - 5));
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 1] = (unsigned short)gv[j % 3].x;
        fz_emp[j * 2 + 1] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}

#include "game.h"
unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
static unsigned long k_out;
static void put(u8 n, u16 t, u8 x, u8 y, u8 p, u8 prio)
{
    k_out = k_out * 31UL + ((unsigned long)t << 16) + ((unsigned long)p << 8) + (unsigned long)(u8)(n + x + y + prio);
}
static u8 un(u8 v) { return (u8)(v + 1); }

#define ADD(a,b,m) (((a)+(b))%(m))
#define WRAP(a) ((a) & 0x3ff)
static u16 lvl_w, lvl_h, x, y;
static u8 g_j;
static u8 carte[16][16];
#define MAP(cx,cy) carte[(cy) & 15][(cx) & 15]
static unsigned long f0(u8 j)
{
    u8 i; unsigned long s = 0;
    for (i = 0; i < 16; i++) { u8 k; for (k = 0; k < 16; k++) carte[i][k] = (u8)(i * 16 + k); }
    lvl_w = 40 + j; lvl_h = 30 + j * 3; x = 37 + j; y = 21;
    for (i = 0; i < 10; i++) {
        u16 mx = ADD(x + 2, i * 7, lvl_w);
        u16 my = ADD(y + 2, (u16)(i * 5 + j), lvl_h);
        s = s * 9 + MAP(mx, my) + WRAP(mx * 32 + my);
        put(i, ADD(mx, lvl_w - 1, lvl_w), (u8)my, MAP(my, mx), (u8)ADD(i, j, 3), 0);
    }
    return s;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        k_out = 7;
        g_j = j;
        fz_res[j * 2 + 0] = f0(j);
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 1] = k_out;
        fz_emp[j * 2 + 1] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

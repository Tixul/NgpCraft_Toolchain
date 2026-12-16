/* Regression 253: indexed base relocated with its +0 alias (const array of structs, two fields of the same element) */
#include "game.h"

unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { u16 w; u16 h; u16 nbt; u16* t1; u16* t2; u8 np1; u16* p1; u8 np2; u16* p2; u8* pi1; u8* pi2; } SOD_IMG;

static const u8 pal0[8] = {10, 11, 12, 13, 14, 15, 16, 17};
static const u8 pal1[8] = {20, 21, 22, 23, 24, 25, 26, 27};
static const u8 pal2[8] = {30, 31, 32, 33, 34, 35, 36, 37};
static const SOD_IMG eImg[3] = {
    {2, 2, 4, 0, 0, 1, 0, 1, 0, (u8*)pal0, (u8*)pal0},
    {3, 2, 6, 0, 0, 1, 0, 1, 0, (u8*)pal1, (u8*)pal1},
    {1, 2, 2, 0, 0, 1, 0, 1, 0, (u8*)pal2, (u8*)pal2},
};
static u8 curEnmy;
static u8 p_enmy, t_enmy;
static unsigned char k_out;

static void SetSprite(u8 n, u16 t, u8 x, u8 y, u8 p, u8 prio)
{
    fz_res[k_out] = ((unsigned long)t << 16) | ((unsigned long)p << 8) | (unsigned long)(n + x + y + prio);
    k_out++;
}

static void f(u8 x, u8 y)
{
    u8 n = 0;
    SetSprite(n++, t_enmy, x, y, p_enmy + eImg[curEnmy].pi1[0], 0x18);
    SetSprite(n++, t_enmy + eImg[curEnmy].w, x, y + 8, p_enmy + eImg[curEnmy].pi1[eImg[curEnmy].w], 0x18);
}

static void fz_run(void)
{
    unsigned char j;
    k_out = 0;
    for (j = 0; j < 4; j++) {
        curEnmy = (u8)(j % 3);
        p_enmy = (u8)(j * 3);
        t_enmy = (u8)(40 + j);
        f((u8)(j + 1), (u8)(2 * j));
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 0] = fz_res[j * 2 + 0];
        fz_emp[j * 2 + 1] = 0;
        fz_res[j * 2 + 1] = fz_res[j * 2 + 1];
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

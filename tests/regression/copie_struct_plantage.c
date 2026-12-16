#include "game.h"
unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned long u32;
typedef struct { u8 x; u8 y; s8 vx; s16 px; u16 t; u32 sc; } OBJ;
static OBJ o[4];
static u32 k_out, acc;
static u8 k;
static void rec(u8 a, u16 b, u8 c) { k_out = k_out * 31UL + a + ((u32)b << 8) + c; }
static u8 deux(u8 v) { return (u8)(v * 2 + 1); }
static const OBJ init[4] = { {10, 0, 3, -150, 0, 0UL}, {50, 3, 1, -50, 1000, 65536UL}, {90, 6, -1, 50, 2000, 131072UL}, {130, 9, -3, 150, 3000, 196608UL} };

static u32 f0(u8 j)
{
    u8 i, n;
    OBJ *p = &o[0];
    for (n = 0; n < 4; n++) {
        o[n] = init[n];
        o[n].x = (u8)(o[n].x + j); o[n].y = (u8)(o[n].y + j); o[n].vx = (s8)(o[n].vx + j);
        o[n].px = (s16)(o[n].px + j); o[n].t = (u16)(o[n].t + 7 * j); o[n].sc = o[n].sc + j;
    }
    k = 0; acc = 0;
    acc = o[0].x + o[1].y * 256UL + (u32)(u8)o[2].vx * 65536UL + o[3].t;
    return acc;
}
static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        k_out = 7;
        fz_res[j * 2 + 0] = f0(j);
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 1] = k_out;
        fz_emp[j * 2 + 1] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

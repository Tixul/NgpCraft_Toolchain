/* les deux instructions discriminantes de la vague « style modèle », isolées */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned long u32;
typedef struct { u8 x; u8 y; s8 vx; s16 px; u16 t; u32 sc; } OBJ;
static OBJ o[4];
static u32 k_out, acc;
static u8 k;
static u8 ra; static u16 rb; static u8 rc;
static void rec(u8 a, u16 b, u8 c) { ra = a; rb = b; rc = c; k_out = k_out * 31UL + a + ((u32)b << 8) + c; }
static u8 deux(u8 v) { return (u8)(v * 2 + 1); }
static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        OBJ *p = &o[j];
        k = (u8)((j + 1) & 3);
        o[k].x = (u8)(130 + j * 40); p->y = (u8)(200 - j); p->px = (s16)(-150 + j * 70); p->x = (u8)(120 + j);
        k_out = 7; acc = 0;
        rec(o[k].x + p->y, (u16)(p->px & 0x7fff), deux(p->x));
        fz_res[j * 4 + 0] = ra; fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = rb; fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = rc; fz_emp[j * 4 + 2] = 0;
        acc += (u32)(s16)(p->px >> 2) & 0xffffUL;
        fz_res[j * 4 + 3] = acc; fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

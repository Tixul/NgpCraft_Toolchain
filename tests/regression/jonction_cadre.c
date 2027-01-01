#include "game.h"
unsigned long fz_res[36];
unsigned long fz_emp[36];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef unsigned long u32;
typedef struct { u8 h; u8 a; u16 c; u32 e; s16 t[3]; } S;
typedef struct { u16 *p; u8 *q; u32 *r; } P;
static u16 g[8]; static u8 b8[8]; static u16 *gp; static u32 *gr; static P gs;
static u16 lis(u16 *p, u16 n) { u16 r = 0; do { r = (u16)(r * 3u + *p); } while (--n); return r; }
static void pose(u16 **a, u32 **b, u16 *x, u32 *y) { *a = x; *b = y; }
static u32 f5(u8 j)
{
    u8 v0 = (u8)((u8)j * 42u + 0u);
    S v3;
    u32 v4 = (u32)((u32)j * 11u + 4u);
    u32 v5 = (u32)((u32)j * 25u + 5u);
    u8 *p0;
    u32 *p4;
    u32 *p5;
    u16 x1 = (u16)((u16)j * 70u);
    u16 x2 = (u16)((u16)j * 8u);
    u16 x3 = (u16)((u16)j * 96u);
    v3.h = j; v3.a = 3; v3.c = g[j]; v3.e = (u32)j * 70001ul; v3.t[0] = j; v3.t[1] = 5; v3.t[2] = -3;
    p0 = &v0;
    p4 = &v4;
    p5 = (j & 2) ? &v5 : &v4;
        *p0 = (u8)((u8)*p4 + (u8)x1);
    return (u32)*p5 * 13ul + (u32)x2 + (u32)x3;
}
static void fz_run(void)
{
    unsigned char j, k; u32 h;
    for (k = 0; k < 8; k++) { g[k] = (u16)(k * 2711 + 5); b8[k] = (u8)(k * 37); }
    for (j = 0; j < 6; j++) {
        fz_res[j * 6 + 5] = f5(j);
        h = 0; for (k = 0; k < 8; k++) h = (h << 5) + (h >> 27) + g[k];
        fz_emp[j * 6 + 5] = h;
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

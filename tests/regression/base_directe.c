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
static u32 f3(u8 j)
{
    u16 v0 = (u16)((u16)j * 34u + 0u);
    u16 v1[4];
    s16 v3[4];
    S v4;
    u8 v5 = (u8)((u8)j * 21u + 5u);
    u32 v6[4];
    u32 v7 = (u32)((u32)j * 11u + 7u);
    u16 *p0;
    u16 *p1;
    s16 *p3;
    u8 *p4;
    u32 *p6;
    u32 *p7;
    u16 x0 = (u16)((u16)j * 19u);
    u16 x1 = (u16)((u16)j * 38u);
    u16 *q = &g[j & 3]; u8 n; u16 s = 1;
    for (n = 0; n < 4; n++) v3[n] = (s16)((s16)n * 51u + (s16)j);
    v4.h = j; v4.a = 4; v4.c = g[j]; v4.e = (u32)j * 70001ul; v4.t[0] = j; v4.t[1] = 5; v4.t[2] = -3;
    for (n = 0; n < 4; n++) v6[n] = (u32)((u32)n * 42u + (u32)j);
    p0 = &v0;
    p1 = v1 + (j & 3);
    p3 = &v3[3];
    p4 = (j & 1) ? &v4.h : &v5;
    p6 = v6 + (j & 3);
    p7 = &v7;
        s += lis(p0, 1);
        x1 = (u16)(x1 + (u16)*p0);
        *p1 = (u16)((u16)*p6 + (u16)n);
        *p7 = (u32)((u32)*p3 + (u32)n);
        if (*p4 > (u8)n) s ^= (u16)*p3; else s += 62;
    return (u32)*p0 * 3ul + (u32)*p1 * 5ul + (u32)*p3 * 9ul + (u32)*p4 * 11ul + (u32)*p6 * 15ul + (u32)*p7 * 17ul + (u32)x0 + (u32)s;
}
static void fz_run(void)
{
    unsigned char j, k; u32 h;
    for (k = 0; k < 8; k++) { g[k] = (u16)(k * 2711 + 5); b8[k] = (u8)(k * 37); }
    for (j = 0; j < 6; j++) {
        fz_res[j * 6 + 3] = f3(j);
        h = 0; for (k = 0; k < 8; k++) h = (h << 5) + (h >> 27) + g[k];
        fz_emp[j * 6 + 3] = h;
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

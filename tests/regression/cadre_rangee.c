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
static u32 f4(u8 j)
{
    u16 v0[4];
    S v3;
    u16 v6[4];
    u16 *p0;
    u32 *p3;
    u16 *p6;
    u16 *q = &g[j & 3]; u8 n; u16 s = 1;
    for (n = 0; n < 4; n++) v0[n] = (u16)((u16)n * 14u + (u16)j);
    v3.h = j; v3.a = 3; v3.c = g[j]; v3.e = (u32)j * 70001ul; v3.t[0] = j; v3.t[1] = 5; v3.t[2] = -3;
    for (n = 0; n < 4; n++) v6[n] = (u16)((u16)n * 23u + (u16)j);
    p0 = v0 + (j & 3);
    p3 = &v3.e;
    p6 = (j & 1) ? v6 + (j & 3) : v0 + (j & 3);
        s += (u16)((u16)*p3 ^ (u16)(s * 3u));
        if (*p0 > (u16)n) s ^= (u16)*p6; else s += 72;
    return (u32)s;
}
static void fz_run(void)
{
    unsigned char j, k; u32 h;
    for (k = 0; k < 8; k++) { g[k] = (u16)(k * 2711 + 5); b8[k] = (u8)(k * 37); }
    for (j = 0; j < 6; j++) {
        fz_res[j * 6 + 4] = f4(j);
        h = 0; for (k = 0; k < 8; k++) h = (h << 5) + (h >> 27) + g[k];
        fz_emp[j * 6 + 4] = h;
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

#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct { u8 ch; u8 actif; const u8 *src; volatile u8 *dst; u16 n; u8 vec; } Flux;
typedef struct { u8 plan; u8 actif; const u8 *tx; const u8 *ty; Flux fx; Flux fy; } Raster;
static u8 g_rx1, g_rx2, g_ry1, g_ry2;
static u8 g_tx[4], g_ty[4];
static Raster g_r;
static unsigned long g_h;

static volatile u8 *reg_x_de(u8 plan) { if (plan == 1) return (volatile u8 *)&g_rx2; return (volatile u8 *)&g_rx1; }
static volatile u8 *reg_y_de(u8 plan) { if (plan == 1) return (volatile u8 *)&g_ry2; return (volatile u8 *)&g_ry1; }

static void debute(Flux *f, u8 ch, volatile u8 *dst, const u8 *src, u16 n, u8 vec)
{
    u8 i;
    if (!f) return;
    f->ch = ch; f->actif = 0; f->src = src; f->dst = dst; f->n = n; f->vec = vec;
    for (i = 0; i < 3; i++) g_h = g_h * 5 + ch + vec + n;
    if (dst == &g_rx1) g_h += 1; else if (dst == &g_rx2) g_h += 2;
    else if (dst == &g_ry1) g_h += 3; else if (dst == &g_ry2) g_h += 4;
    if (src == g_tx) g_h += 8; else if (src == g_ty) g_h += 16;
    if (f == &g_r.fx) g_h += 32; else if (f == &g_r.fy) g_h += 64;
}

static void commence(Raster *r, u8 plan, u8 chx, const u8 *tx, u8 chy, const u8 *ty)
{
    volatile u8 *rx;
    volatile u8 *ry;
    if (!r) return;
    r->plan = plan;
    r->actif = 0;
    r->tx = tx;
    r->ty = ty;
    rx = reg_x_de(plan);
    ry = reg_y_de(plan);
    if (tx) debute(&r->fx, chx, rx, tx, 152, 0x10);
    else if (ty) debute(&r->fx, chx, ry, ty, 152, 0x10);
    else debute(&r->fx, chx, rx, (const u8 *)0, 0, 0);
    if (tx && ty) debute(&r->fy, chy, ry, ty, 152, 0x11);
    else debute(&r->fy, chy, ry, (const u8 *)0, 0, 0);
}

static void fz_run(void)
{
    u8 j;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++) {
        g_h = j;
        commence(&g_r, 0, 0, (j & 1) ? g_tx : (const u8 *)0, 1, (j & 2) ? g_ty : (const u8 *)0);
        fz_res[j * 2 + 0] = g_h;
        commence(&g_r, 1, 2, (j & 1) ? g_tx : (const u8 *)0, 3, (j & 2) ? g_ty : (const u8 *)0);
        fz_res[j * 2 + 1] = g_h;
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

#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
static const u16 hv_z0[5][10] = {{0,100,200,300,400,500,600,700,800,900},{0,110,220,330,440,550,660,770,880,990}};
static const u16 hv_z2[5][10] = {{0,50,150,250,350,450,550,650,750,850},{0,60,160,260,360,460,560,660,760,860}};
static const u16 hv_l0[10] = {90,90,90,90,90,90,90,90,90,90};
static const u16 hv_l2[10] = {40,40,40,40,40,40,40,40,40,40};
static const u8 t0[1200], t1[1200];
static const u8 * const hv_jum[2][5] = {{t0, t0 + 7, t0, t0, t0}, {t1, t1 + 9, t1, t1, t1}};
static u16 pending;
static u8 present;
static const u8 *cur[4];
static u8 jum(u8 k, u8 de, u8 vers)
{
    u8 i, v = (u8)(k << 1), n = k ? 10u : 10u;
    const u16 *z = k ? hv_z2[de] : hv_z0[de], *l = k ? hv_l2 : hv_l0;
    u16 o;
    if (de == vers || pending != 65535u || !(present & (u8)(1u << v))) return de;
    o = (u16)(cur[v] - hv_jum[k][de]);
    for (i = 0; i < n; i++) {
        if (o < z[i]) return de;
        if ((u16)(o - z[i]) > l[i]) continue;
        z = k ? hv_z2[vers] : hv_z0[vers];
        cur[v] = hv_jum[k][vers] + z[i] + (u16)(o - (k ? hv_z2[de] : hv_z0[de])[i]);
        return vers;
    }
    return de;
}
static void fz_run(void)
{
    u8 j, k;
    pending = 65535u; present = 0xff;
    for (j = 0; j < 4; j++) {
        k = (u8)(j & 1);
        cur[k << 1] = hv_jum[k][0] + 30u + j * 70u;
        fz_res[j * 8 + 0] = jum(k, 0, 1);
        fz_res[j * 8 + 1] = (u32)(cur[k << 1] - (k ? t1 : t0));
        fz_res[j * 8 + 2] = 0; fz_res[j * 8 + 3] = 0;
        fz_res[j * 8 + 4] = 0; fz_res[j * 8 + 5] = 0; fz_res[j * 8 + 6] = 0; fz_res[j * 8 + 7] = 0;
        for (k = 0; k < 8; k++) fz_emp[j * 8 + k] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

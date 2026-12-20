#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned long u32; typedef unsigned short u16; typedef unsigned char u8;
typedef signed short s16; typedef signed char s8;
typedef struct { u8 pad[0x30]; u8 v[6]; s16 ox[6]; s16 oy[6]; u8 n; u8 big[200]; s16 w[100]; } Ram_q;
static u8 arene_ram[sizeof(Ram_q) + 4];
#define R_ ((Ram_q *)arene_ram)
static volatile u8 cpt;
static void g(void) { cpt++; }
static u8 h8(u8 x) { return (u8)(x * 3u + cpt); }
static void plumes(s16 d)
{
    u8 i;
    for (i = 0; i < 6u; i++) {
        if (!(R_->v[i] & 1u)) { g(); continue; }
        R_->ox[i] = (s16)(R_->ox[i] + d);
        R_->oy[i] = (s16)(R_->oy[i] - (s16)i * 7);
        if ((R_->oy[i] >> 2) > 40) R_->v[i] &= (u8)~1u;
        g();
        R_->n += (u8)R_->ox[i];
    }
}
static u32 somme(Ram_q *p, u8 k)
{
    u32 s = 0;
    u8 i;
    for (i = 0; i < k; i++) {
        s += p->big[i] + (u32)(u16)p->w[i >> 1];
        if (p->big[i + 1] == 0) s ^= 0x55u;
        g();
    }
    return s;
}
static void fz_run(void)
{
    u8 j, k;
    for (j = 0; j < 6; j++) {
        R_->v[j] = (u8)(j * 5u + 1u);
        R_->ox[j] = (s16)((s16)j * 100 - 250);
        R_->oy[j] = (s16)((s16)j * 33);
    }
    for (j = 0; j < 200; j++) R_->big[j] = h8(j);
    for (j = 0; j < 100; j++) R_->w[j] = (s16)((s16)j * 301 - 7000);
    R_->n = 0;
    for (j = 0; j < 4; j++) {
        plumes((s16)(-16 + j * 9));
        fz_res[j * 8 + 0] = (u32)(u16)R_->ox[j] | ((u32)(u16)R_->oy[j + 1] << 16);
        fz_res[j * 8 + 1] = R_->v[0] | ((u32)R_->v[3] << 8) | ((u32)R_->v[5] << 16) | ((u32)R_->n << 24);
        fz_res[j * 8 + 2] = somme(R_, (u8)(60 + j * 40));
        fz_res[j * 8 + 3] = cpt;
        for (k = 4; k < 8; k++) fz_res[j * 8 + k] = R_->big[j * 50 + k] + ((u32)(u16)R_->w[j * 20 + k] << 8);
        for (k = 0; k < 8; k++) fz_emp[j * 8 + k] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

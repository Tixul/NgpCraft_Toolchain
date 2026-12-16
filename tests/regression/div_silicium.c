#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned long u32; typedef unsigned short u16; typedef unsigned char u8;
static volatile u32 vp[4];
static volatile u16 vd[4];
static u16 quotient(u32 p, u16 d) { return (u16)(p / (u32)d); }
static u16 modulo(u32 p, u16 d) { return (u16)(p % d); }
static void fz_run(void)
{
    u8 j, k;
    vp[0] = 0x12345678ul; vd[0] = 2;
    vp[1] = 0xFFFFFFFFul; vd[1] = 3;
    vp[2] = 0x80000000ul; vd[2] = 0x1234;
    vp[3] = 0x00ABCDEFul; vd[3] = 0x10;
    for (j = 0; j < 4; j++) {
        fz_res[j * 8 + 0] = quotient(vp[j], vd[j]);
        fz_res[j * 8 + 1] = modulo(vp[j], vd[j]);
        for (k = 2; k < 8; k++) fz_res[j * 8 + k] = 0;
        for (k = 0; k < 8; k++) fz_emp[j * 8 + k] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

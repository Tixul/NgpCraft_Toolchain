#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned long u32; typedef unsigned short u16; typedef unsigned char u8;
static volatile long vl[4];
static volatile u32 vu[4];
static long sdiv7(long v) { v /= -7; return v; }
static long smod7(long v) { long w = v + 1; w %= 7; return w; }
static u32 udiv10(u32 v) { v /= 10u; return v; }
static u32 umod1000(u32 v) { u32 w = v + 1; w %= 1000; return w; }
static void fz_run(void)
{
    u8 j, k;
    for (j = 0; j < 4; j++) {
        vl[j] = (long)0x12345678L * (j & 1 ? -1 : 1) + (long)j * 0x10001L;
        vu[j] = 0xFEDCBA98ul - (u32)j * 0x01010101ul;
        fz_res[j * 8 + 0] = (u32)sdiv7(vl[j]);
        fz_res[j * 8 + 1] = (u32)smod7(vl[j]);
        fz_res[j * 8 + 2] = udiv10(vu[j]);
        fz_res[j * 8 + 3] = umod1000(vu[j]);
        fz_res[j * 8 + 4] = (u32)sdiv7(-100000L - j);
        for (k = 5; k < 8; k++) fz_res[j * 8 + k] = 0;
        for (k = 0; k < 8; k++) fz_emp[j * 8 + k] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

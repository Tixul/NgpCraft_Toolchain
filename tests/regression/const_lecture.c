#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned long u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed long s32;
#define L (*(volatile u32 *)0x5E04)
#define L2 (*(volatile u32 *)0x5E0C)
#define SL (*(volatile s32 *)0x5E14)
#define B (*(volatile u8 *)0x5E1C)
typedef struct { u32 a; u16 b; } D;
#define SD (*(D *)0x5E20)
static u32 gx; static u8 gz; static volatile u8 vj;
static void fz_run(void)
{
    u8 j, k;
    u32 t;
    for (j = 0; j < 4; j++) {
        vj = j;   /* relu depuis une volatile : thc2 réduisait `0x89ABCDEF + j` en induction 16 bits (FAUX chez lui) */
        gx = 0x00012345ul + ((u32)vj << 17); gz = (u8)(0x31 + vj);
        L = 0x89ABCDEFul + vj; L2 = 0x13579BDFul ^ ((u32)vj << 20); SL = -0x123456l - vj; B = (u8)(0x80 | vj);
        SD.a = 0x00FFFF00ul + ((u32)vj << 24); SD.b = (u16)(0x9000 + vj);
        fz_res[j * 8 + 0] = gx - L;
        fz_res[j * 8 + 1] = (L >> 4) + (L << 2);
        fz_res[j * 8 + 2] = 0x10000ul - L;
        t = L2;
        fz_res[j * 8 + 3] = (L ^ t) + (u32)(SL >> 3);
        fz_res[j * 8 + 4] = (L & 0xFF00FF00ul) | (L2 & 15);
        fz_res[j * 8 + 5] = (L + gx) ^ (L / 16);
        fz_res[j * 8 + 6] = (L | gx) - (L << 1);
        fz_res[j * 8 + 7] = (u8)(B + gz) + (SD.a - SD.b) + (SD.a + gx);
        for (k = 0; k < 8; k++) fz_emp[j * 8 + k] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16; typedef long s32; typedef unsigned long u32;
typedef struct { u8 a; u8 pad1[126]; u8 b; u8 pad2[200]; u16 c; u8 pad3[300]; u32 d; } GROS;
static GROS g[2]; static GROS *gp; static u8 big[1200]; static u8 *pm;
static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        pm = &big[600]; pm[-128] = (u8)(j + 7); pm[-129] = (u8)(j + 9); pm[127] = (u8)(j + 11); pm[128] = (u8)(j + 13); fz_res[j * 4 + 2] = (unsigned long)((u32)big[472] + ((u32)big[471] << 8) + ((u32)big[727] << 16) + ((u32)big[728] << 24)); fz_emp[j * 4 + 2] = 0;
        pm = &big[600]; *(u16 *)(pm - 300) = (u16)(0xBEEF + j); *(u16 *)(pm + 500) = (u16)(0xCAFE + j); fz_res[j * 4 + 3] = (unsigned long)((u32)big[300] + ((u32)big[301] << 8) + ((u32)big[1100] << 16) + ((u32)big[1101] << 24)); fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

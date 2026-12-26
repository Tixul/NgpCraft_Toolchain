#include "game.h"
unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
static u32 E[4]; static u32 G[4]; static u16 U[4]; static u8 C[4]; static s8 S[4]; static u32 R;
enum { LARGE = 152 };
static u8 f1(s8 d, s16 x) { __asm("nop"); return x < (s16)152 + d; }
static u8 f2(s8 d, s16 x) { __asm("nop"); return x < (s16)(8u + 144u) + d; }
static u8 f3(s8 d, s16 x) { __asm("nop"); return x < d + (s16)LARGE; }
static s16 f4(s8 d) { __asm("nop"); return (s16)200 - d; }
void ngc_game_init(void)
{
    u8 j; u8 k;
    fz_fait = 0;
    for (j = 0; j < 12; j++) {
        for (k = 0; k < 4; k++) { E[k] = 0x12345678ul * (u32)(j + 1) + (u32)k * 0x01010101ul; U[k] = (u16)((u16)(j + 3) * 5077 + (u16)k * 911); C[k] = (u8)(j * 21 + k); S[k] = (s8)(j * 21 + k); R = 0x00010001ul; }
        fz_res[j * 4 + 0] = (u32)f1((s8)((s8)j - 6), 150);
        fz_res[j * 4 + 1] = (u32)f2((s8)((s8)j - 6), 150);
        fz_res[j * 4 + 2] = (u32)f3((s8)((s8)j - 6), 150);
        fz_res[j * 4 + 3] = (u32)f4((s8)((s8)j - 6));
        fz_emp[j * 4 + 0] = 0;
        fz_emp[j * 4 + 1] = 0;
        fz_emp[j * 4 + 2] = 0;
        fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}

#include "game.h"
unsigned long fz_res[36];
unsigned long fz_emp[36];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
static u32 E[4]; static u32 G[4]; static u16 U[4]; static u8 C[4]; static s8 S[4]; static u32 R;
static u32 f1(void) { u8 k; u32 r[4]; __asm("nop"); for (k = 0; k < 4; k++) r[k] = E[k]; r[1] = E[0]; return r[1] ^ (r[2] << 7) ^ (r[0] << 3); }
static u32 f2(void) { u8 k; u32 r[4]; __asm("nop"); for (k = 0; k < 4; k++) r[k] = E[k]; return r[1] ^ (r[2] >> 7) ^ (r[3] >> 3); }
static u16 f3(void) { u8 k; s8 r[4]; __asm("nop"); for (k = 0; k < 4; k++) r[k] = S[k]; return (u16)((s16)r[1] << 3); }
void ngc_game_init(void)
{
    u8 j; u8 k;
    fz_fait = 0;
    for (j = 0; j < 12; j++) {
        for (k = 0; k < 4; k++) { E[k] = 0x12345678ul * (u32)(j + 1) + (u32)k * 0x01010101ul; U[k] = (u16)((u16)(j + 3) * 5077 + (u16)k * 911); C[k] = (u8)(j * 21 + k); S[k] = (s8)(j * 21 + k); R = 0x00010001ul; }
        fz_res[j * 3 + 0] = (u32)f1();
        fz_res[j * 3 + 1] = (u32)f2();
        fz_res[j * 3 + 2] = (u32)f3();
        fz_emp[j * 3 + 0] = 0;
        fz_emp[j * 3 + 1] = 0;
        fz_emp[j * 3 + 2] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}

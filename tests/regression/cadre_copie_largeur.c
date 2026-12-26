#include "game.h"
unsigned long fz_res[48];
unsigned long fz_emp[48];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
static u32 E[4]; static u32 G[4]; static u16 U[4]; static u8 C[4]; static s8 S[4]; static u32 R;
static u32 f1(void) { u8 k; s32 x[3]; __asm("nop"); for (k = 0; k < 3; k++) x[k] = E[k]; G[2] = x[1]; return G[2]; }
static u32 f2(u8 a) { u8 k; s32 x[3]; s32 r[4]; __asm("nop"); for (k = 0; k < 4; k++) r[k] = 1515870810ul; for (k = 0; k < 3; k++) x[k] = E[k]; r[a & 3] = x[1]; return r[a & 3] ^ r[2]; }
static u32 f3(u8 a) { u8 k; u8 x[3]; s16 r[4]; __asm("nop"); for (k = 0; k < 4; k++) r[k] = 0x5a5a; for (k = 0; k < 3; k++) x[k] = C[k]; r[a & 3] = x[1]; return r[a & 3] ^ r[2]; }
static u32 f4(u32 b) { u8 k; s16 r[4]; __asm("nop"); for (k = 0; k < 4; k++) r[k] = 0x5a5a; r[1] = (s16)b; return (u16)r[0] ^ ((u32)(u16)r[1] << 1) ^ ((u32)(u16)r[2] << 3); }
void ngc_game_init(void)
{
    u8 j; u8 k;
    fz_fait = 0;
    for (j = 0; j < 12; j++) {
        for (k = 0; k < 4; k++) { E[k] = 0x12345678ul * (u32)(j + 1) + (u32)k * 0x01010101ul; U[k] = (u16)((u16)(j + 3) * 5077 + (u16)k * 911); C[k] = (u8)(j * 21 + k); S[k] = (s8)(j * 21 + k); R = 0x00010001ul; }
        fz_res[j * 4 + 0] = (u32)f1();
        fz_res[j * 4 + 1] = (u32)f2(j);
        fz_res[j * 4 + 2] = (u32)f3(j);
        fz_res[j * 4 + 3] = (u32)f4(E[1]);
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

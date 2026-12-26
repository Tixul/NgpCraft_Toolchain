#include "game.h"
unsigned long fz_res[72];
unsigned long fz_emp[72];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
static u32 E[4]; static u32 G[4]; static u16 U[4]; static u8 C[4]; static s8 S[4]; static u32 R;
static u32 somme(u32 *p) { __asm("nop"); return p[0] ^ (p[1] << 1) ^ (p[2] << 2); }
static u32 salir(void) { u32 r[5]; u8 k; __asm("nop"); for (k = 0; k < 5; k++) r[k] = 0xA5A5A5A5ul; return somme(r); }
static u32 f1(u8 a) { u32 r[5]; __asm("nop"); r[0] = U[1]; r[1] = a; r[2] = C[2]; return somme(r); }
static u32 f2(s8 s) { u32 r[5]; __asm("nop"); r[0] = 1; r[1] = s; r[2] = U[2]; return somme(r); }
static u32 f3(u8 a) { u16 r[6]; __asm("nop"); r[0] = a; r[1] = C[1]; r[2] = a; r[3] = C[2]; r[4] = C[3]; r[5] = a; return somme((u32 *)r); }
void ngc_game_init(void)
{
    u8 j; u8 k;
    fz_fait = 0;
    for (j = 0; j < 12; j++) {
        for (k = 0; k < 4; k++) { E[k] = 0x12345678ul * (u32)(j + 1) + (u32)k * 0x01010101ul; U[k] = (u16)((u16)(j + 3) * 5077 + (u16)k * 911); C[k] = (u8)(j * 21 + k); S[k] = (s8)(j * 21 + k); R = 0x00010001ul; }
        fz_res[j * 6 + 0] = (u32)salir();
        fz_res[j * 6 + 1] = (u32)f1(C[1]);
        fz_res[j * 6 + 2] = (u32)salir();
        fz_res[j * 6 + 3] = (u32)f2(S[1]);
        fz_res[j * 6 + 4] = (u32)salir();
        fz_res[j * 6 + 5] = (u32)f3(C[1]);
        fz_emp[j * 6 + 0] = 0;
        fz_emp[j * 6 + 1] = 0;
        fz_emp[j * 6 + 2] = 0;
        fz_emp[j * 6 + 3] = 0;
        fz_emp[j * 6 + 4] = 0;
        fz_emp[j * 6 + 5] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}

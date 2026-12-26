#include "game.h"
unsigned long fz_res[120];
unsigned long fz_emp[120];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32; typedef signed char s8; typedef short s16; typedef long s32;
typedef struct { u8 a; s8 b; u16 c; s16 d; u32 e; s32 f; } ST;
static u32 E[4]; static u32 R;
static u32 f0(void) { ST s; s.a = (u8)E[0]; s.b = (s8)E[1]; s.c = (u16)E[2]; s.d = (s16)E[3]; s.e = E[1]; s.f = (s32)E[2]; R = s.a + s.e; return R; }
static u32 f1(void) { ST s; s.a = (u8)E[0]; s.b = (s8)E[1]; s.c = (u16)E[2]; s.d = (s16)E[3]; s.e = E[1]; s.f = (s32)E[2]; R = s.a + s.f; return R; }
static u32 f2(void) { ST s; s.a = (u8)E[0]; s.b = (s8)E[1]; s.c = (u16)E[2]; s.d = (s16)E[3]; s.e = E[1]; s.f = (s32)E[2]; R = s.b + s.e; return R; }
static u32 f3(void) { ST s; s.a = (u8)E[0]; s.b = (s8)E[1]; s.c = (u16)E[2]; s.d = (s16)E[3]; s.e = E[1]; s.f = (s32)E[2]; R = s.b + s.f; return R; }
static u32 f4(void) { ST s; s.a = (u8)E[0]; s.b = (s8)E[1]; s.c = (u16)E[2]; s.d = (s16)E[3]; s.e = E[1]; s.f = (s32)E[2]; R = s.c + s.e; return R; }
static u32 f5(void) { ST s; s.a = (u8)E[0]; s.b = (s8)E[1]; s.c = (u16)E[2]; s.d = (s16)E[3]; s.e = E[1]; s.f = (s32)E[2]; R = s.c + s.f; return R; }
static u32 f6(void) { ST s; s.a = (u8)E[0]; s.b = (s8)E[1]; s.c = (u16)E[2]; s.d = (s16)E[3]; s.e = E[1]; s.f = (s32)E[2]; R = s.d + s.e; return R; }
static u32 f7(void) { ST s; s.a = (u8)E[0]; s.b = (s8)E[1]; s.c = (u16)E[2]; s.d = (s16)E[3]; s.e = E[1]; s.f = (s32)E[2]; R = s.d + s.f; return R; }
static u32 f8(void) { ST s; u32 v; s.a = (u8)E[0]; s.b = (s8)E[1]; s.c = (u16)E[2]; s.d = (s16)E[3]; s.e = E[1]; s.f = (s32)E[2]; v = s.a + s.e; v ^= s.d; v += s.b; return v; }
static u32 f9(void) { ST s; s.a = (u8)E[0]; s.b = (s8)E[1]; s.c = (u16)E[2]; s.d = (s16)E[3]; s.e = E[1]; s.f = (s32)E[2]; R = 7; R += s.b - s.e; return R; }
void ngc_game_init(void)
{
    u8 j; u8 k;
    fz_fait = 0;
    for (j = 0; j < 12; j++) {
        for (k = 0; k < 4; k++) E[k] = 0x12345679ul * (u32)(j + 1) + (u32)k * 0x35010181ul;
        fz_res[j * 10 + 0] = f0();
        fz_emp[j * 10 + 0] = R;
        fz_res[j * 10 + 1] = f1();
        fz_emp[j * 10 + 1] = R;
        fz_res[j * 10 + 2] = f2();
        fz_emp[j * 10 + 2] = R;
        fz_res[j * 10 + 3] = f3();
        fz_emp[j * 10 + 3] = R;
        fz_res[j * 10 + 4] = f4();
        fz_emp[j * 10 + 4] = R;
        fz_res[j * 10 + 5] = f5();
        fz_emp[j * 10 + 5] = R;
        fz_res[j * 10 + 6] = f6();
        fz_emp[j * 10 + 6] = R;
        fz_res[j * 10 + 7] = f7();
        fz_emp[j * 10 + 7] = R;
        fz_res[j * 10 + 8] = f8();
        fz_emp[j * 10 + 8] = R;
        fz_res[j * 10 + 9] = f9();
        fz_emp[j * 10 + 9] = R;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}

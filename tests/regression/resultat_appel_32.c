#include "game.h"
unsigned long fz_res[192];
unsigned long fz_emp[192];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned long u32; typedef long s32;
static u32 st;
static u8 eu8(u8 n) { st = st * 5 + n; return (u8)((((u32)n * 0x01030507) ^ 0x8A5C96C3) + (st & 3)); }
static s8 es8(u8 n) { st = st * 5 + n; return (s8)((((u32)n * 0x01030507) ^ 0x8A5C96C3) + (st & 3)); }
static u16 eu16(u8 n) { st = st * 5 + n; return (u16)((((u32)n * 0x01030507) ^ 0x8A5C96C3) + (st & 3)); }
static s16 es16(u8 n) { st = st * 5 + n; return (s16)((((u32)n * 0x01030507) ^ 0x8A5C96C3) + (st & 3)); }
static u32 eu32(u8 n) { st = st * 5 + n; return (u32)((((u32)n * 0x01030507) ^ 0x8A5C96C3) + (st & 3)); }
static s32 es32(u8 n) { st = st * 5 + n; return (s32)((((u32)n * 0x01030507) ^ 0x8A5C96C3) + (st & 3)); }
static u8 gu8;
static s8 gs8;
static u16 gu16;
static s16 gs16;
static u32 gu32;
static s32 gs32;
static u32 f0(u8 j, u8 k, s32 ps32)
{
    u32 r; u8 i; r = j;
    for (i = 0; i < 2; i++) r += (u32)(ps32 ^ (eu32(j))) ^ i;
    return r;
}
static u32 f1(u8 j, u8 k, s32 ps32)
{
    return eu32(j) ^ gs32;
}
static u32 f2(u8 j, u8 k, s32 ps32)
{
    return gs32 ^ (eu32(j));
}
static u32 f3(u8 j, u8 k, s32 ps32)
{
    u32 r; u8 i; r = j;
    for (i = 0; i < 2; i++) r += (u32)(eu32(j) & (es32(k))) ^ i;
    return r;
}
static u32 f4(u8 j, u8 k, s32 ps32)
{
    return eu32(j) & ps32;
}
static u32 f5(u8 j, u8 k, s32 ps32)
{
    return ps32 & (eu32(j));
}
static u32 f6(u8 j, u8 k, s32 ps32)
{
    u32 r; u8 i; r = j;
    for (i = 0; i < 2; i++) r += (u32)(eu32(j) & gs32) ^ i;
    return r;
}
static u32 f7(u8 j, u8 k, s32 ps32)
{
    return gs32 & (eu32(j));
}
static u32 f8(u8 j, u8 k, s32 ps32)
{
    return eu32(j) * (es32(k));
}
static u32 f9(u8 j, u8 k, s32 ps32)
{
    u32 r; u8 i; r = j;
    for (i = 0; i < 2; i++) r += (u32)(eu32(j) * ps32) ^ i;
    return r;
}
static u32 f10(u8 j, u8 k, s32 ps32)
{
    return ps32 * (eu32(j));
}
static u32 f11(u8 j, u8 k, s32 ps32)
{
    return eu32(j) * gs32;
}
static u32 f12(u8 j, u8 k, s32 ps32)
{
    u32 r; u8 i; r = j;
    for (i = 0; i < 2; i++) r += (u32)(gs32 * (eu32(j))) ^ i;
    return r;
}
static u32 f13(u8 j, u8 k, s32 ps32)
{
    return eu32(j) / (1 | es32(k));
}
static u32 f14(u8 j, u8 k, s32 ps32)
{
    return eu32(j) / (1 | ps32);
}
static u32 f15(u8 j, u8 k, s32 ps32)
{
    u32 r; u8 i; r = j;
    for (i = 0; i < 2; i++) r += (u32)(ps32 / (1 | eu32(j))) ^ i;
    return r;
}
static u32 f16(u8 j, u8 k, s32 ps32)
{
    return eu32(j) / (1 | gs32);
}
static u32 f17(u8 j, u8 k, s32 ps32)
{
    return gs32 / (1 | eu32(j));
}
static u32 f18(u8 j, u8 k, s32 ps32)
{
    u32 r; u8 i; r = j;
    for (i = 0; i < 2; i++) r += (u32)(eu32(j) < (es32(k))) ^ i;
    return r;
}
static u32 f19(u8 j, u8 k, s32 ps32)
{
    return eu32(j) < ps32;
}
static u32 f20(u8 j, u8 k, s32 ps32)
{
    return ps32 < (eu32(j));
}
static u32 f21(u8 j, u8 k, s32 ps32)
{
    u32 r; u8 i; r = j;
    for (i = 0; i < 2; i++) r += (u32)(eu32(j) < gs32) ^ i;
    return r;
}
static u32 f22(u8 j, u8 k, s32 ps32)
{
    return gs32 < (eu32(j));
}
static u32 f23(u8 j, u8 k, s32 ps32)
{
    return eu32(j) == (es32(k));
}
static void fz_run(void)
{
    u8 j;
    for (j = 0; j < 8; j++) {
        gu8 = (u8)((u32)j * 0x0E1D2C3B + 77);
        gs8 = (s8)((u32)j * 0x0E1D2C3B + 77);
        gu16 = (u16)((u32)j * 0x0E1D2C3B + 77);
        gs16 = (s16)((u32)j * 0x0E1D2C3B + 77);
        gu32 = (u32)((u32)j * 0x0E1D2C3B + 77);
        gs32 = (s32)((u32)j * 0x0E1D2C3B + 77);
        fz_res[j * 24 + 0] = f0((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 0] = st;
        fz_res[j * 24 + 1] = f1((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 1] = st;
        fz_res[j * 24 + 2] = f2((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 2] = st;
        fz_res[j * 24 + 3] = f3((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 3] = st;
        fz_res[j * 24 + 4] = f4((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 4] = st;
        fz_res[j * 24 + 5] = f5((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 5] = st;
        fz_res[j * 24 + 6] = f6((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 6] = st;
        fz_res[j * 24 + 7] = f7((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 7] = st;
        fz_res[j * 24 + 8] = f8((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 8] = st;
        fz_res[j * 24 + 9] = f9((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 9] = st;
        fz_res[j * 24 + 10] = f10((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 10] = st;
        fz_res[j * 24 + 11] = f11((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 11] = st;
        fz_res[j * 24 + 12] = f12((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 12] = st;
        fz_res[j * 24 + 13] = f13((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 13] = st;
        fz_res[j * 24 + 14] = f14((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 14] = st;
        fz_res[j * 24 + 15] = f15((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 15] = st;
        fz_res[j * 24 + 16] = f16((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 16] = st;
        fz_res[j * 24 + 17] = f17((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 17] = st;
        fz_res[j * 24 + 18] = f18((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 18] = st;
        fz_res[j * 24 + 19] = f19((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 19] = st;
        fz_res[j * 24 + 20] = f20((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 20] = st;
        fz_res[j * 24 + 21] = f21((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 21] = st;
        fz_res[j * 24 + 22] = f22((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 22] = st;
        fz_res[j * 24 + 23] = f23((u8)(j * 37), (u8)(j * 91 + 3), (s32)((u32)j * 0x2B4D6F81 + 11));
        fz_emp[j * 24 + 23] = st;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void)
{
    fz_fait = 0;
    st = 1;
    fz_run();
}
void ngc_game_tick(void)
{
}

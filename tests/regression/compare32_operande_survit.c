#include "game.h"
unsigned long fz_res[192];
unsigned long fz_emp[192];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned long u32; typedef long s32;
static void sale(void)
{
    __asm(" ld XWA,0xA5C3B7F1");
    __asm(" push XWA");
    __asm(" ld XBC,0x5AF19DE3");
    __asm(" push XBC");
    __asm(" ld XDE,0xC37BA5D7");
    __asm(" ld XHL,0x96E7FBAD");
    __asm(" pop XBC");
    __asm(" pop XWA");
}
static u8 g8[8]; static u16 g16[8]; static u32 hh;
static void pix(u8 a, u8 b, u16 c)
{
    hh = ((hh << 5) ^ (hh >> 27)) + a + ((u16)b << 8) + c;
}
/* 0:u8/mul/imm/u8/2 ; 1:u8/mul/imm/u16/2 ; 2:u8/mul/imm/s16/2 ; 3:u8/mul/imm/u32/2 ; 4:u8/mul/imm3/u8/2 ; 5:u8/mul/imm3/u16/2 ; 6:u8/mul/imm3/s16/2 ; 7:u8/mul/imm3/u32/2 ; 8:u8/mul/oct/u8/2 ; 9:u8/mul/oct/u16/2 ; 10:u8/mul/oct/s16/2 ; 11:u8/mul/oct/u32/2 ; 12:u8/mul/mot/u8/2 ; 13:u8/mul/mot/u16/2 ; 14:u8/mul/mot/s16/2 ; 15:u8/mul/mot/u32/2 */
static u32 f0(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; u8 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * 2; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * 2; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f1(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; u16 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * 2; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * 2; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f2(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; s16 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * 2; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * 2; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f3(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; u32 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * 2; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * 2; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f4(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; u8 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * 5; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * 5; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f5(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; u16 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * 5; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * 5; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f6(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; s16 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * 5; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * 5; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f7(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; u32 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * 5; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * 5; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f8(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; u8 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * v; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * d; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f9(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; u16 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * v; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * d; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f10(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; s16 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * v; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * d; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f11(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; u32 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * v; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * d; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f12(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; u8 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * w; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * w; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f13(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; u16 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * w; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * w; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f14(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; s16 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * w; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * w; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static u32 f15(u8 x1, u8 x2, u8 y1, u8 y2, u16 w, u8 n)
{
    u8 xi1, xi2, yi1, yi2, den; u32 num; u8 add, np, cur, d, v, x, y;
    sale();
    if (x2 > x1) d = x2 - x1; else d = x1 - x2;
    if (y2 > y1) v = y2 - y1; else v = y1 - y2;
    x = x1; y = y1;
    if (x2 >= x1) { xi1 = 1; xi2 = 1; } else { xi1 = -1; xi2 = -1; }
    if (y2 >= y1) { yi1 = 1; yi2 = 1; } else { yi1 = -1; yi2 = -1; }
    if (d >= v) { xi1 = 0; yi2 = 0; den = d; num = d * w; add = v; np = d; }
    else { xi2 = 0; yi1 = 0; den = v; num = v * w; add = d; np = v; }
    np &= 7;
    for (cur = 0; cur <= np; cur++) {
        pix(x, y, (u16)num);
        num += add;
        if (num >= den) { num -= den; x += xi1; y += yi1; }
        x += xi2; y += yi2;
    }
    return ((u32)(u16)num << 16) ^ ((u16)(u8)x << 8) ^ (u8)y ^ hh;
}
static void fz_run(void)
{
    u8 j;
    for (j = 0; j < 8; j++) { g8[j] = (u8)(j * 77); g16[j] = (u16)(j * 9111); }
    for (j = 0; j < 12; j++) {
        fz_res[j * 16 + 0] = f0((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 0] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 1] = f1((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 1] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 2] = f2((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 2] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 3] = f3((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 3] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 4] = f4((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 4] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 5] = f5((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 5] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 6] = f6((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 6] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 7] = f7((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 7] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 8] = f8((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 8] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 9] = f9((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 9] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 10] = f10((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 10] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 11] = f11((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 11] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 12] = f12((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 12] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 13] = f13((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 13] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 14] = f14((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 14] = g8[j & 7] ^ g16[j & 7];
        fz_res[j * 16 + 15] = f15((u8)(j * 53), (u8)(j * 91 + 7), (u8)(j * 29), (u8)(200 - j * 37), (u16)(j * 7919 + 13), (u8)j);
        fz_emp[j * 16 + 15] = g8[j & 7] ^ g16[j & 7];
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void)
{
    fz_fait = 0;
    fz_run();
}
void ngc_game_tick(void)
{
}

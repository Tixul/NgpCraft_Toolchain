#include "game.h"

unsigned char g_u8[4];
unsigned char t_u8[4];
signed char g_s8[4];
signed char t_s8[4];
unsigned short g_u16[4];
unsigned short t_u16[4];
short g_s16[4];
short t_s16[4];
unsigned long g_u32[4];
unsigned long t_u32[4];
long g_s32[4];
long t_s32[4];
unsigned char *p_u8;
unsigned short *p_u16;
unsigned long *p_u32;
unsigned char m_u8[3][4];
unsigned short m_u16[3][4];
unsigned long m_u32[3][4];
typedef struct { unsigned char a; unsigned short b; signed char c; long d; unsigned char e[2]; short f; } S;
S s_t[4];
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;

static const unsigned long fz_in[4][24] = {
    {0x97b9UL, 0x8ceaUL, 0xcc05UL, 0x1257cUL, 0xbd02UL, 0xf8aUL, 0x328cUL, 0xffff2a67UL, 0x509fUL, 0x6c0dUL, 0x3f08UL, 0x222bUL, 0xec62UL, 0x6bd0UL, 0xc4e6UL, 0x9ee5UL, 0x98baUL, 0xe280UL, 0xaa38UL, 0xa89cUL, 0x90b6UL, 0xb01fUL, 0xffff7d46UL, 0x80005426UL},
    {0x5f41UL, 0xaa9aUL, 0x8d9UL, 0x472UL, 0x7d2eUL, 0x25bUL, 0xdd6eUL, 0xb681UL, 0xffff4e40UL, 0xd37eUL, 0x800037e6UL, 0x1cdfdUL, 0x7fff9f1dUL, 0xffff0aefUL, 0xece4UL, 0x8606UL, 0xbea0UL, 0x5ff6UL, 0xe365UL, 0x2d39UL, 0x29efUL, 0x68adUL, 0x5e7UL, 0x727aUL},
    {0xb0c8UL, 0x1df5aUL, 0x18e07UL, 0x18fefUL, 0x61c5UL, 0x9b22UL, 0xd3f0UL, 0x3ac2UL, 0xdeada487UL, 0xd3a7UL, 0x1513eUL, 0x8330UL, 0x9350UL, 0x14e1UL, 0xffff06c2UL, 0x51f4UL, 0xe1efUL, 0xd9c8UL, 0x664eUL, 0xffff14c9UL, 0x14c69UL, 0x8a2aUL, 0xffff0698UL, 0x80006425UL},
    {0x3341UL, 0x8aecUL, 0xd3baUL, 0x80009de7UL, 0x80004cecUL, 0x7599UL, 0x1ae1UL, 0x7fff2d43UL, 0x7625UL, 0xffff70c6UL, 0xffffe1c3UL, 0x416dUL, 0xa08aUL, 0x7fffb5e7UL, 0x70e8UL, 0xffffd850UL, 0x80001041UL, 0xffff3eb7UL, 0x5919UL, 0xd699UL, 0x9421UL, 0x4cffUL, 0x133a0UL, 0x95c5UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x70f363a8UL, 0xcf88ae7dUL, 0x9ecc0ffbUL, 0x7faff172UL, 0x60d6eeb0UL, 0xfd74052bUL, 0xf917cf4aUL, 0xe51cdcf7UL, 0xea6ab7faUL, 0xefe5f26fUL, 0x8a225cf0UL, 0xd1603803UL, 0x9886f5bdUL, 0xd4b1cad3UL, 0x5dad7c99UL, 0x2470d29bUL, 0x9785a11bUL, 0x74aa0db8UL, 0x15ccbb88UL, 0xbd43b003UL, 0xee6cf741UL, 0x6b6c03ffUL, 0x761a8a0dUL, 0x408f01b0UL, 0x983be243UL, 0x641d48c0UL, 0x7c41ff6UL, 0xc1f4f366UL, 0xfa91f3d3UL, 0xa3d57f11UL, 0xf2da6c14UL, 0xd5b40e4cUL, 0xb8063b56UL, 0x67eae234UL, 0x6c059919UL, 0x968c5d73UL, 0xf655dfb9UL, 0xe5179807UL, 0xe5f0151dUL, 0x3f8e2d2cUL, 0x92b02232UL, 0x82768d2bUL, 0xd73614d1UL, 0xc9c98a80UL, 0xdafee4e2UL, 0x3536e509UL, 0xe544009eUL, 0xc5b0588cUL},
    {0x1edd1e0bUL, 0x459207b0UL, 0x3fcb8a4dUL, 0x89b157c0UL, 0xd0590UL, 0xdd732697UL, 0xd22f003UL, 0x68aa0b9bUL, 0xcc0e2894UL, 0x72ac3a75UL, 0x4a597cfdUL, 0xd35ac3e4UL, 0x7e69e6abUL, 0xf1c0b186UL, 0x73b474adUL, 0x1625adb1UL, 0xee057b91UL, 0x27ce873eUL, 0x5cf38b2bUL, 0xc99fa835UL, 0xd6d5bc98UL, 0x712b2cb5UL, 0x4f537cb6UL, 0x8385112bUL, 0xf92668acUL, 0x1581e923UL, 0x17b0a2e7UL, 0x901f1ad9UL, 0x8a02a348UL, 0x4a9f1e57UL, 0x9b084868UL, 0xb8b48e1bUL, 0x7baa408eUL, 0xdff4b6daUL, 0x9532f74dUL, 0xe428459UL, 0x39392174UL, 0x1cbc8694UL, 0x77d29982UL, 0xc59f929aUL, 0xfce4797eUL, 0xe6ef82caUL, 0x62d90639UL, 0x1730e11aUL, 0x9b63a918UL, 0xb422c884UL, 0x96a5f671UL, 0xbee9260cUL},
    {0x6a7d136dUL, 0x92727707UL, 0x1aa2de28UL, 0x38ee4158UL, 0xa35ecb6cUL, 0x9b3485a8UL, 0x6b20c69fUL, 0xd71a16c3UL, 0x56c8a38bUL, 0x37c04f41UL, 0xcbda84cdUL, 0x7f272fc4UL, 0x563ca88eUL, 0x5d401dedUL, 0xececd441UL, 0xc7b9a7a0UL, 0xfa4893c8UL, 0xa868ca8fUL, 0x539c1710UL, 0x466fff4dUL, 0x57b4d928UL, 0x659fb93cUL, 0x5ecd8e16UL, 0xf6398696UL, 0xbc790b5UL, 0x64172524UL, 0xb46934dbUL, 0xb8b000cbUL, 0x6a7e6ac8UL, 0xf3fa388bUL, 0x126411ecUL, 0xfa8b081bUL, 0x4e394931UL, 0x7a2a2dfaUL, 0xbdb147faUL, 0xfc8aad95UL, 0x2d46e14UL, 0x2cea430cUL, 0xb24ff1c0UL, 0xcf46a845UL, 0x408d9de3UL, 0xb77df52aUL, 0x2573e4faUL, 0x9ed74260UL, 0xb0c73a7dUL, 0x7fd3e452UL, 0xac0c4de3UL, 0xd35b4628UL},
    {0xe6a63faaUL, 0x43455bc3UL, 0xc01893b1UL, 0xcc5f390dUL, 0xc0b3fa9bUL, 0xbe074603UL, 0x102989a8UL, 0x7f9507beUL, 0xeb49368cUL, 0x9a88b38aUL, 0xe0cb8fc2UL, 0x509a0bd8UL, 0x649bc1fUL, 0x5818818cUL, 0xb591c10dUL, 0x7164e98bUL, 0x6a25a65fUL, 0x20471d2eUL, 0x407c1c32UL, 0xd750b19cUL, 0x23cf44c5UL, 0xe42a2005UL, 0xa187acb5UL, 0x25721f14UL, 0x8d16d48bUL, 0x911a4bb3UL, 0xf4dc63e8UL, 0x37590456UL, 0xa039347dUL, 0xf21f1c65UL, 0x12929653UL, 0xbb2bdb96UL, 0x5daf2968UL, 0x55bf1d3cUL, 0x67109a23UL, 0xe925811dUL, 0x56cfb3c2UL, 0x2a401a57UL, 0x84b86f7UL, 0xa39f5d1dUL, 0xe040efbaUL, 0xfa22bbaeUL, 0xf3c26d5eUL, 0x888a04e7UL, 0x2706f6b0UL, 0xc8784a8UL, 0xa23cd052UL, 0xe516848dUL},
};

static unsigned short f0(long a0, unsigned char a1, long a2);
static unsigned long f1(unsigned char a0, signed char a1, short a2);
static long f2(long a0, signed char a1, unsigned short a2);
static unsigned long f3(unsigned long a0, unsigned long a1, short a2);
static unsigned short f4(short a0, unsigned long a1, unsigned short a2);
static unsigned short f5(long a0, unsigned short a1, unsigned long a2);
static short f6(unsigned char a0, long a1, signed char a2);
static unsigned long f7(short a0, short a1, long a2);

static unsigned short f0(long a0, unsigned char a1, long a2)
{
    unsigned long v0 = (unsigned long)255;
    unsigned short v1 = (unsigned short)1;
    unsigned long v2 = (unsigned long)0xffffffffUL;
    unsigned short *q0 = m_u16[1];
    unsigned char i1, i2, i3, i4;
    q0[(((signed char)(t_s32[(((signed char)(q0[(((unsigned short)(0xffffU) + (unsigned short)((*p_u16)))) & 1]))) & 3]) >> ((g_s32[1]) & 7))) & 1] -= (unsigned short)(((unsigned short)(((long)((*q0)) >= (long)(a2))) << ((((unsigned char)(g_u8[3]) << ((a0) & 7))) & 15)));
    if (((unsigned long)(((short)(a1) <= (signed char)(0xffffffffUL))) >> ((((g_s16[2]) ? (q0[1]) : (0xffffffffUL))) & 31))) {
        q0[(((signed char)(q0[((*q0)) & 1]) >> ((q0[1]) & 7))) & 1] &= (unsigned short)(((short)(q0[(t_s32[(g_s16[0]) & 3]) & 1])));
    } else {
        (*p_u8) = (unsigned char)((*p_u8));
    }
    q0 = (((unsigned long)(q0[(((unsigned long)(g_s8[0]) != (unsigned short)(g_u32[3]))) & 1]) | (unsigned long)(q0[1]))) ? m_u16[2] : &m_u16[(q0[(((unsigned long)(q0[(((unsigned char)(t_s32[(((signed char)(a2))) & 3]) * (unsigned char)((*p_u32)))) & 1]) + (unsigned long)(v1))) & 1]) & 1][(0x12345UL) & 1];
    for (i1 = 0; i1 < 2; i1++) {
        q0[(((unsigned long)(g_s16[2]) - (unsigned long)(g_u32[3]))) & 1] ^= (unsigned short)(((unsigned char)(((unsigned char)(q0[(a1) & 1]) >> (((*q0)) & 7))) + (unsigned char)(((short)(v0)))));
        if (((q0[((*p_u32)) & 1]) || (((unsigned char)(q0[(g_u8[0]) & 1]) >> ((t_s16[(t_s8[(g_u8[0]) & 3]) & 3]) & 7))))) {
            g_s16[0] = (short)(((unsigned char)(t_u8[(((long)(v2) >> ((t_u8[(((long)((*q0)) >> ((g_u8[3]) & 31))) & 3]) & 31))) & 3]) % ((unsigned char)(((3) ? (((unsigned char)(255) | (unsigned char)(4660))) : (((unsigned short)(q0[(((unsigned long)((*p_u32)))) & 1]) - (unsigned short)(q0[1]))))) | 1)));
            q0[(((unsigned char)(a0) ^ (unsigned char)(5))) & 1] = (unsigned short)(((unsigned short)(t_u8[(q0[1]) & 3]) & (unsigned short)(t_u16[(((t_s8[(0x80000000UL) & 3]) ? (v1) : (v1))) & 3])));
            q0[(((unsigned long)((*p_u8)) ^ (unsigned long)(a2))) & 1] = (unsigned short)(((unsigned short)(((unsigned long)(((long)((*q0)) >> (((*p_u8)) & 31))) >> ((((signed char)((*q0)) >> ((0) & 7))) & 31))) - (unsigned short)(((unsigned long)(((signed char)(7))) <= (unsigned char)(((short)(127) != (short)(a1)))))));
        } else {
            a1 = (unsigned char)(((short)(q0[1])));
        }
        q0[0] = (unsigned short)(g_s32[3]);
        q0++;
    }
    q0 = m_u16[0];
    (*q0) = (unsigned short)(((unsigned char)(q0[(q0[1]) & 1]) % ((unsigned char)(((unsigned char)((*p_u16)) % ((unsigned char)(q0[1]) | 1))) | 1)));
    a2 = (long)(g_u16[3]);
    p_u16 = &t_u16[(32767) & 3];
    return (unsigned short)(((unsigned long)(((short)(((unsigned short)(v0) < (unsigned char)(0x7fffffffUL))) <= (unsigned long)(((unsigned short)((*q0)) | (unsigned short)(a1))))) - (unsigned long)(((unsigned char)((*q0)) % ((unsigned char)(((unsigned short)(q0[(v2) & 1]) / ((unsigned short)(t_u16[(((unsigned long)(q0[(((unsigned short)(0x8000U))) & 1]) ^ (unsigned long)(32767))) & 3]) | 1))) | 1)))));
}

static unsigned long f1(unsigned char a0, signed char a1, short a2)
{
    unsigned short v0 = (unsigned short)0xffffffffUL;
    long v1 = (long)0x10000UL;
    unsigned short *q0 = m_u16[1];
    unsigned long *q1 = m_u32[2];
    unsigned char i1, i2, i3, i4;
    (*q1) &= (unsigned long)(((unsigned short)(((unsigned long)((*q1)) | (unsigned long)(g_s32[0]))) % ((unsigned short)(((short)(a1))) | 1)));
    (*p_u16) = (unsigned short)(((unsigned long)(((short)(q0[1]))) - (unsigned long)(((((unsigned short)(5))) || (((q0[1]) || (t_s8[(((unsigned short)(g_u32[1]) % ((unsigned short)(g_u16[0]) | 1))) & 3])))))));
    return (unsigned long)(((q1[((((*q0)) ? (q0[(((unsigned char)(t_u32[(((unsigned char)(g_s16[0]) % ((unsigned char)(q0[(((unsigned char)(q1[(((short)(q1[(((g_u16[0]) ? (a2) : (t_s32[((-(unsigned char)(g_u32[3]))) & 3]))) & 1]))) & 1]) | (unsigned char)(128))) & 1]) | 1))) & 3]) ^ (unsigned char)(127))) & 1]) : (g_u32[2]))) & 1]) ? (((short)(((unsigned long)(a2) ^ (unsigned long)(a1))) >> ((((0xffffffffUL) ? (q0[1]) : ((*q0)))) & 15))) : (t_s32[(((unsigned long)(t_s32[(((unsigned char)(0) + (unsigned char)(a1))) & 3]) | (unsigned long)((*q1)))) & 3])));
}

static long f2(long a0, signed char a1, unsigned short a2)
{
    long v0 = (long)2;
    signed char v1 = (signed char)1;
    short v2 = (short)5;
    unsigned char v3 = (unsigned char)0x10000UL;
    unsigned char *q0 = m_u8[1];
    unsigned char *q1 = m_u8[2];
    S *r0 = s_t;
    unsigned char i1, i2, i3, i4;
    q1 = (t_u8[(r0->a) & 3]) ? m_u8[(a2) & 1] : &m_u8[2][1];
    if (((long)(g_u32[0]))) {
        (void)f0(t_s8[(t_s32[(((unsigned char)(r0->c))) & 3]) & 3], ((signed char)(r0->b)), f0(a1, v2, r0->d));
    } else {
        if (t_u32[(((unsigned short)(a0) + (unsigned short)(5))) & 3]) {
            g_s16[1] = (short)(((unsigned char)(t_u32[(f1(t_s16[(((unsigned short)(g_u8[3]) << ((t_u8[(((unsigned char)(127) * (unsigned char)(127))) & 3]) & 15))) & 3], g_s16[2], 0x10000UL)) & 3]) & (unsigned char)(((unsigned short)(((unsigned char)(v1) << ((q0[(v0) & 1]) & 7))) % ((unsigned short)(t_s8[((!(unsigned short)((*p_u16)))) & 3]) | 1)))));
        } else {
            q1 = &m_u8[1][0];
            q1[1] = (unsigned char)(((unsigned short)(256) & (unsigned short)(v1)));
        }
    }
    r0 = (3) ? &s_t[1] : &s_t[(v1) & 1];
    return (long)(t_u32[(a0) & 3]);
}

static unsigned long f3(unsigned long a0, unsigned long a1, short a2)
{
    unsigned long v0 = (unsigned long)127;
    long v1 = (long)256;
    long v2 = (long)0x80000000UL;
    long v3 = (long)4660;
    unsigned long *q0 = m_u32[1];
    unsigned char i1, i2, i3, i4;
    q0 = (((unsigned long)(q0[(0) & 1]) ^ (unsigned long)(v3))) ? m_u32[(((unsigned long)(a1))) & 1] : m_u32[1];
    q0 = &m_u32[2][(((unsigned short)(t_u32[((-(unsigned char)(g_u32[0]))) & 3]) ^ (unsigned short)((*q0)))) & 1];
    for (i1 = 0; i1 < 1; i1++) {
        q0[(128) & 1] += (unsigned long)(f2(((unsigned char)(0xffffU) + (unsigned char)(a0)), ((short)(v2) != (signed char)(g_u32[2])), ((unsigned short)(t_u16[(((signed char)((*p_u32)) > (unsigned short)((*q0)))) & 3]) ^ (unsigned short)(q0[(q0[1]) & 1]))));
        (void)f0(((unsigned short)(0x80000000UL) & (unsigned short)(v2)), ((unsigned long)((*p_u8)) << ((q0[1]) & 31)), g_u16[2]);
        q0[1] = (unsigned long)(((short)(((unsigned char)(g_s16[2]) & (unsigned char)(q0[(t_u8[(f2((*q0), q0[1], (*p_u8))) & 3]) & 1]))) >> (((*q0)) & 15)));
        q0 += 1;
    }
    q0 = m_u32[0];
    return (unsigned long)(f1(a2, f1(f1(t_u16[(((unsigned short)(q0[(((unsigned char)(q0[(((unsigned char)((*q0)) | (unsigned char)(0xffffU))) & 1]) - (unsigned char)(0x10000UL))) & 1]) - (unsigned short)(0x8000U))) & 3], v0, g_u32[1]), q0[1], ((unsigned char)(4660) & (unsigned char)((*p_u16)))), 4660));
}

static unsigned short f4(short a0, unsigned long a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)3;
    short v1 = (short)4660;
    unsigned short *q0 = m_u16[1];
    unsigned long *q1 = m_u32[2];
    S *r0 = s_t;
    unsigned char i1, i2, i3, i4;
    (void)f3(((unsigned long)(g_s32[1]) << ((7) & 31)), r0->c, ((unsigned short)(0xdeadbeefUL) ^ (unsigned short)(t_u32[(((signed char)((*q1)) >> ((a2) & 7))) & 3])));
    return (unsigned short)(((unsigned char)(((r0->a) || (((unsigned char)(g_s8[1]) * (unsigned char)(r0->b))))) % ((unsigned char)(((unsigned short)(((long)(v0) == (unsigned short)(q0[(((unsigned short)(a2) < (unsigned short)(t_s16[(((unsigned char)(q0[1]) <= (signed char)(t_u32[(((unsigned short)(q1[1]) + (unsigned short)((*p_u32)))) & 3]))) & 3]))) & 1]))) ^ (unsigned short)(g_s32[1]))) | 1)));
}

static unsigned short f5(long a0, unsigned short a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)0x80000000UL;
    unsigned char *q0 = m_u8[1];
    S *r0 = s_t;
    unsigned char i1, i2, i3, i4;
    a1 = (unsigned short)(((unsigned char)(((unsigned long)(((unsigned char)(0xdeadbeefUL) >> ((g_s16[3]) & 7))) | (unsigned long)(t_u8[(((unsigned short)((*q0)) % ((unsigned short)(r0->a) | 1))) & 3]))) != (long)(((signed char)(a2)))));
    for (i1 = 0; i1 < 2; i1++) {
        q0[(((unsigned short)((*p_u8)) & (unsigned short)(r0->a))) & 1] += (unsigned char)(((unsigned short)(f3(t_s32[(a1) & 3], 5, 255)) <= (unsigned short)(((unsigned long)(a0) < (signed char)(a1)))));
    }
    t_s8[(((unsigned short)(r0->f) * (unsigned short)(a1))) & 3] = (signed char)(((unsigned char)(((v0) || (((unsigned char)(g_s16[3]) * (unsigned char)(t_u8[(f4(128, t_s16[(r0->e[(g_s8[0]) & 1]) & 3], (*p_u16))) & 3])))))));
    (void)f0((~(unsigned short)(3)), ((short)(a1)), ((unsigned char)(g_s8[3]) & (unsigned char)(v0)));
    return (unsigned short)(((((short)(((unsigned short)(3) << ((t_u16[(((v0) ? (q0[(((unsigned short)(r0->e[(((short)(0x7fffffffUL) >> ((r0->a) & 15))) & 1]) | (unsigned short)(g_u16[2]))) & 1]) : (256))) & 3]) & 15))))) ? (((unsigned long)(((unsigned long)((*p_u16)))) & (unsigned long)(0x80000000UL))) : (((unsigned char)(((unsigned short)(a2) & (unsigned short)(r0->d))) | (unsigned char)(((unsigned char)(r0->a) >= (unsigned short)(t_u8[(((a0) && (t_u8[(v0) & 3]))) & 3])))))));
}

static short f6(unsigned char a0, long a1, signed char a2)
{
    short v0 = (short)255;
    unsigned short *q0 = m_u16[1];
    unsigned long *q1 = m_u32[2];
    unsigned char i1, i2, i3, i4;
    (*q1) = (unsigned long)(((unsigned char)(((unsigned char)(((long)(t_s16[(((v0) ? (g_u32[3]) : (g_s8[0]))) & 3]) >> ((t_s16[(g_u32[3]) & 3]) & 31))) % ((unsigned char)(((unsigned char)(q0[1]) * (unsigned char)(q0[(((unsigned char)(t_s8[(a2) & 3]) > (unsigned long)(4660))) & 1]))) | 1))) >> ((((unsigned short)(((unsigned char)(a2) ^ (unsigned char)(t_u8[(((long)(1))) & 3]))) & (unsigned short)(((unsigned long)(q1[((~(unsigned long)(a2))) & 1]) | (unsigned long)((*q1)))))) & 7)));
    q1 = m_u32[0];
    for (i1 = 0; i1 < 1; i1++) {
        q0 = &m_u16[2][1];
        for (i2 = 0; i2 < 1; i2++) {
            (*q0) = (unsigned short)(a1);
            a0 = (unsigned char)(g_s32[2]);
            q0[0] = (unsigned short)((*q0));
            q0++;
        }
        q0 = m_u16[0];
        *q1++ = (unsigned long)(((unsigned char)(((q0[(((unsigned long)(v0) + (unsigned long)(3))) & 1]) || ((*q0)))) + (unsigned char)(((short)(g_u16[0]) >> (((*q0)) & 15)))));
    }
    q1 = m_u32[0];
    (void)f4(((unsigned long)(g_u16[1]) - (unsigned long)((*q0))), ((unsigned long)(q0[1]) >= (long)(t_s8[(((long)((*p_u16)))) & 3])), ((unsigned long)((*p_u32)) + (unsigned long)(t_u32[((~(unsigned long)(g_s16[3]))) & 3])));
    q1 = m_u32[0];
    for (i1 = 0; i1 < 1; i1++) {
        (void)f1(((unsigned long)(4660) >> ((0xffffU) & 31)), ((unsigned char)(t_s8[(((g_s8[1]) ? ((*q1)) : (g_s8[3]))) & 3]) % ((unsigned char)(g_s8[3]) | 1)), ((signed char)(a2)));
        for (i2 = 0; i2 < 1; i2++) {
            q0[(((t_s8[(((long)(0x12345UL))) & 3]) ? (v0) : (t_s32[(((unsigned long)((*p_u16)) >> ((0xdeadbeefUL) & 31))) & 3]))) & 1] = (unsigned short)(((unsigned char)(((unsigned long)(((t_u8[(((unsigned long)(q0[(t_s16[(((short)(q1[(((unsigned long)((*q1)))) & 1]))) & 3]) & 1]) >> ((a0) & 31))) & 3]) ? (a2) : (q1[1]))) >> (((((*q0)) ? (g_u8[0]) : (q0[(((unsigned long)(a2) >= (unsigned short)(v0))) & 1]))) & 31))) / ((unsigned char)(f2(((short)((*p_u8))), ((unsigned char)((*p_u8)) - (unsigned char)(128)), t_s8[(((unsigned short)(q0[(((unsigned char)(a2) + (unsigned char)(v0))) & 1]) | (unsigned short)(t_s16[(t_u16[(((short)(2) >> (((*q0)) & 15))) & 3]) & 3]))) & 3])) | 1)));
            t_s16[(f4(g_s32[1], (*q1), (*p_u16))) & 3] = (short)(((short)(q1[(((unsigned short)(g_s16[1]) & (unsigned short)(t_u16[((*p_u16)) & 3]))) & 1]) >> (((*p_u32)) & 15)));
        }
        q1[0] = (unsigned long)(v0);
        q1++;
    }
    q1 = m_u32[0];
    q1 = (t_u32[(2) & 3]) ? m_u32[2] : m_u32[2];
    return (short)(((unsigned long)(t_s32[(((unsigned char)(g_u16[0]) * (unsigned char)(q0[(((unsigned char)(t_s16[(((signed char)(v0) != (unsigned long)(g_u16[2]))) & 3]) << ((a2) & 7))) & 1]))) & 3]) ^ (unsigned long)(((a2) ? (t_s32[((-(unsigned char)((*q1)))) & 3]) : (((short)(q1[(((unsigned short)(g_s8[1]))) & 1]) >> ((g_u16[1]) & 15)))))));
}

static unsigned long f7(short a0, short a1, long a2)
{
    unsigned char v0 = (unsigned char)256;
    long v1 = (long)0xffffffffUL;
    unsigned char *q0 = m_u8[1];
    unsigned long *q1 = m_u32[2];
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
        for (i2 = 0; i2 < 2; i2++) {
            q1[(((long)(255) > (unsigned long)(a0))) & 1] = (unsigned long)(q1[1]);
            a1 = (short)(g_s32[2]);
        }
    }
    q1[1] = (unsigned long)(v1);
    q0[1] = (unsigned char)(((f2(a2, t_u8[(a1) & 3], ((unsigned long)((*p_u16)) ^ (unsigned long)(q0[1])))) ? (((unsigned short)(((long)((*p_u32)) != (short)(v0))))) : (((long)(((unsigned char)(t_u8[(((t_u16[(((unsigned char)((*q1)) & (unsigned char)(q0[(((unsigned short)(t_u8[(((unsigned short)(g_u16[2]) & (unsigned short)(4660))) & 3]) - (unsigned short)(q1[1]))) & 1]))) & 3]) ? (q1[1]) : ((*q1)))) & 3]) >> ((q0[(((q1[1]) ? (q1[(f5(g_s32[1], q1[(((signed char)(a0) >> (((*p_u8)) & 7))) & 1], (*q1))) & 1]) : (v0))) & 1]) & 7))) >> ((((unsigned char)((*q0)) | (unsigned char)((*p_u32)))) & 31)))));
    if (q1[(((unsigned short)(q1[1]))) & 1]) {
        (void)f6(((unsigned short)(q1[((!(unsigned short)(t_s16[(0xdeadbeefUL) & 3]))) & 1]) % ((unsigned short)(g_s8[2]) | 1)), q1[((*q1)) & 1], ((unsigned char)((*q0)) * (unsigned char)(a0)));
        a0 = (short)(q1[(((unsigned short)(g_u16[3]) % ((unsigned short)(g_s16[1]) | 1))) & 1]);
    } else {
        if (f4(128, ((q1[1]) ? (q0[(((signed char)(a2))) & 1]) : (v0)), v0)) {
            q1 = m_u32[1];
            q1[1] = (unsigned long)(((unsigned char)(((unsigned long)(((unsigned char)((*q1)) | (unsigned char)(2))) & (unsigned long)(f4(q0[(q0[1]) & 1], g_u32[0], q1[(((g_s8[1]) ? (a2) : (g_u16[2]))) & 1])))) << ((((long)(((unsigned short)(q1[(((short)(0xdeadbeefUL) <= (unsigned short)(q0[(((signed char)(255))) & 1]))) & 1]) <= (short)(q0[(((0xdeadbeefUL) && (0x12345UL))) & 1]))))) & 7)));
        } else {
            v1 = (long)(t_u16[(f0(q0[1], 7, 0xffffU)) & 3]);
            t_s16[(((long)(v0) >> ((0xdeadbeefUL) & 31))) & 3] = (short)(((unsigned char)(((unsigned char)((((*p_u8)) ? (g_s16[3]) : (a2))) + (unsigned char)(((unsigned long)(a1) != (long)(t_s8[(((long)((*q0)) != (unsigned short)(g_u16[2]))) & 3]))))) % ((unsigned char)(((unsigned short)(((unsigned short)(g_s8[3]) / ((unsigned short)(t_u32[(((signed char)(q0[(((unsigned short)(t_s8[(255) & 3]) - (unsigned short)((*q0)))) & 1]) >> (((*q1)) & 7))) & 3]) | 1))) / ((unsigned short)(((unsigned long)(q0[1]) == (unsigned long)(t_s8[(((signed char)(a1) >> ((256) & 7))) & 3]))) | 1))) | 1)));
        }
        q0[(((unsigned char)(32767) * (unsigned char)(t_s8[(((unsigned short)(128) / ((unsigned short)(g_s8[0]) | 1))) & 3]))) & 1] = (unsigned char)(q1[1]);
    }
    p_u16 = &t_u16[(((unsigned char)(a1))) & 3];
    t_u32[(((signed char)(q1[(((unsigned char)(5) << ((g_s32[2]) & 7))) & 1]))) & 3] = (unsigned long)(((unsigned long)(((unsigned short)(((unsigned char)(7) * (unsigned char)(q0[(((unsigned short)(q0[(((signed char)(4660) >> ((q0[1]) & 7))) & 1]) & (unsigned short)(t_s32[(v1) & 3]))) & 1]))) >> (((*p_u32)) & 15))) ^ (unsigned long)(((unsigned char)(((a1) ? (g_u32[3]) : (t_s8[(f3(q0[1], t_s16[((*q1)) & 3], 3)) & 3]))) & (unsigned char)(((v1) ? ((*q0)) : ((*p_u8))))))));
    q1 = (((unsigned long)(g_u8[1]) | (unsigned long)(g_s16[3]))) ? &m_u32[1][(f1(t_u16[(t_u8[(((unsigned char)(2) >= (signed char)(a0))) & 3]) & 3], q0[1], g_u32[0])) & 1] : &m_u32[(((unsigned char)(0xffffffffUL))) & 1][0];
    return (unsigned long)((*q1));
}

static unsigned long fz_empreinte(void)
{
    unsigned long h = 0UL;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u8[0] + ((unsigned long)t_u8[0] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s8[0] + ((unsigned long)t_s8[0] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u16[0] + ((unsigned long)t_u16[0] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s16[0] + ((unsigned long)t_s16[0] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u32[0] + ((unsigned long)t_u32[0] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s32[0] + ((unsigned long)t_s32[0] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u8[1] + ((unsigned long)t_u8[1] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s8[1] + ((unsigned long)t_s8[1] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u16[1] + ((unsigned long)t_u16[1] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s16[1] + ((unsigned long)t_s16[1] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u32[1] + ((unsigned long)t_u32[1] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s32[1] + ((unsigned long)t_s32[1] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u8[2] + ((unsigned long)t_u8[2] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s8[2] + ((unsigned long)t_s8[2] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u16[2] + ((unsigned long)t_u16[2] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s16[2] + ((unsigned long)t_s16[2] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u32[2] + ((unsigned long)t_u32[2] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s32[2] + ((unsigned long)t_s32[2] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u8[3] + ((unsigned long)t_u8[3] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s8[3] + ((unsigned long)t_s8[3] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u16[3] + ((unsigned long)t_u16[3] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s16[3] + ((unsigned long)t_s16[3] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_u32[3] + ((unsigned long)t_u32[3] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)g_s32[3] + ((unsigned long)t_s32[3] << 3);
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[0][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[0][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[0][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[0][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[1][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[1][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[1][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[1][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[2][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[2][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[2][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u8[2][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[0][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[0][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[0][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[0][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[1][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[1][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[1][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[1][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[2][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[2][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[2][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u16[2][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[0][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[0][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[0][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[0][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[1][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[1][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[1][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[1][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[2][0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[2][1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[2][2];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)m_u32[2][3];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[0].a;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[0].b;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[0].c;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[0].d;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[0].e[0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[0].e[1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[0].f;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[1].a;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[1].b;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[1].c;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[1].d;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[1].e[0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[1].e[1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[1].f;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[2].a;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[2].b;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[2].c;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[2].d;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[2].e[0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[2].e[1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[2].f;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[3].a;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[3].b;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[3].c;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[3].d;
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[3].e[0];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[3].e[1];
    h = ((h << 5) ^ (h >> 27)) + (unsigned long)s_t[3].f;
    if (p_u8 == &t_u8[0]) h ^= 1UL << 0;
    if (p_u8 == &t_u8[1]) h ^= 2UL << 0;
    if (p_u8 == &t_u8[2]) h ^= 3UL << 0;
    if (p_u8 == &t_u8[3]) h ^= 4UL << 0;
    if (p_u16 == &t_u16[0]) h ^= 1UL << 4;
    if (p_u16 == &t_u16[1]) h ^= 2UL << 4;
    if (p_u16 == &t_u16[2]) h ^= 3UL << 4;
    if (p_u16 == &t_u16[3]) h ^= 4UL << 4;
    if (p_u32 == &t_u32[0]) h ^= 1UL << 8;
    if (p_u32 == &t_u32[1]) h ^= 2UL << 8;
    if (p_u32 == &t_u32[2]) h ^= 3UL << 8;
    if (p_u32 == &t_u32[3]) h ^= 4UL << 8;
    return h;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 32; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
    for (j = 0; j < 4; j++) {
        g_u8[0] = (unsigned char)fz_gl[j][0];
        t_u8[0] = (unsigned char)fz_gl[j][4];
        g_u8[1] = (unsigned char)fz_gl[j][1];
        t_u8[1] = (unsigned char)fz_gl[j][5];
        g_u8[2] = (unsigned char)fz_gl[j][2];
        t_u8[2] = (unsigned char)fz_gl[j][6];
        g_u8[3] = (unsigned char)fz_gl[j][3];
        t_u8[3] = (unsigned char)fz_gl[j][7];
        g_s8[0] = (signed char)fz_gl[j][8];
        t_s8[0] = (signed char)fz_gl[j][12];
        g_s8[1] = (signed char)fz_gl[j][9];
        t_s8[1] = (signed char)fz_gl[j][13];
        g_s8[2] = (signed char)fz_gl[j][10];
        t_s8[2] = (signed char)fz_gl[j][14];
        g_s8[3] = (signed char)fz_gl[j][11];
        t_s8[3] = (signed char)fz_gl[j][15];
        g_u16[0] = (unsigned short)fz_gl[j][16];
        t_u16[0] = (unsigned short)fz_gl[j][20];
        g_u16[1] = (unsigned short)fz_gl[j][17];
        t_u16[1] = (unsigned short)fz_gl[j][21];
        g_u16[2] = (unsigned short)fz_gl[j][18];
        t_u16[2] = (unsigned short)fz_gl[j][22];
        g_u16[3] = (unsigned short)fz_gl[j][19];
        t_u16[3] = (unsigned short)fz_gl[j][23];
        g_s16[0] = (short)fz_gl[j][24];
        t_s16[0] = (short)fz_gl[j][28];
        g_s16[1] = (short)fz_gl[j][25];
        t_s16[1] = (short)fz_gl[j][29];
        g_s16[2] = (short)fz_gl[j][26];
        t_s16[2] = (short)fz_gl[j][30];
        g_s16[3] = (short)fz_gl[j][27];
        t_s16[3] = (short)fz_gl[j][31];
        g_u32[0] = (unsigned long)fz_gl[j][32];
        t_u32[0] = (unsigned long)fz_gl[j][36];
        g_u32[1] = (unsigned long)fz_gl[j][33];
        t_u32[1] = (unsigned long)fz_gl[j][37];
        g_u32[2] = (unsigned long)fz_gl[j][34];
        t_u32[2] = (unsigned long)fz_gl[j][38];
        g_u32[3] = (unsigned long)fz_gl[j][35];
        t_u32[3] = (unsigned long)fz_gl[j][39];
        g_s32[0] = (long)fz_gl[j][40];
        t_s32[0] = (long)fz_gl[j][44];
        g_s32[1] = (long)fz_gl[j][41];
        t_s32[1] = (long)fz_gl[j][45];
        g_s32[2] = (long)fz_gl[j][42];
        t_s32[2] = (long)fz_gl[j][46];
        g_s32[3] = (long)fz_gl[j][43];
        t_s32[3] = (long)fz_gl[j][47];
        m_u8[0][0] = (unsigned char)(fz_gl[j][0] ^ 0);
        m_u8[0][1] = (unsigned char)(fz_gl[j][1] ^ 37);
        m_u8[0][2] = (unsigned char)(fz_gl[j][2] ^ 74);
        m_u8[0][3] = (unsigned char)(fz_gl[j][3] ^ 111);
        m_u8[1][0] = (unsigned char)(fz_gl[j][4] ^ 148);
        m_u8[1][1] = (unsigned char)(fz_gl[j][5] ^ 185);
        m_u8[1][2] = (unsigned char)(fz_gl[j][6] ^ 222);
        m_u8[1][3] = (unsigned char)(fz_gl[j][7] ^ 8);
        m_u8[2][0] = (unsigned char)(fz_gl[j][8] ^ 45);
        m_u8[2][1] = (unsigned char)(fz_gl[j][9] ^ 82);
        m_u8[2][2] = (unsigned char)(fz_gl[j][10] ^ 119);
        m_u8[2][3] = (unsigned char)(fz_gl[j][11] ^ 156);
        m_u16[0][0] = (unsigned short)(fz_gl[j][12] ^ 193);
        m_u16[0][1] = (unsigned short)(fz_gl[j][13] ^ 230);
        m_u16[0][2] = (unsigned short)(fz_gl[j][14] ^ 16);
        m_u16[0][3] = (unsigned short)(fz_gl[j][15] ^ 53);
        m_u16[1][0] = (unsigned short)(fz_gl[j][16] ^ 90);
        m_u16[1][1] = (unsigned short)(fz_gl[j][17] ^ 127);
        m_u16[1][2] = (unsigned short)(fz_gl[j][18] ^ 164);
        m_u16[1][3] = (unsigned short)(fz_gl[j][19] ^ 201);
        m_u16[2][0] = (unsigned short)(fz_gl[j][20] ^ 238);
        m_u16[2][1] = (unsigned short)(fz_gl[j][21] ^ 24);
        m_u16[2][2] = (unsigned short)(fz_gl[j][22] ^ 61);
        m_u16[2][3] = (unsigned short)(fz_gl[j][23] ^ 98);
        m_u32[0][0] = (unsigned long)(fz_gl[j][24] ^ 135);
        m_u32[0][1] = (unsigned long)(fz_gl[j][25] ^ 172);
        m_u32[0][2] = (unsigned long)(fz_gl[j][26] ^ 209);
        m_u32[0][3] = (unsigned long)(fz_gl[j][27] ^ 246);
        m_u32[1][0] = (unsigned long)(fz_gl[j][28] ^ 32);
        m_u32[1][1] = (unsigned long)(fz_gl[j][29] ^ 69);
        m_u32[1][2] = (unsigned long)(fz_gl[j][30] ^ 106);
        m_u32[1][3] = (unsigned long)(fz_gl[j][31] ^ 143);
        m_u32[2][0] = (unsigned long)(fz_gl[j][32] ^ 180);
        m_u32[2][1] = (unsigned long)(fz_gl[j][33] ^ 217);
        m_u32[2][2] = (unsigned long)(fz_gl[j][34] ^ 3);
        m_u32[2][3] = (unsigned long)(fz_gl[j][35] ^ 40);
        s_t[0].a = (unsigned char)(fz_gl[j][36] ^ 77);
        s_t[0].b = (unsigned short)(fz_gl[j][37] ^ 114);
        s_t[0].c = (signed char)(fz_gl[j][38] ^ 151);
        s_t[0].d = (long)(fz_gl[j][39] ^ 188);
        s_t[0].e[0] = (unsigned char)(fz_gl[j][40] ^ 225);
        s_t[0].e[1] = (unsigned char)(fz_gl[j][41] ^ 11);
        s_t[0].f = (short)(fz_gl[j][42] ^ 48);
        s_t[1].a = (unsigned char)(fz_gl[j][43] ^ 85);
        s_t[1].b = (unsigned short)(fz_gl[j][44] ^ 122);
        s_t[1].c = (signed char)(fz_gl[j][45] ^ 159);
        s_t[1].d = (long)(fz_gl[j][46] ^ 196);
        s_t[1].e[0] = (unsigned char)(fz_gl[j][47] ^ 233);
        s_t[1].e[1] = (unsigned char)(fz_gl[j][0] ^ 19);
        s_t[1].f = (short)(fz_gl[j][1] ^ 56);
        s_t[2].a = (unsigned char)(fz_gl[j][2] ^ 93);
        s_t[2].b = (unsigned short)(fz_gl[j][3] ^ 130);
        s_t[2].c = (signed char)(fz_gl[j][4] ^ 167);
        s_t[2].d = (long)(fz_gl[j][5] ^ 204);
        s_t[2].e[0] = (unsigned char)(fz_gl[j][6] ^ 241);
        s_t[2].e[1] = (unsigned char)(fz_gl[j][7] ^ 27);
        s_t[2].f = (short)(fz_gl[j][8] ^ 64);
        s_t[3].a = (unsigned char)(fz_gl[j][9] ^ 101);
        s_t[3].b = (unsigned short)(fz_gl[j][10] ^ 138);
        s_t[3].c = (signed char)(fz_gl[j][11] ^ 175);
        s_t[3].d = (long)(fz_gl[j][12] ^ 212);
        s_t[3].e[0] = (unsigned char)(fz_gl[j][13] ^ 249);
        s_t[3].e[1] = (unsigned char)(fz_gl[j][14] ^ 35);
        s_t[3].f = (short)(fz_gl[j][15] ^ 72);
        p_u8 = t_u8; p_u16 = t_u16; p_u32 = t_u32;
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (unsigned char)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned char)fz_in[j][3], (signed char)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((long)fz_in[j][6], (signed char)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (unsigned long)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((short)fz_in[j][12], (unsigned long)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((long)fz_in[j][15], (unsigned short)fz_in[j][16], (unsigned long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned char)fz_in[j][18], (long)fz_in[j][19], (signed char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((short)fz_in[j][21], (short)fz_in[j][22], (long)fz_in[j][23]);
        fz_emp[j * 8 + 7] = fz_empreinte();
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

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
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;

static const unsigned long fz_in[4][24] = {
    {0xffffa86dUL, 0x1dfUL, 0x41c5UL, 0x7ffff74fUL, 0xcc2cUL, 0x81ddUL, 0x10d93UL, 0x1c29UL, 0x7fffed37UL, 0x8c47UL, 0xff7aUL, 0xb4cbUL, 0x7fffdf07UL, 0x37e4UL, 0xdead15f8UL, 0x191b4UL, 0xfb90UL, 0xb184UL, 0xdd62UL, 0x649UL, 0x8debUL, 0x8000b22dUL, 0x80007c20UL, 0x9966UL},
    {0x2a34UL, 0x7fffd79dUL, 0xc1a9UL, 0x80002679UL, 0x5f97UL, 0x1cc40UL, 0xffff22d5UL, 0xb2deUL, 0xa9faUL, 0x1c5efUL, 0x9667UL, 0x8000a979UL, 0xdf83UL, 0x9e79UL, 0x55ebUL, 0x8000095fUL, 0x5a66UL, 0x1a87aUL, 0xd68aUL, 0xdead68a0UL, 0xb1b7UL, 0x3935UL, 0xa85aUL, 0x9297UL},
    {0xa6d2UL, 0xc821UL, 0x321bUL, 0x8dd0UL, 0xffffd61aUL, 0x3a89UL, 0x7fffd5dcUL, 0x1104UL, 0x468eUL, 0x8866UL, 0x16f35UL, 0x6033UL, 0xffa5UL, 0xbda0UL, 0x7fff91ecUL, 0x3696UL, 0x397cUL, 0x7fff1582UL, 0x4ff7UL, 0xfe0dUL, 0x800066e4UL, 0xab80UL, 0xa827UL, 0xdeadade6UL},
    {0x5847UL, 0x6224UL, 0x3d9fUL, 0x1962dUL, 0x7fffa475UL, 0x800007acUL, 0xaca7UL, 0x7fff8b06UL, 0x7fffcfcaUL, 0xf02cUL, 0xf9cUL, 0xf9c7UL, 0xaf59UL, 0xf8ffUL, 0x10d3eUL, 0x7fff4f75UL, 0xce1dUL, 0xe1d1UL, 0xe647UL, 0x80007f80UL, 0x5825UL, 0x4b91UL, 0xdf6aUL, 0x177a5UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x782f623dUL, 0xb1a552f7UL, 0xd1a24dc8UL, 0xf8a695d2UL, 0xbc2827c8UL, 0xdd5212cUL, 0x3ad21147UL, 0x2d03b7faUL, 0x9b80431fUL, 0x893916b4UL, 0x3f868163UL, 0xb9898474UL, 0x41a2897UL, 0x7fa5831bUL, 0x87efa8a7UL, 0x392050ccUL, 0xaffe8a49UL, 0xf905c922UL, 0x8e0a7159UL, 0xcc39b280UL, 0x4d1631afUL, 0x727dc989UL, 0xd1c38f1dUL, 0xda57726UL, 0xc42488f1UL, 0x93787259UL, 0xaa52d1aaUL, 0xefea0120UL, 0x49dff740UL, 0x81a836feUL, 0xb52b8edcUL, 0x4baab1a8UL, 0x9dd04f8cUL, 0x8e9590a6UL, 0x64b6ea2UL, 0xec41a8f8UL, 0x1aa3e536UL, 0x7035cedaUL, 0xe94f5240UL, 0xea2eb9eaUL, 0x4e3754cfUL, 0x7f55237UL, 0xcd6703acUL, 0x5589d2fUL, 0x23682a33UL, 0xdc9e2b4cUL, 0x3336f2dfUL, 0x7b5f4bd8UL},
    {0x66710a6bUL, 0xf4bda67eUL, 0xfc2ad413UL, 0xd263e68aUL, 0x5c756bc6UL, 0x73d1c139UL, 0x2b57da3UL, 0x567cc710UL, 0x38a46546UL, 0x9b068023UL, 0x968ee549UL, 0xd7d5712bUL, 0x26cbbedaUL, 0xbada172cUL, 0xb57e1967UL, 0x9cd49e29UL, 0xbc50ffb4UL, 0x183e744dUL, 0x1d367719UL, 0xae259cb9UL, 0x9571a3bbUL, 0xbd4961dfUL, 0xfa2e9df3UL, 0x90721d80UL, 0x383f687bUL, 0xc6e869cbUL, 0x16402dcUL, 0xee046460UL, 0x65fbefc1UL, 0xcb06569dUL, 0xa406a9d0UL, 0x10f7507dUL, 0x6f018bcdUL, 0x1a42f889UL, 0x66b031dfUL, 0xa5996bceUL, 0x2e46727bUL, 0xf583014UL, 0xc56ffd9aUL, 0xd3c5f10bUL, 0xff534a77UL, 0x360b52ddUL, 0x49592f50UL, 0x8e3b3d13UL, 0x7f271b0bUL, 0x3441b691UL, 0x82be591eUL, 0x28da6391UL},
    {0xea3fc0f5UL, 0x597072cdUL, 0x4bf674dbUL, 0x447f3a53UL, 0x769e6e31UL, 0x7ecd1574UL, 0x2752daeeUL, 0xf43a3f50UL, 0x89a566ccUL, 0x4a76e778UL, 0x109932a7UL, 0x94f77985UL, 0x70c5c59aUL, 0xa082e404UL, 0x82494e0UL, 0x42fc895fUL, 0x9cc710acUL, 0xb417814fUL, 0xa5a6cb9aUL, 0x5db54c6dUL, 0x5ff7e31cUL, 0x3954609bUL, 0x203a829fUL, 0x27543668UL, 0x690f06a6UL, 0x5a2301d7UL, 0x80beac55UL, 0xcfde95cfUL, 0x47ee6448UL, 0xa92e21f3UL, 0x672de090UL, 0x2e53a9f0UL, 0xc0fa271eUL, 0xab74d678UL, 0x46161af9UL, 0x62f1f66bUL, 0x1d67323dUL, 0xc97fb144UL, 0xa8e57efbUL, 0x79ddfaa4UL, 0xdd59f621UL, 0xbc2e5e38UL, 0xe9fb1926UL, 0x7975d231UL, 0xe79c9222UL, 0x6995708bUL, 0xac231b09UL, 0xb51545ceUL},
    {0x4f4a7e9eUL, 0xc6de90aUL, 0x97c31150UL, 0x5c759937UL, 0x3b4628c5UL, 0x7065a273UL, 0x1e51e5a5UL, 0x8ce05cf4UL, 0x77159050UL, 0x94109404UL, 0x3a9aa924UL, 0x4aeedefUL, 0xa10c9c0UL, 0x7dfefa9cUL, 0x1e90fa30UL, 0xd9912437UL, 0x88a895acUL, 0x8c979fb0UL, 0x77e59b2fUL, 0xd69d736dUL, 0xd7dbc1b6UL, 0x1abc1bc0UL, 0x688b88dcUL, 0xea97be3bUL, 0x46c96a11UL, 0xf2bb4a78UL, 0xafb871adUL, 0x900a126cUL, 0xb98f41b7UL, 0x2ac86570UL, 0xd072c862UL, 0xfb31a778UL, 0x6e255e53UL, 0xb25ff85bUL, 0xfc97523bUL, 0xcccf01d9UL, 0xbcb35c85UL, 0xa5c00720UL, 0x6dcf5552UL, 0xf6c24c8UL, 0x73285441UL, 0xe2fcfe96UL, 0x57dd13d8UL, 0x9d40ec9cUL, 0x2a5e552bUL, 0x3ff55d35UL, 0x93b63317UL, 0xb88fa1eUL},
};

static short f0(unsigned char a0, unsigned long a1, long a2);
static signed char f1(signed char a0, short a1, unsigned short a2);
static unsigned long f2(unsigned char a0, unsigned long a1, unsigned long a2);
static long f3(signed char a0, unsigned long a1, short a2);
static unsigned short f4(unsigned long a0, unsigned char a1, unsigned short a2);
static unsigned short f5(unsigned char a0, unsigned short a1, unsigned char a2);
static signed char f6(unsigned char a0, signed char a1, long a2);
static unsigned short f7(signed char a0, unsigned long a1, signed char a2);

static short f0(unsigned char a0, unsigned long a1, long a2)
{
    unsigned short v0 = (unsigned short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    a2 = (long)(a0);
    if (((unsigned char)(((unsigned char)(a0) | (unsigned char)(a2))) | (unsigned char)(((unsigned long)(t_s8[(t_s32[(((unsigned short)(a2) >> ((t_u8[(((unsigned char)(v0) % ((unsigned char)(t_u16[(((unsigned short)(a1) << ((g_s16[0]) & 15))) & 3]) | 1))) & 3]) & 15))) & 3]) & 3]) ^ (unsigned long)((*p_u32)))))) {
        (*p_u32) = (unsigned long)(((t_s32[(g_s16[1]) & 3]) || (((unsigned long)(((unsigned char)(0xffffffffUL) ^ (unsigned char)(1))) << ((255) & 31)))));
        t_u16[(((short)(t_s8[(((signed char)(255) != (short)((*p_u8)))) & 3]) <= (long)(v0))) & 3] = (unsigned short)(((unsigned char)(((unsigned long)(((unsigned char)(5) + (unsigned char)(a0))) == (long)(0x12345UL))) / ((unsigned char)(((signed char)(((unsigned short)(a0) & (unsigned short)(a2))))) | 1)));
    } else {
        p_u8 = &t_u8[(((unsigned char)((*p_u8)) * (unsigned char)(v0))) & 3];
    }
    g_s32[3] = (long)(a0);
    g_u32[0] &= (unsigned long)(((unsigned char)(t_s16[(((unsigned char)(a0) | (unsigned char)(4660))) & 3]) & (unsigned char)(((unsigned short)(0x10000UL) | (unsigned short)(t_s8[(((unsigned short)(t_s16[(((unsigned short)(0x80000000UL) / ((unsigned short)(t_s8[(t_u32[(((t_u16[(v0) & 3]) || (127))) & 3]) & 3]) | 1))) & 3]) << ((g_s16[3]) & 15))) & 3])))));
    (*p_u32) = (unsigned long)((!(unsigned long)(((unsigned short)(((short)(0xdeadbeefUL) >> ((t_s32[(((unsigned char)(g_s32[0]) + (unsigned char)(a2))) & 3]) & 15))) - (unsigned short)(((unsigned short)(a0) | (unsigned short)((*p_u16))))))));
    g_s8[2] = (signed char)(g_s16[1]);
    g_u16[1] = (unsigned short)(((unsigned short)(((unsigned char)((*p_u8)) / ((unsigned char)(7) | 1)))));
    return (short)(((unsigned long)(((signed char)((((*p_u16)) || (g_s16[1]))) >> ((t_s8[(((unsigned long)(g_u8[1]) << ((256) & 31))) & 3]) & 7))) == (unsigned long)(t_s8[(((unsigned char)((*p_u8)) ^ (unsigned char)(a2))) & 3])));
}

static signed char f1(signed char a0, short a1, unsigned short a2)
{
    signed char v0 = (signed char)7;
    long v1 = (long)5;
    unsigned char v2 = (unsigned char)127;
    unsigned char i1, i2, i3, i4;
    (void)f0(a1, ((unsigned long)(a2) << ((v2) & 31)), g_u16[2]);
    for (i1 = 0; i1 < 2; i1++) {
        a0 = (signed char)(((short)(g_s16[2]) < (short)(255)));
        g_u16[2] = (unsigned short)(((unsigned short)(((((unsigned short)(0xdeadbeefUL) * (unsigned short)((*p_u32)))) && (((unsigned long)((*p_u8)) >> ((v2) & 31))))) >> ((((unsigned char)(a0) | (unsigned char)(((signed char)(v0) < (signed char)(v0))))) & 15)));
        (*p_u16) = (unsigned short)(t_u8[(((unsigned char)((*p_u8)))) & 3]);
    }
    t_s16[(a1) & 3] = (short)(v2);
    v0 = (signed char)((unsigned char)v0 + (unsigned char)(((signed char)(((unsigned short)(0x8000U) << (((*p_u8)) & 15))))));
    v2 = (unsigned char)(((((((unsigned char)((*p_u8)) & (unsigned char)(v1))) && (f0(t_s8[(((unsigned long)(t_u32[(t_s32[(((v0) ? (0x80000000UL) : (127))) & 3]) & 3]))) & 3], g_s32[3], a1)))) ? (a0) : (((unsigned short)(((unsigned char)(a1) / ((unsigned char)((*p_u32)) | 1))) % ((unsigned short)(((signed char)(t_u8[((!(unsigned char)(g_u16[0]))) & 3]))) | 1)))));
    return (signed char)(((short)(((unsigned short)(t_s16[(4660) & 3]) % ((unsigned short)(((signed char)(v2) >= (long)(g_s8[3]))) | 1))) >> ((((((unsigned char)(0xdeadbeefUL) - (unsigned char)(32767))) ? (v1) : (((unsigned long)(g_s32[0]) | (unsigned long)(a1))))) & 15)));
}

static unsigned long f2(unsigned char a0, unsigned long a1, unsigned long a2)
{
    long v0 = (long)0xdeadbeefUL;
    signed char v1 = (signed char)3;
    unsigned char v2 = (unsigned char)256;
    long v3 = (long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        if (((unsigned long)(2) >> ((((unsigned short)(t_s32[(((a1) || (g_s16[0]))) & 3]) % ((unsigned short)(0x8000U) | 1))) & 31))) {
            (*p_u8) = (unsigned char)(((short)(((unsigned short)(g_u32[2]))) == (signed char)(((unsigned long)(v3) + (unsigned long)(((unsigned char)((*p_u8)) < (unsigned short)(v0)))))));
        } else {
            t_s16[(((unsigned char)(g_s16[0]) ^ (unsigned char)(a2))) & 3] = (short)(((unsigned long)(((short)(((unsigned char)(v0))))) > (signed char)(((unsigned long)(((unsigned long)(v1)))))));
        }
    }
    for (i1 = 0; i1 < 5; i1++) {
        if (((unsigned char)(((t_s8[(((unsigned long)((*p_u8)) != (unsigned long)(a1))) & 3]) || (t_s32[(g_u16[2]) & 3]))) & (unsigned char)(((unsigned long)(t_s16[(((unsigned short)(t_s8[(((unsigned short)(5) == (unsigned short)(0xffffU))) & 3]) / ((unsigned short)(t_u8[(((unsigned long)(4660) & (unsigned long)(a1))) & 3]) | 1))) & 3]) != (signed char)(a1))))) {
            g_u8[2] = (unsigned char)(((signed char)(((unsigned long)(((unsigned long)(5) << ((t_s16[(((unsigned long)(t_s32[(((unsigned char)(g_u8[2]) | (unsigned char)(v2))) & 3]))) & 3]) & 31))) << ((v1) & 31)))));
            g_s16[2] = (short)(0xffffU);
            v2 = (unsigned char)(((unsigned long)(0x80000000UL) | (unsigned long)(t_s16[(v0) & 3])));
        } else {
            g_s32[2] = (long)(((signed char)(g_s8[3])));
        }
        (void)f0(((unsigned short)(4660) + (unsigned short)(1)), ((g_u16[0]) ? (a2) : (g_s8[3])), ((signed char)((*p_u8))));
        v0 = (long)(((((unsigned short)(f0(3, 7, 0xffffffffUL)) * (unsigned short)(t_s32[(((v1) || (4660))) & 3]))) ? (((unsigned short)(((unsigned long)(a2) + (unsigned long)(t_s16[(((signed char)(3) >> ((t_s8[(((unsigned short)(t_s16[(((unsigned short)(0x12345UL) ^ (unsigned short)(v2))) & 3]) - (unsigned short)((*p_u32)))) & 3]) & 7))) & 3]))) & (unsigned short)(g_s8[2]))) : (((unsigned long)(((unsigned long)(255) << ((0x12345UL) & 31))) != (short)(((unsigned char)((*p_u16)) / ((unsigned char)(g_s32[1]) | 1)))))));
    }
    t_u8[(t_s8[(((short)(t_u8[(((long)(t_u16[(f1(0xffffU, 0x10000UL, t_u32[(((unsigned long)(a2) ^ (unsigned long)(0x8000U))) & 3])) & 3]) == (unsigned char)(v2))) & 3]) >> ((v1) & 15))) & 3]) & 3] = (unsigned char)(((unsigned char)(0xffffU) >> ((a2) & 7)));
    for (i1 = 0; i1 < 1; i1++) {
        t_u8[(((unsigned char)(a0) | (unsigned char)(4660))) & 3] += (unsigned char)(a1);
    }
    return (unsigned long)(t_u32[(((unsigned short)(256) / ((unsigned short)(t_u32[(g_s32[1]) & 3]) | 1))) & 3]);
}

static long f3(signed char a0, unsigned long a1, short a2)
{
    signed char v0 = (signed char)5;
    unsigned long v1 = (unsigned long)0xffffffffUL;
    short v2 = (short)0x10000UL;
    unsigned char i1, i2, i3, i4;
    t_s16[(f2(t_s16[(((unsigned short)(g_s8[3]) << ((0) & 15))) & 3], g_u32[3], v2)) & 3] = (short)(((short)(0x8000U) < (signed char)((((~(unsigned short)(t_s32[(((unsigned char)(t_s16[(((signed char)(v2))) & 3]) % ((unsigned char)(a1) | 1))) & 3]))) || (((unsigned char)(t_u16[(((unsigned long)(a0) << ((a2) & 31))) & 3]) ^ (unsigned char)(5)))))));
    g_s8[2] = (signed char)((unsigned char)g_s8[2] | (unsigned char)(f1(((signed char)(g_u8[2]) != (long)(t_s16[(((unsigned long)(t_u32[(((unsigned long)(7) & (unsigned long)(g_u16[2]))) & 3]) & (unsigned long)(0x7fffffffUL))) & 3])), ((short)((*p_u32)) >> ((t_u16[(t_s8[((-(unsigned char)(t_s8[(((unsigned short)(v0) / ((unsigned short)(5) | 1))) & 3]))) & 3]) & 3]) & 15)), ((unsigned long)(g_u32[3]) & (unsigned long)(a0)))));
    if (g_u16[2]) {
        a0 = (signed char)(((((unsigned short)(((t_s8[(f1(v2, v2, 2)) & 3]) ? (g_u8[1]) : (t_u8[(((t_u16[(((unsigned long)(v0) & (unsigned long)(0x8000U))) & 3]) || (128))) & 3]))) * (unsigned short)(f1((*p_u32), t_s8[(t_s16[(((unsigned short)(a1) * (unsigned short)(a2))) & 3]) & 3], g_u16[2])))) && (f1(v1, ((unsigned long)(t_u8[(127) & 3]) + (unsigned long)(0x8000U)), f1(a2, 0xffffU, g_u16[3])))));
        if (((unsigned char)(((unsigned char)(a0) << ((g_s16[1]) & 7))) <= (short)(((g_u16[3]) && (5))))) {
            g_u16[0] = (unsigned short)(((long)(((short)(((unsigned long)(g_u32[3]) ^ (unsigned long)(v2))) >= (unsigned long)(((unsigned short)(t_u16[(t_u8[(((unsigned long)(v1) & (unsigned long)(0x7fffffffUL))) & 3]) & 3]) | (unsigned short)(5))))) >> ((((unsigned long)(((unsigned char)((*p_u16)) + (unsigned char)(g_s32[0]))) + (unsigned long)(((short)(32767) >> ((g_u8[1]) & 15))))) & 31)));
        } else {
            a1 = (unsigned long)((~(unsigned short)((*p_u8))));
        }
        t_s16[(((unsigned char)((*p_u16)) ^ (unsigned char)(t_s32[(((unsigned char)(g_u8[0]) ^ (unsigned char)((*p_u32)))) & 3]))) & 3] = (short)(0xffffU);
    } else {
        if (v2) {
            t_s16[(((unsigned char)((*p_u16)) - (unsigned char)(0xdeadbeefUL))) & 3] = (short)((-(unsigned long)((~(unsigned short)(((unsigned short)((*p_u16)) >= (unsigned long)(v2)))))));
            t_s8[(0x7fffffffUL) & 3] = (signed char)(((unsigned char)(g_u32[2]) <= (short)((((-(unsigned long)(a2))) ? (((unsigned short)(g_u8[0]) / ((unsigned short)(0x10000UL) | 1))) : (0xffffffffUL)))));
            g_s16[1] = (short)(((unsigned short)(((unsigned long)(((unsigned char)(t_s32[(((unsigned char)(2) - (unsigned char)(g_u16[1]))) & 3]) * (unsigned char)(0xffffU))) - (unsigned long)(((unsigned char)(g_s32[1]) != (unsigned char)(v2))))) * (unsigned short)(g_u32[0])));
        } else {
            a0 = (signed char)(v2);
            (*p_u8) = (unsigned char)(((unsigned char)(0x12345UL) | (unsigned char)(((((unsigned short)(t_u16[(g_s16[1]) & 3]) + (unsigned short)(t_u8[(((short)(0xffffffffUL))) & 3]))) || (v1)))));
        }
    }
    return (long)(((unsigned short)(((unsigned short)(((long)(0))) * (unsigned short)(g_u16[3])))));
}

static unsigned short f4(unsigned long a0, unsigned char a1, unsigned short a2)
{
    short v0 = (short)7;
    unsigned char v1 = (unsigned char)0xffffffffUL;
    short v2 = (short)0x10000UL;
    signed char v3 = (signed char)0x8000U;
    unsigned char i1, i2, i3, i4;
    if (((unsigned long)(((unsigned long)(0) ^ (unsigned long)(a0))) - (unsigned long)(v2))) {
        for (i2 = 0; i2 < 4; i2++) {
            (*p_u8) = (unsigned char)(((unsigned short)(((unsigned short)(((v1) || (t_s8[(((long)(t_s32[(f2(g_s16[3], g_s16[1], v3)) & 3]) >> ((0x80000000UL) & 31))) & 3]))) >> ((((unsigned char)(t_u16[(((unsigned char)(g_s8[2]) >> ((4660) & 7))) & 3]) << ((t_s32[(127) & 3]) & 7))) & 15))) - (unsigned short)(((unsigned short)(((g_u32[2]) || (t_s8[(((unsigned short)(a1) | (unsigned short)(t_s16[(((unsigned long)(5) - (unsigned long)(v2))) & 3]))) & 3])))))));
            a1 = (unsigned char)(((unsigned long)(255) >> ((f1((*p_u16), (((*p_u16)) || (0x12345UL)), ((unsigned long)(0x80000000UL) < (long)(g_s16[3])))) & 31)));
            v1 = (unsigned char)(((((((unsigned short)((*p_u8)) >> ((v1) & 15))) ? (((unsigned short)(v2) >> ((v0) & 15))) : (((signed char)(0xffffffffUL) >> ((32767) & 7))))) ? (v3) : (((((unsigned char)(256) << ((a0) & 7))) ? (((unsigned char)(g_u8[1]))) : (((t_u32[(((short)(128) >> (((*p_u16)) & 15))) & 3]) ? (g_s16[0]) : (g_s8[1])))))));
        }
    } else {
        a2 = (unsigned short)(((unsigned char)((-(unsigned short)(((unsigned char)(g_s8[0]) / ((unsigned char)(t_u32[(((unsigned char)(t_s16[(((unsigned short)(g_s8[3]) & (unsigned short)(t_u32[(((unsigned char)((*p_u8)) << ((v2) & 7))) & 3]))) & 3]) >> ((0xffffU) & 7))) & 3]) | 1))))) | (unsigned char)(((long)(((short)(g_s16[0]) >> (((*p_u16)) & 15))) != (short)(g_s32[0])))));
        p_u8 = &t_u8[(((unsigned long)(t_s16[(f2(t_s32[(f3(t_u16[(t_s32[(((unsigned short)(v1) << ((a2) & 15))) & 3]) & 3], t_s8[(v0) & 3], t_s32[(((unsigned short)(0x7fffffffUL) * (unsigned short)(v0))) & 3])) & 3], 0xffffU, 256)) & 3]) | (unsigned long)(a1))) & 3];
    }
    (void)f1(((unsigned char)(t_u16[(g_s32[0]) & 3]) < (short)(g_s16[0])), ((unsigned char)(a0) | (unsigned char)(g_u32[3])), ((unsigned short)(g_s16[2]) + (unsigned short)(v1)));
    (void)f0(((a2) && (g_s32[0])), (((*p_u16)) ? (3) : (t_s32[(f3(t_s16[(((unsigned char)(v0) % ((unsigned char)(0x10000UL) | 1))) & 3], a1, t_u16[(((unsigned long)(t_s16[(((unsigned char)(v1) ^ (unsigned char)(t_u8[(255) & 3]))) & 3]) ^ (unsigned long)((*p_u32)))) & 3])) & 3])), ((unsigned char)(g_u32[0]) | (unsigned char)(0x7fffffffUL)));
    g_u16[0] = (unsigned short)(((unsigned short)(((unsigned char)((~(unsigned char)(255))))) == (unsigned char)(1)));
    (*p_u32) = (unsigned long)(0x7fffffffUL);
    return (unsigned short)(t_s8[(((unsigned char)(a0) >> ((a1) & 7))) & 3]);
}

static unsigned short f5(unsigned char a0, unsigned short a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)5;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = (unsigned long)(g_s8[3]);
    for (i1 = 0; i1 < 2; i1++) {
        v0 = (unsigned long)(((unsigned long)(f4(((unsigned short)(128) & (unsigned short)(t_u32[(t_u8[(f4(g_s32[0], 1, g_u32[2])) & 3]) & 3])), ((unsigned char)(a2) == (short)(a1)), ((unsigned short)(g_u8[3]) / ((unsigned short)(0xdeadbeefUL) | 1)))) | (unsigned long)(((unsigned long)(a1) << ((((a2) || (g_u16[2]))) & 31)))));
        v0 = (unsigned long)(((((signed char)(((signed char)((*p_u8)))) >> ((5) & 7))) && ((*p_u8))));
    }
    a0 = (unsigned char)(t_s8[(f1((*p_u8), a0, 32767)) & 3]);
    (*p_u16) = (unsigned short)(((2) || (a2)));
    v0 -= (unsigned long)(t_u8[(((unsigned char)(g_s16[2]))) & 3]);
    if (((unsigned short)(((g_s16[3]) ? ((*p_u16)) : (v0))))) {
        a0 = (unsigned char)(1);
    } else {
        (void)f1(((unsigned long)(a0) >> ((a1) & 31)), ((unsigned char)(t_u16[(((unsigned short)(a1) ^ (unsigned short)(1))) & 3]) & (unsigned char)(g_u16[1])), ((unsigned short)(128) / ((unsigned short)(g_u16[2]) | 1)));
    }
    return (unsigned short)(((signed char)(t_u16[(((g_s8[1]) ? (a0) : (g_s8[0]))) & 3]) >> ((f1(((signed char)(t_u8[(32767) & 3])), ((a2) ? (t_u16[(((unsigned long)(a0) + (unsigned long)(256))) & 3]) : (127)), g_u32[3])) & 7)));
}

static signed char f6(unsigned char a0, signed char a1, long a2)
{
    long v0 = (long)0xffffU;
    signed char v1 = (signed char)127;
    signed char v2 = (signed char)127;
    unsigned long v3 = (unsigned long)2;
    unsigned char i1, i2, i3, i4;
    p_u8 = &t_u8[(((unsigned short)(0x10000UL) >> ((0) & 15))) & 3];
    v0 = (long)((unsigned long)v0 - (unsigned long)(g_s32[3]));
    t_s32[(((unsigned char)(t_s8[(((unsigned long)(g_s32[0]) >> ((v0) & 31))) & 3]) & (unsigned char)(5))) & 3] = (long)((unsigned long)t_s32[(((unsigned char)(t_s8[(((unsigned long)(g_s32[0]) >> ((v0) & 31))) & 3]) & (unsigned char)(5))) & 3] + (unsigned long)(g_u32[2]));
    (void)f4(((unsigned char)(t_s32[(7) & 3]) % ((unsigned char)(t_u16[(2) & 3]) | 1)), t_s32[(((unsigned long)(g_s32[0]) - (unsigned long)(t_s32[(((signed char)((*p_u16)))) & 3]))) & 3], ((unsigned short)(v1) >> ((v0) & 15)));
    g_u32[0] = (unsigned long)(((unsigned char)(((signed char)(((unsigned short)(v1) * (unsigned short)(g_s16[3]))) >> ((f5(g_u8[0], t_s16[(((unsigned short)(0xffffffffUL))) & 3], t_s8[(f4(32767, 0x80000000UL, t_s16[(((unsigned short)(g_u8[1]) | (unsigned short)(a2))) & 3])) & 3])) & 7))) >> ((((unsigned char)(((unsigned char)(g_u32[0]) ^ (unsigned char)(1))) >= (signed char)(((unsigned long)(g_s8[1]) >> ((0x80000000UL) & 31))))) & 7)));
    t_u16[(((unsigned short)(v3) | (unsigned short)(3))) & 3] = (unsigned short)(((unsigned char)(255) | (unsigned char)(((unsigned char)(((unsigned short)(5) + (unsigned short)(t_s8[(f0((*p_u16), 0x12345UL, a1)) & 3]))) + (unsigned char)(((unsigned long)(g_s16[0]) & (unsigned long)(t_u8[(((a0) && (g_u32[2]))) & 3])))))));
    a1 = (signed char)((unsigned char)a1 | (unsigned char)(f3(((v0) && (a2)), 0xdeadbeefUL, ((unsigned short)(v1) >= (short)(t_s16[(((short)((*p_u16)) >= (short)((*p_u32)))) & 3])))));
    return (signed char)(((((signed char)(f1(a0, (*p_u8), v0)))) ? (((unsigned long)(((signed char)(0xdeadbeefUL))) << ((t_s8[(((unsigned char)((*p_u8)) << ((0xffffU) & 7))) & 3]) & 31))) : (((long)(t_s8[(((unsigned short)(g_u32[0]) % ((unsigned short)(t_u16[(((unsigned char)(g_u8[3]) ^ (unsigned char)(0xffffffffUL))) & 3]) | 1))) & 3]) >> ((((unsigned long)(v2))) & 31)))));
}

static unsigned short f7(signed char a0, unsigned long a1, signed char a2)
{
    long v0 = (long)2;
    signed char v1 = (signed char)127;
    unsigned char v2 = (unsigned char)1;
    long v3 = (long)0;
    unsigned char i1, i2, i3, i4;
    t_s8[(((unsigned char)(t_u8[(((unsigned long)(g_s32[1]) < (long)(v3))) & 3]) + (unsigned char)(v0))) & 3] = (signed char)(32767);
    g_s32[3] = (long)(t_u32[(((unsigned short)(0x10000UL) % ((unsigned short)(t_u8[(((short)(0xffffffffUL))) & 3]) | 1))) & 3]);
    t_u32[(((unsigned short)((*p_u16)) >> ((t_s8[(t_u8[(((unsigned short)(v0) >> (((*p_u32)) & 15))) & 3]) & 3]) & 15))) & 3] = (unsigned long)(((((long)(((short)((*p_u8)) >> ((g_u8[1]) & 15))))) ? (t_s16[(((unsigned short)(g_s8[1]) != (signed char)(v1))) & 3]) : ((*p_u32))));
    g_u16[1] = (unsigned short)(((short)(((unsigned short)(((g_u16[0]) ? (g_u8[3]) : (a1))) ^ (unsigned short)(((unsigned char)(g_u8[1]) ^ (unsigned char)(256)))))));
    a0 = (signed char)((unsigned char)a0 | (unsigned char)(((unsigned char)(((long)(v1) < (unsigned char)(v3))) * (unsigned char)(((unsigned char)(a0))))));
    for (i1 = 0; i1 < 2; i1++) {
        (*p_u8) += (unsigned char)(((signed char)(((unsigned long)(t_u16[(((long)(v1) >> ((0x8000U) & 31))) & 3]))) < (unsigned char)(g_s8[0])));
    }
    g_s32[0] = (long)(g_u16[1]);
    return (unsigned short)(((unsigned char)(((((unsigned char)(t_s32[(((long)((*p_u8)) >> ((256) & 31))) & 3]) ^ (unsigned char)(4660))) ? (((unsigned short)(3) & (unsigned short)(g_u16[1]))) : (((a2) && (v0)))))));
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
        p_u8 = t_u8; p_u16 = t_u16; p_u32 = t_u32;
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (unsigned long)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (short)fz_in[j][4], (unsigned short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (unsigned long)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned long)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (unsigned char)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned char)fz_in[j][15], (unsigned short)fz_in[j][16], (unsigned char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned char)fz_in[j][18], (signed char)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((signed char)fz_in[j][21], (unsigned long)fz_in[j][22], (signed char)fz_in[j][23]);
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

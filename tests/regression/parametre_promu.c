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
unsigned long fz_res[40];
unsigned long fz_emp[40];
unsigned char fz_fait;

static const unsigned long fz_in[4][30] = {
    {0xeba1UL, 0x80002704UL, 0x104c5UL, 0x7d1cUL, 0xdd93UL, 0xf6d2UL, 0xb267UL, 0x1e145UL, 0x7857UL, 0x1e81UL, 0x1a9cUL, 0x10d1UL, 0x9307UL, 0xc020UL, 0xa07UL, 0xffff1eadUL, 0xb5c3UL, 0xccbfUL, 0x1feefUL, 0xa3e7UL, 0xdeadc880UL, 0xffff62e0UL, 0x3009UL, 0x2edcUL, 0xdafaUL, 0x199a4UL, 0xcd32UL, 0x8000a2c5UL, 0x18d07UL, 0x9b73UL},
    {0x3900UL, 0x206cUL, 0xdead01e5UL, 0xf8faUL, 0xdff0UL, 0x1dcc9UL, 0x3afaUL, 0x3bf3UL, 0x80002790UL, 0x4a23UL, 0x800091a1UL, 0x503UL, 0x137b4UL, 0xffffe21eUL, 0x7fffb31eUL, 0x80003f61UL, 0xb3c5UL, 0x4006UL, 0xa6e7UL, 0x67bbUL, 0xca18UL, 0xa337UL, 0xe102UL, 0x3783UL, 0x7fff397fUL, 0x7fffb120UL, 0xc7e7UL, 0xffff12f8UL, 0x8d8aUL, 0x36a4UL},
    {0xbf9dUL, 0xb55eUL, 0x7fff7fb3UL, 0x3f36UL, 0xb63aUL, 0x9d40UL, 0x6927UL, 0x7877UL, 0x4fd6UL, 0x114a5UL, 0x7fff8605UL, 0x2782UL, 0x40c5UL, 0x17155UL, 0x800036ffUL, 0x7fff00c2UL, 0x1b78UL, 0x16d72UL, 0x1675aUL, 0x80009729UL, 0x80000bfcUL, 0xa509UL, 0x5ccaUL, 0xe309UL, 0xe5e3UL, 0x14f71UL, 0x19a6bUL, 0xdead14eeUL, 0x8000c753UL, 0x8000435dUL},
    {0xcc63UL, 0xcb0aUL, 0x1b9d2UL, 0x3f90UL, 0x8000d93fUL, 0xe102UL, 0x7fffcfe4UL, 0xd03aUL, 0xe1d9UL, 0x428fUL, 0x55f6UL, 0x2ddfUL, 0x76cUL, 0x156fbUL, 0x9921UL, 0xdeade351UL, 0x7fffe557UL, 0xb319UL, 0xdead2c51UL, 0xffff724bUL, 0x2e95UL, 0x7eb2UL, 0x77d0UL, 0x9146UL, 0x7bfcUL, 0xc9f8UL, 0x9536UL, 0x16f2fUL, 0x5f73UL, 0xd0d6UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x67b4e9f7UL, 0x32362531UL, 0xe419b508UL, 0xa4154c9eUL, 0xba43a5c7UL, 0x3efb38c7UL, 0xa2f9896bUL, 0xd4fc5daeUL, 0xb620b8c3UL, 0xab8c8ef6UL, 0x96e3c01eUL, 0xcf6ff65dUL, 0xa7362247UL, 0xe6bce211UL, 0xd4a44234UL, 0xcc8cfac4UL, 0xef21af1dUL, 0x1ec63ad6UL, 0xb3ad0c56UL, 0xe438888cUL, 0x1cefc52bUL, 0xb0f3cdc6UL, 0x9731927bUL, 0x578e03c3UL, 0x8d66953aUL, 0x7a631512UL, 0x47c53ae9UL, 0x5e00f1dfUL, 0xa9da8341UL, 0xfd9915bbUL, 0x9dbef560UL, 0xb713b5f1UL, 0x485c9917UL, 0x78be8939UL, 0xa2b26336UL, 0xc8aedb25UL, 0xa33b7411UL, 0x3bf55c0dUL, 0xfa0a654cUL, 0xf40b2d80UL, 0xfa887220UL, 0x3abd4334UL, 0x6a429edfUL, 0x8220e6a0UL, 0x4e7ec9bdUL, 0x616b2f55UL, 0x8d700b1fUL, 0x61f98191UL},
    {0x953ba32fUL, 0xd1ca2e5fUL, 0xa9e91e81UL, 0x813c0ae8UL, 0xecf837d2UL, 0x6e7150f4UL, 0x5382e9d2UL, 0xcc3c754fUL, 0x9b4f2059UL, 0xbf1b7e2fUL, 0x946f1dc0UL, 0xea78ba80UL, 0x5ac980e1UL, 0x6ab480e1UL, 0x80ec59d6UL, 0x72e586baUL, 0x4d2d99cfUL, 0x928ac851UL, 0xb92ab3d5UL, 0xc2fef9b2UL, 0x4f2f29c8UL, 0x6a715562UL, 0xdd9550e2UL, 0x67ac2b58UL, 0xaca53f3cUL, 0xf47e49eUL, 0x5fc54e5fUL, 0x971d1e49UL, 0x28e559b0UL, 0x359f6180UL, 0x33874f22UL, 0xe4d32a04UL, 0x71d81582UL, 0x64eff0feUL, 0x689fdee3UL, 0xe5052128UL, 0x644436ecUL, 0x8badca15UL, 0x7e5f96fbUL, 0xace7f25bUL, 0xda0ac376UL, 0xa6df1872UL, 0xe0b733e7UL, 0x38d55574UL, 0xbbc86a60UL, 0x38587d3aUL, 0xfb845817UL, 0xd5c8b296UL},
    {0x44151683UL, 0x1ee3ec5eUL, 0xfb56f6ddUL, 0xa8acb61eUL, 0x6327d76bUL, 0xd6eb8630UL, 0xf6f2f3b8UL, 0x3e5bff42UL, 0x372bbc6fUL, 0x35a8dcc0UL, 0x45bc0565UL, 0xea52682aUL, 0x2ea2fd23UL, 0xc51f2e52UL, 0xe135b810UL, 0x7988189cUL, 0x22457a48UL, 0xdb4a56cdUL, 0x2593e54dUL, 0xced12571UL, 0xf51c9ca0UL, 0xf10f21afUL, 0xa291f9b1UL, 0x4540622aUL, 0xc584a949UL, 0x8e7e0305UL, 0x2d17b9f7UL, 0xaa58d62aUL, 0x58dff588UL, 0x179fbd6UL, 0x1852c263UL, 0xac5f01e5UL, 0x121821b6UL, 0xb8c48ef2UL, 0x45006e16UL, 0xf28aed12UL, 0x2fde2bcaUL, 0xbea506eeUL, 0xb1e07ae0UL, 0x4808c957UL, 0xfd8750e7UL, 0xbcc57226UL, 0x49e9190fUL, 0x4a069016UL, 0xce53064bUL, 0xe42f037eUL, 0x5b6a81a9UL, 0xf69e7e6dUL},
    {0xef378620UL, 0xcd0bf8a3UL, 0xf75f3696UL, 0xfdd95bf1UL, 0x3e6c19d5UL, 0xf4897d28UL, 0xfc555315UL, 0xd30f0bfUL, 0xbda24592UL, 0x3ccbfffeUL, 0x4bd1ee9eUL, 0x8aef9349UL, 0xeb1e51feUL, 0x375bb5a9UL, 0xa7c45eabUL, 0xee4b5f40UL, 0x1df6b3ceUL, 0x436b6813UL, 0x8e215ec4UL, 0xb56a6a84UL, 0xa61e93d3UL, 0xb33f3278UL, 0x85a806baUL, 0x66a2a1b6UL, 0xeea0fd10UL, 0xa2cd9c38UL, 0xb0d292f7UL, 0x141e2f4aUL, 0x3c7dde2aUL, 0xe0fef9e5UL, 0x9b37e313UL, 0x9ee93a91UL, 0xdfb1b81UL, 0x87c9ea0aUL, 0xb0af5363UL, 0x7b99bc4fUL, 0x6a9f5a26UL, 0x8e78f85cUL, 0x3faf019bUL, 0xdf361bf6UL, 0xafdb7497UL, 0xec071fe2UL, 0xcba87d0UL, 0x3fe8772cUL, 0x448472ffUL, 0xfd16bb84UL, 0xb5a4e712UL, 0x613fd7ddUL},
};

static unsigned long f0(short a0, signed char a1, short a2);
static signed char f1(unsigned short a0, short a1, unsigned long a2);
static unsigned long f2(short a0, unsigned char a1, short a2);
static short f3(short a0, long a1, signed char a2);
static short f4(unsigned long a0, short a1, unsigned short a2);
static signed char f5(signed char a0, unsigned char a1, signed char a2);
static unsigned char f6(unsigned short a0, long a1, unsigned char a2);
static short f7(unsigned char a0, short a1, short a2);
static unsigned short f8(long a0, unsigned long a1, long a2);
static unsigned char f9(signed char a0, unsigned char a1, long a2);

static unsigned long f0(short a0, signed char a1, short a2)
{
    unsigned long v0 = (unsigned long)255;
    unsigned char i1, i2, i3, i4;
    a1 = (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u8)) >> 2) & 15) << 8) + (((unsigned short)(((long)(g_s8[3]) >> ((g_u32[2]) & 31))) >> 2) & 255)]);
    t_s32[(((a2) ? (a0) : (g_u32[2]))) & 3] = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((128) ? (t_s8[(g_s8[0]) & 3]) : (t_s16[(((short)((*p_u8)) >> ((a1) & 15))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)((*p_u32)) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((long)(a0) <= (long)(a0))) >> 2) & 255)]);
    if (((signed char)(v0))) {
        g_u16[2] = (unsigned short)(((unsigned long)(((short)(a1) != (signed char)(t_s32[(v0) & 3]))) + (unsigned long)(a2)));
    } else {
        t_u32[(128) & 3] = (unsigned long)(((signed char)(a0) >> ((((short)(g_s16[0]) >> ((0xffffffffUL) & 15))) & 7)));
    }
    return (unsigned long)(((long)(v0) >> ((t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(g_u32[3]))) >> 2) & 15) << 8) + (((unsigned short)(a2) >> 2) & 255)]) & 3]) & 31)));
}

static signed char f1(unsigned short a0, short a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)0;
    unsigned char i1, i2, i3, i4;
    return (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u32)) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(128) >> 2) & 15) << 8) + (((unsigned short)(((short)((*p_u32)))) >> 2) & 255)]) >> 2) & 255)]);
}

static unsigned long f2(short a0, unsigned char a1, short a2)
{
    unsigned short v0 = (unsigned short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (a2 == 0) return g_s8[2];
    a2 = (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(v0) & (unsigned long)(256))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_u16[2]) / ((unsigned char)(0x10000UL) | 1))) >> 2) & 255)]);
    if (((unsigned char)(a1))) {
        g_u32[1] = (unsigned long)((*p_u16));
    } else {
        g_s16[0] = (short)(t_s16[(((unsigned char)(g_u8[0]) & (unsigned char)(a2))) & 3]);
    }
    return (unsigned long)(((signed char)(t_u16[(0xdeadbeefUL) & 3])));
}

static short f3(short a0, long a1, signed char a2)
{
    short v0 = (short)0xffffU;
    unsigned char i1, i2, i3, i4;
    t_u16[(((unsigned long)(g_u32[0]) < (signed char)(g_u16[3]))) & 3] = (unsigned short)(v0);
    return (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u16)) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s32[0]) >> 2) & 15) << 8) + (((unsigned short)(t_u8[(((unsigned short)(1) * (unsigned short)(a2))) & 3]) >> 2) & 255)]) >> 2) & 255)]);
}

static short f4(unsigned long a0, short a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)5;
    unsigned char i1, i2, i3, i4;
    if (a1 == 1) return 128;
    return (short)(((long)(a2)));
}

static signed char f5(signed char a0, unsigned char a1, signed char a2)
{
    unsigned char v0 = (unsigned char)5;
    unsigned char i1, i2, i3, i4;
    if (a1 == 1) return 0;
    v0 = (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((1) ? (g_s8[2]) : (v0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(2) * (unsigned char)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s8[(((unsigned short)(t_u16[(((unsigned char)(g_s8[2]) & (unsigned char)(255))) & 3]) == (unsigned long)(a1))) & 3]) >> 2) & 15) << 8) + (((unsigned short)((-(unsigned char)(g_s16[1]))) >> 2) & 255)]) & 3]))) >> 2) & 255)]);
    if ((-(unsigned char)(2))) {
        a1 = (unsigned char)(((unsigned long)(((unsigned long)(a2))) ^ (unsigned long)(((t_u8[(g_u32[0]) & 3]) ? (a2) : (1)))));
    }
    return (signed char)(1);
}

static unsigned char f6(unsigned short a0, long a1, unsigned char a2)
{
    short v0 = (short)0x8000U;
    unsigned char i1, i2, i3, i4;
    if (((unsigned long)(g_u16[3]) >> ((g_u8[2]) & 31))) {
        g_s8[1] = (signed char)(t_s32[(((short)(7))) & 3]);
    }
    return (unsigned char)(((unsigned short)(a1) % ((unsigned short)(g_s16[2]) | 1)));
}

static short f7(unsigned char a0, short a1, short a2)
{
    unsigned char v0 = (unsigned char)0xffffffffUL;
    unsigned short v1 = (unsigned short)4660;
    long v2 = (long)7;
    unsigned char i1, i2, i3, i4;
    g_u32[0] &= (unsigned long)(f4(((unsigned short)((*p_u8)) >= (unsigned long)(g_u32[2])), ((unsigned long)(g_s16[2]) < (unsigned short)(g_u8[3])), ((unsigned short)(g_s16[1]) % ((unsigned short)(v0) | 1))));
    p_u32 = &t_u32[(f2(1, ((0xffffffffUL) ? (a1) : (a0)), 300)) & 3];
    a1 = (short)(f0(7, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(v0) - (unsigned char)(t_s32[(((unsigned short)(a2) >> (((*p_u8)) & 15))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)((*p_u16)) != (unsigned char)(255))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a2) << ((v2) & 15))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(v2) >> 2) & 255)], 0));
    for (i1 = 0; i1 < 1; i1++) {
        for (i2 = 0; i2 < 5; i2++) {
            (*p_u32) = (unsigned long)(((short)(((signed char)(v1) >> ((a0) & 7))) >> ((t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(t_u16[(((unsigned long)((*p_u32)) & (unsigned long)(t_s8[(v2) & 3]))) & 3]) - (unsigned char)(t_s16[(v1) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(255) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(v0) > (unsigned char)(0xffffU))) >> 2) & 255)]) >> 2) & 255)]) & 3]) & 15)));
            g_s32[2] = (long)(((unsigned char)(f5(((unsigned long)(t_s16[(((signed char)(v1) != (short)(g_s8[1]))) & 3]) > (unsigned long)(a2)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(t_u32[(((0x7fffffffUL) ? (g_s8[1]) : (g_s8[0]))) & 3]) >> ((t_s32[(((unsigned char)(g_s16[1]) % ((unsigned char)(0xffffffffUL) | 1))) & 3]) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)((*p_u16)) / ((unsigned short)(g_u8[0]) | 1))) >> 2) & 255)], 2)) | (unsigned char)(f0(((long)(t_s8[(256) & 3])), ((unsigned long)(a2) << ((2) & 31)), 3))));
        }
        p_u8 = &t_u8[(((unsigned short)(a1))) & 3];
        t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(g_s32[0]) > (unsigned char)(0x7fffffffUL))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a2) % ((unsigned char)(0xffffU) | 1))) >> 2) & 255)]) & 3] = (unsigned long)(g_s32[2]);
    }
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_s32[3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a0) ^ (unsigned short)(0x12345UL))) >> 2) & 255)]) {
        (void)f5(f4(3, 2, ((v1) && (g_s32[2]))), f5(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((~(unsigned char)(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((32767) ? (t_s16[(a1) & 3]) : (t_u8[(((unsigned char)(2) >= (long)(a0))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(0xffffffffUL) << ((g_u32[0]) & 31))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(a0) >> 2) & 255)]) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(128) >> ((t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(t_u8[(v2) & 3]) & (unsigned long)((*p_u8)))) >> 2) & 15) << 8) + (((unsigned short)(((t_s16[((!(unsigned char)(g_s32[3]))) & 3]) && (a0))) >> 2) & 255)]) & 3]) & 31))) >> 2) & 255)], 2, ((unsigned short)(g_s16[2]) + (unsigned short)((*p_u16)))), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(256) >> ((g_u8[0]) & 31))) >> 2) & 15) << 8) + (((unsigned short)(v0) >> 2) & 255)]);
    } else {
        (*p_u8) = (unsigned char)(f2(((unsigned long)(g_u8[2])), 0, ((unsigned char)(0xffffffffUL) - (unsigned char)(a1))));
    }
    return (short)((-(unsigned short)(f3(v1, g_u8[2], v1))));
}

static unsigned short f8(long a0, unsigned long a1, long a2)
{
    unsigned short v0 = (unsigned short)128;
    unsigned short v1 = (unsigned short)0xffffffffUL;
    unsigned short v2 = (unsigned short)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    if (32767) {
        for (i2 = 0; i2 < 2; i2++) {
            g_s16[2] = (short)(((unsigned long)(((short)(v2) >> ((t_s32[(f5(v1, (-(unsigned short)(v0)), (-(unsigned char)(g_s16[3])))) & 3]) & 15))) | (unsigned long)(0xffffffffUL)));
            a1 = (unsigned long)(127);
            (*p_u16) = (unsigned short)(((unsigned short)(f6(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u16[(((unsigned long)(g_u8[1]))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(3) & (unsigned short)((*p_u16)))) >> 2) & 15) << 8) + (((unsigned short)(((v0) && (t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((g_s32[0]) ? (0xffffffffUL) : (a2))) >> 2) & 15) << 8) + (((unsigned short)(((v1) ? (127) : (a2))) >> 2) & 255)]) & 3]))) >> 2) & 255)]) >> 2) & 255)], ((signed char)(g_s8[3]) >> ((127) & 7)), 0)) != (signed char)(f5(((unsigned char)(v0) >= (long)(g_u32[1])), 4660, ((unsigned long)(t_u16[(((unsigned short)((*p_u8)) & (unsigned short)(0))) & 3]) ^ (unsigned long)(g_u32[0]))))));
        }
    } else {
        a2 = (long)((unsigned long)a2 | (unsigned long)(((unsigned short)(((long)(g_u16[3]) < (unsigned short)(a0))) <= (unsigned short)(f4(7, 32768, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a2) % ((unsigned char)(t_s16[(((unsigned short)(a1) >> ((a0) & 15))) & 3]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(g_s8[3]))) >> 2) & 15) << 8) + (((unsigned short)(((long)(a1) >> ((v2) & 31))) >> 2) & 255)]) >> 2) & 255)])))));
    }
    v2 ^= (unsigned short)(f0(((unsigned char)((*p_u8))), g_u8[0], 0));
    g_s8[0] = (signed char)(f4(((unsigned long)(v0) ^ (unsigned long)(v1)), ((unsigned short)(t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(0xffffffffUL) ^ (unsigned short)(g_s8[0]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a0) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(2) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(v2) & (unsigned char)(g_u8[0]))) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(128) - (unsigned short)(v0))) >> 2) & 255)]) >> 2) & 255)]) & 3]) >> ((t_s8[(0x8000U) & 3]) & 15)), 2));
    g_s32[2] = (long)(((unsigned char)(t_s16[(a0) & 3]) >> ((a1) & 7)));
    return (unsigned short)(((unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(g_u32[1]))) >> 2) & 15) << 8) + (((unsigned short)(0xdeadbeefUL) >> 2) & 255)]) % ((unsigned char)(f5(((unsigned char)(a2)), 100, ((unsigned char)(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(127) >> ((256) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((short)(v0))) >> 2) & 255)]) & 3]) + (unsigned char)(g_u8[3])))) | 1)));
}

static unsigned char f9(signed char a0, unsigned char a1, long a2)
{
    short v0 = (short)0x10000UL;
    long v1 = (long)0x7fffffffUL;
    long v2 = (long)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    g_s16[3] = (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(t_u8[(((unsigned char)(v0) << ((a0) & 7))) & 3]) >> ((g_u8[2]) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(1))) >> 2) & 255)]);
    p_u32 = &t_u32[(f0(((unsigned char)(g_u8[1]) + (unsigned char)(t_u8[(((unsigned char)(t_s8[(((t_u16[(3) & 3]) && (g_u16[0]))) & 3]) % ((unsigned char)(v2) | 1))) & 3])), ((unsigned long)(t_s32[(((unsigned short)(t_u16[(((t_s16[(a1) & 3]) ? (a0) : (t_s16[(((unsigned short)(v2) * (unsigned short)(g_u8[2]))) & 3]))) & 3]))) & 3]) - (unsigned long)(g_u32[0])), (*p_u32))) & 3];
    return (unsigned char)(f4(3, t_s16[(((unsigned short)(t_s32[(5) & 3]) % ((unsigned short)(a0) | 1))) & 3], ((signed char)(0x7fffffffUL) >> ((a2) & 7))));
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
    for (j = 0; j < 40; j++) { fz_res[j] = 0UL; fz_emp[j] = 0UL; }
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
        fz_res[j * 10 + 0] = (unsigned long)f0((short)fz_in[j][0], (signed char)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (short)fz_in[j][4], (unsigned long)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((short)fz_in[j][6], (unsigned char)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((short)fz_in[j][9], (long)fz_in[j][10], (signed char)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (short)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (unsigned char)fz_in[j][16], (signed char)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (long)fz_in[j][19], (unsigned char)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (short)fz_in[j][22], (short)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((long)fz_in[j][24], (unsigned long)fz_in[j][25], (long)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((signed char)fz_in[j][27], (unsigned char)fz_in[j][28], (long)fz_in[j][29]);
        fz_emp[j * 10 + 9] = fz_empreinte();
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

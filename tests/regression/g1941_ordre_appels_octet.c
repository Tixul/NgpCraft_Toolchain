/* Genere par scripts/fuzz/gen.py, ne pas editer. */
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
    {0x7546UL, 0xfb02UL, 0xc744UL, 0xdead34b9UL, 0xdc26UL, 0xffffdd6bUL, 0xd746UL, 0xfb41UL, 0x46c1UL, 0x7fff47d1UL, 0xa2deUL, 0x4065UL, 0xc892UL, 0x80007e40UL, 0xb290UL, 0x7fff0c97UL, 0x3857UL, 0xdeadebb1UL, 0x8000fd30UL, 0x5470UL, 0x1eabcUL, 0xdead4139UL, 0x3f58UL, 0x1ec24UL},
    {0xa267UL, 0x5b27UL, 0xffff5e39UL, 0x45edUL, 0x810cUL, 0xb768UL, 0x65feUL, 0xb29fUL, 0xcaf4UL, 0xc306UL, 0x1977UL, 0x8034UL, 0xda16UL, 0xace0UL, 0xaaceUL, 0xe7e7UL, 0xff86UL, 0x83e4UL, 0x1e0fUL, 0x39a5UL, 0x7647UL, 0xae88UL, 0xfb2dUL, 0x87aeUL},
    {0x8d62UL, 0x7137UL, 0x80008dfeUL, 0x12fb3UL, 0x8000eb5aUL, 0xdea1UL, 0x8a18UL, 0x4e5dUL, 0x4168UL, 0xddb0UL, 0x8b02UL, 0x2fd4UL, 0xdead15e3UL, 0x2790UL, 0x80005c27UL, 0x1c560UL, 0xffffb84cUL, 0x1cfb1UL, 0xf96aUL, 0xa4f7UL, 0x4d31UL, 0x16f8aUL, 0xffffb590UL, 0x80003d6fUL},
    {0x80006213UL, 0x3536UL, 0x6d71UL, 0xf2ecUL, 0x24e7UL, 0x224fUL, 0xdf7aUL, 0xffffaf64UL, 0x40c5UL, 0x73e8UL, 0xa718UL, 0xe7UL, 0x935eUL, 0x16e6UL, 0x7fff073cUL, 0x224UL, 0x5ca7UL, 0x428cUL, 0x14a6bUL, 0x8000c51dUL, 0xb6b1UL, 0xc8beUL, 0x3452UL, 0xe357UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xca6bac24UL, 0x81cb84c2UL, 0x2f31658cUL, 0x63c80808UL, 0x563b5915UL, 0x7588c1f8UL, 0xd88fc55cUL, 0xcf7677cUL, 0x72eff1edUL, 0x35e2b7f0UL, 0x3b8a84eaUL, 0xc012e8d7UL, 0xbbdd9918UL, 0xc043c61cUL, 0xd16b59edUL, 0x17632954UL, 0x5ec2fe1dUL, 0xf36fabd2UL, 0x5c52df9cUL, 0xae94e7caUL, 0x3f88ab73UL, 0xfb59d77eUL, 0xb558d666UL, 0xd615186UL, 0xf1a07099UL, 0xe45b42f3UL, 0xd467fdbaUL, 0xc01adf51UL, 0x1bbe4171UL, 0x5ec10ec9UL, 0x9981673aUL, 0x36d4f94cUL, 0x94bbfa5dUL, 0x8f07ee7dUL, 0xace36c6fUL, 0x40dc97e0UL, 0xfafc8fe7UL, 0xd5d66003UL, 0x8055d8a3UL, 0xffad7d32UL, 0x54dd75e2UL, 0x6c76288bUL, 0x3ad2b045UL, 0xeb48f50cUL, 0x8afeb1deUL, 0x4e6d4683UL, 0xd720b29UL, 0x96eaf828UL},
    {0x6b7bdb5eUL, 0xe110a191UL, 0x502455bUL, 0x2a8203d6UL, 0xf4b1ed53UL, 0x95c7706UL, 0x775a8765UL, 0xd0c97174UL, 0x5abfe7e0UL, 0xd12c4565UL, 0xd30df547UL, 0x8e362492UL, 0xe2c8a403UL, 0x25ec5f24UL, 0xef707790UL, 0xa04b2564UL, 0x53c0a9d7UL, 0xc5120797UL, 0x3b35bf37UL, 0x653288c9UL, 0x6cc218d1UL, 0x7da8115dUL, 0xb1b23f53UL, 0xbcf19b01UL, 0x42bb85d3UL, 0x95492a9UL, 0x25e244c7UL, 2902205843UL, 0x6a9cb48eUL, 0x22b1abeUL, 0x34c9f6b1UL, 0x9b934b82UL, 0x2dee14d0UL, 0x4b85039bUL, 0xca5fb081UL, 0x950ebec1UL, 0x9cc579a4UL, 0xd98ff780UL, 0xf8dd7214UL, 0xfc63c2f6UL, 0x815d0af4UL, 0x58aa603cUL, 0x329e2e70UL, 0xde89b845UL, 0x79d3adb0UL, 0x2f2b2d82UL, 0x3fbc447UL, 0x1cd23b7fUL},
    {0xe6bbf581UL, 0x3e11c386UL, 0x1d5745e1UL, 0xc702c50UL, 0x323b2faaUL, 0x3b1c119dUL, 0xc060a58bUL, 0xa4c7ec0UL, 0x284eb2b1UL, 0xbe8ceba6UL, 0x2847b11fUL, 0x2b08b164UL, 0x1a8a2dfUL, 0x9808e242UL, 0xb1495917UL, 0x49fbee24UL, 0x739f108aUL, 0xc7287fc9UL, 0x57be8fd6UL, 0x3eea319dUL, 0x8c07d000UL, 0x99ac8646UL, 0x151a6ed9UL, 0xd8f49e54UL, 0xe897ee5aUL, 0xa10e6c71UL, 0x6b4f7d03UL, 0xc66756abUL, 0xece45c9eUL, 0x59a4ee1fUL, 0xfd354b7cUL, 0x7b3a1d41UL, 0xde6be081UL, 0xd21c4c01UL, 0x981f2cd3UL, 0xd8c8a6a7UL, 0xa33a174dUL, 0x6f956bf3UL, 0x5e2dc6f6UL, 0xfd2da13bUL, 0x958b324bUL, 0x57ae96b3UL, 0x887e9a87UL, 0x1f712071UL, 0xae3771e1UL, 0xe05a8f03UL, 0xc918bfe4UL, 0x7b21fbaeUL},
    {0x628fbc5bUL, 0xdad6f04cUL, 0x9c207940UL, 0x49b071a3UL, 0x5eb1f570UL, 0x416c298cUL, 0x45f00be7UL, 0x9e6c0cc0UL, 0xd0ff8871UL, 0x7029a0c4UL, 0x268a363eUL, 0xaf9a50f4UL, 0xc7b51959UL, 0x3f4f0288UL, 0x9554a623UL, 0xe755236UL, 0x21fd1a3cUL, 0xb60cb912UL, 0x3209837eUL, 0x5d98df60UL, 0x3158fbbfUL, 0x2c3be1f4UL, 0xe899cc7eUL, 0xf68a40dcUL, 0x4965d867UL, 0x5f58b3eUL, 0x6b35e67eUL, 0xeeb2e52dUL, 0x9a023db6UL, 0x55169408UL, 0x50a10974UL, 0x29e3ec50UL, 0x991b1527UL, 0xd1a5dd8cUL, 0x68fd8e4eUL, 0xa613ae78UL, 0xfbd5da99UL, 0x25960618UL, 0x27bd0d6cUL, 0xeb148cbUL, 0x99df6ab9UL, 0xdff973b6UL, 0x1e582fa4UL, 0x1e0130b9UL, 0x62b21774UL, 0x93e667e7UL, 0xef4c3d1eUL, 0xbbd7de0bUL},
};

static short f0(unsigned short a0, unsigned char a1, short a2);
static unsigned long f1(short a0, short a1, unsigned short a2);
static unsigned long f2(long a0, unsigned short a1, unsigned short a2);
static unsigned long f3(short a0, signed char a1, long a2);
static unsigned long f4(signed char a0, unsigned char a1, unsigned char a2);
static unsigned long f5(unsigned long a0, unsigned short a1, long a2);
static unsigned char f6(unsigned short a0, short a1, unsigned char a2);
static unsigned long f7(long a0, long a1, unsigned long a2);

static short f0(unsigned short a0, unsigned char a1, short a2)
{
    unsigned char v0 = (unsigned char)0x80000000UL;
    signed char v1 = (signed char)127;
    unsigned char i1, i2, i3, i4;
    g_s16[0] = (short)(a2);
    (*p_u32) = (unsigned long)(((unsigned short)(a2) < (unsigned char)(v0)));
    a2 = (short)(((short)(((g_s8[0]) || (((short)(t_s8[(((unsigned long)(a0) ^ (unsigned long)((*p_u32)))) & 3])))))));
    if (((short)(((short)(g_u8[1]) >> ((t_s8[(g_u16[3]) & 3]) & 15))) >> ((32767) & 15))) {
        for (i2 = 0; i2 < 5; i2++) {
            g_s16[1] = (short)(((unsigned short)(((unsigned char)(a1) + (unsigned char)(2))) ^ (unsigned short)((-(unsigned long)(((unsigned short)(g_s8[3]) * (unsigned short)(g_u8[1])))))));
            g_u8[2] = (unsigned char)(7);
        }
    } else {
        v1 = (signed char)(v0);
        a0 ^= (unsigned short)(v0);
    }
    for (i1 = 0; i1 < 3; i1++) {
        if (((((unsigned long)(v0) & (unsigned long)(a0))) ? (g_u32[2]) : (t_u8[(((long)(t_s8[((*p_u16)) & 3]) >= (short)(a0))) & 3]))) {
            v0 = (unsigned char)(t_s8[(g_s8[3]) & 3]);
            t_u8[(((a1) ? (g_u16[1]) : (t_u32[(((long)(t_s8[(((unsigned char)(128) != (unsigned char)(t_u32[(((signed char)(t_u32[(((long)(a0) >> ((0) & 31))) & 3]) >> ((3) & 7))) & 3]))) & 3]) >> ((g_s32[0]) & 31))) & 3]))) & 3] = (unsigned char)(((unsigned short)(((unsigned short)(((long)(a1) >> ((t_u8[(((unsigned short)(v1))) & 3]) & 31))) ^ (unsigned short)(((short)(a1) >> ((v0) & 15))))) <= (unsigned char)(v1)));
        } else {
            a1 = (unsigned char)(0x7fffffffUL);
            v1 = (signed char)(g_s8[0]);
        }
    }
    for (i1 = 0; i1 < 3; i1++) {
        t_s32[(v0) & 3] = (long)((unsigned long)t_s32[(v0) & 3] & (unsigned long)(((unsigned long)(((unsigned long)(a1))) << ((t_u16[(((unsigned short)(v0) >> ((127) & 15))) & 3]) & 31))));
    }
    v0 -= (unsigned char)(((unsigned short)(0x8000U) << (((!(unsigned short)(g_s16[3]))) & 15)));
    return (short)(((unsigned long)(((unsigned char)(((unsigned char)(0x12345UL) >> ((g_s8[2]) & 7))) | (unsigned char)(((unsigned short)((*p_u32)) != (unsigned char)(32767))))) ^ (unsigned long)(((unsigned long)(((unsigned short)(t_s16[(((unsigned short)(128) - (unsigned short)(v0))) & 3]) < (unsigned short)((*p_u16)))) >= (unsigned short)(0x12345UL)))));
}

static unsigned long f1(short a0, short a1, unsigned short a2)
{
    long v0 = (long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        if (((signed char)(((signed char)(t_u32[(((signed char)(4660) >> ((g_u32[2]) & 7))) & 3]) != (unsigned char)(g_s8[0]))))) {
            g_s16[1] = (short)(t_s8[(((unsigned long)(v0) + (unsigned long)(g_s32[3]))) & 3]);
        } else {
            (*p_u32) = (unsigned long)(a1);
        }
    }
    a0 = (short)((unsigned short)a0 - (unsigned short)(((((unsigned short)(g_u16[2]) >> ((g_u8[1]) & 15))) && (((unsigned long)(g_u8[2]) | (unsigned long)(0xffffU))))));
    g_s8[2] = (signed char)(((unsigned char)(((unsigned char)(((unsigned long)(0xffffU) ^ (unsigned long)(0xffffU))) - (unsigned char)(((long)(a1) != (unsigned char)(7))))) >> ((a0) & 7)));
    return (unsigned long)(((((short)(((unsigned char)(a0) % ((unsigned char)(g_s16[2]) | 1))) >> ((((long)(3))) & 15))) || (((unsigned char)(f0(0x7fffffffUL, a0, 0xffffU)) ^ (unsigned char)(f0(g_u32[3], (*p_u32), (*p_u16)))))));
}

static unsigned long f2(long a0, unsigned short a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)4660;
    unsigned long v1 = (unsigned long)5;
    unsigned short v2 = (unsigned short)5;
    unsigned char i1, i2, i3, i4;
    p_u8 = &t_u8[(g_u16[0]) & 3];
    (*p_u32) = (unsigned long)(((signed char)(((unsigned long)(((unsigned char)(g_u8[0]) ^ (unsigned char)(0xdeadbeefUL))) > (short)(((unsigned short)(128) * (unsigned short)(0x12345UL)))))));
    p_u8 = &t_u8[(((long)(128) <= (signed char)(7))) & 3];
    p_u8 = &t_u8[(((unsigned short)((*p_u8)) >> ((t_s8[(t_s8[(a2) & 3]) & 3]) & 15))) & 3];
    g_s16[0] = (short)(((unsigned short)(((unsigned long)(((unsigned long)(g_u32[0]) & (unsigned long)(t_u32[(((t_s8[(t_u8[(1) & 3]) & 3]) || (g_u8[0]))) & 3]))) | (unsigned long)((!(unsigned short)(g_u16[2]))))) != (unsigned short)(g_s32[1])));
    if (t_u32[(t_s8[(((unsigned short)(t_u8[(f0(v0, 0x80000000UL, g_s16[2])) & 3]) ^ (unsigned short)(g_s16[0]))) & 3]) & 3]) {
        if (((signed char)(((unsigned char)(t_s32[(f1(2, g_s16[1], a0)) & 3]) & (unsigned char)(v0))) >> (((~(unsigned short)(0xffffU))) & 7))) {
            t_s32[((*p_u32)) & 3] = (long)(((short)(((signed char)(((unsigned char)(v0) * (unsigned char)((*p_u16)))) == (long)(128)))));
            a0 = (long)(a0);
            a2 = (unsigned short)(((unsigned char)(((unsigned short)((*p_u8)) * (unsigned short)(((unsigned short)((*p_u8)) | (unsigned short)(a0))))) == (signed char)(((unsigned long)(((unsigned long)(t_s16[(((unsigned long)(t_s16[(a2) & 3]) + (unsigned long)(a1))) & 3]) - (unsigned long)(7))) + (unsigned long)(((v0) || (a0)))))));
        } else {
            (*p_u8) = (unsigned char)(t_s8[(((short)(t_u16[(((unsigned long)(g_s8[3]))) & 3]) >> ((7) & 15))) & 3]);
        }
        a1 &= (unsigned short)(((((unsigned char)(t_s8[(((unsigned long)(t_s8[(((unsigned long)(v0))) & 3]) | (unsigned long)(128))) & 3]) / ((unsigned char)(5) | 1))) ? (((unsigned char)(128) << ((0xffffffffUL) & 7))) : (t_u32[(((long)(g_s32[1]))) & 3])));
        a0 = (long)(((((unsigned short)(((short)(g_s32[2]) <= (signed char)(g_s16[2]))) << ((((a1) ? (1) : (a0))) & 15))) ? ((~(unsigned char)(((unsigned char)(0x8000U) % ((unsigned char)(a0) | 1))))) : (((unsigned long)(a2)))));
    } else {
        if (a1) {
            v2 = (unsigned short)(((unsigned short)(((unsigned short)(g_u16[3]) >> ((((unsigned short)(4660) & (unsigned short)(g_s8[3]))) & 15))) * (unsigned short)(255)));
            t_s8[(0xffffU) & 3] = (signed char)(g_u16[2]);
        } else {
            (*p_u16) = (unsigned short)(((unsigned long)(((unsigned char)((!(unsigned char)(g_s8[2]))) >> ((((0x7fffffffUL) ? (t_s32[(v2) & 3]) : (g_s32[0]))) & 7))) | (unsigned long)(t_u8[(t_s8[(0x8000U) & 3]) & 3])));
        }
    }
    return (unsigned long)(((g_s8[3]) ? (((unsigned long)(g_s16[3]) | (unsigned long)(((short)(g_u8[3]) != (long)(0xdeadbeefUL))))) : ((*p_u8))));
}

static unsigned long f3(short a0, signed char a1, long a2)
{
    unsigned char v0 = (unsigned char)7;
    long v1 = (long)32767;
    unsigned char v2 = (unsigned char)255;
    unsigned char i1, i2, i3, i4;
    g_u16[1] = (unsigned short)(((((long)(((signed char)(v1))))) && (((unsigned long)(t_s8[(((unsigned long)(v1) & (unsigned long)((*p_u32)))) & 3]) - (unsigned long)(((unsigned long)(t_s8[(((unsigned char)(t_u8[(((unsigned char)(a1) ^ (unsigned char)(256))) & 3]) + (unsigned char)(g_u32[1]))) & 3]) >> ((t_u32[(((unsigned short)((*p_u8)) | (unsigned short)(5))) & 3]) & 31)))))));
    v2 += (unsigned char)(((unsigned long)(t_u16[((*p_u16)) & 3]) <= (unsigned short)(t_u8[(((unsigned char)(g_s16[1]) * (unsigned char)(a0))) & 3])));
    return (unsigned long)(((unsigned short)(((unsigned char)(((unsigned short)(g_u16[1]))) << ((((unsigned char)(7) % ((unsigned char)(t_s8[(((unsigned short)(v0) + (unsigned short)(255))) & 3]) | 1))) & 7))) % ((unsigned short)(((((unsigned short)((*p_u16)) | (unsigned short)((*p_u16)))) || (((unsigned char)(2) == (unsigned long)(0x7fffffffUL))))) | 1)));
}

static unsigned long f4(signed char a0, unsigned char a1, unsigned char a2)
{
    signed char v0 = (signed char)4660;
    long v1 = (long)2;
    unsigned short v2 = (unsigned short)4660;
    unsigned char i1, i2, i3, i4;
    t_u16[(f3(t_u32[(((unsigned short)(3) * (unsigned short)(128))) & 3], 0x80000000UL, (*p_u8))) & 3] &= (unsigned short)(((signed char)(((a0) && (t_u16[(((long)(g_u8[0]))) & 3])))));
    a1 = (unsigned char)((-(unsigned char)(((v1) || (((unsigned long)((*p_u16)) + (unsigned long)(5)))))));
    (*p_u16) = (unsigned short)(f2(((unsigned short)(((unsigned short)(g_u16[0]) % ((unsigned short)(t_s32[(7) & 3]) | 1))) * (unsigned short)(((unsigned long)(0x8000U) <= (unsigned short)(1)))), a2, ((f1(2, t_u32[((*p_u32)) & 3], a1)) && (((unsigned short)(v0) >> (((*p_u16)) & 15))))));
    g_u8[0] = (unsigned char)(((unsigned char)(((signed char)(255)))));
    return (unsigned long)(((unsigned short)(((long)((*p_u8)) != (unsigned short)(((g_u8[2]) || (g_s16[0]))))) * (unsigned short)(v2)));
}

static unsigned long f5(unsigned long a0, unsigned short a1, long a2)
{
    unsigned long v0 = (unsigned long)2;
    long v1 = (long)0x7fffffffUL;
    unsigned short v2 = (unsigned short)2;
    unsigned char i1, i2, i3, i4;
    t_s16[(g_s32[0]) & 3] = (short)((~(unsigned long)(t_u8[(v1) & 3])));
    for (i1 = 0; i1 < 4; i1++) {
        v1 = (long)((unsigned long)v1 & (unsigned long)(((unsigned long)(((unsigned long)(t_s8[((-(unsigned long)(a2))) & 3]) << ((g_s16[3]) & 31))) + (unsigned long)(((unsigned char)(0xdeadbeefUL) - (unsigned char)(a2))))));
        v2 = (unsigned short)(((unsigned char)(0x80000000UL) ^ (unsigned char)(((unsigned char)(127) >= (unsigned short)(((unsigned short)(t_u16[(f3(t_s32[(((signed char)(2) >> ((3) & 7))) & 3], t_u8[(((long)(a0) >> (((*p_u16)) & 31))) & 3], t_u16[(f3(0, v2, 127)) & 3])) & 3]) + (unsigned short)(g_s32[2])))))));
    }
    p_u8 = &t_u8[(((short)((*p_u8)))) & 3];
    g_s8[2] = (signed char)((unsigned char)g_s8[2] + (unsigned char)(a0));
    for (i1 = 0; i1 < 4; i1++) {
        v1 = (long)((unsigned long)v1 | (unsigned long)(f1(((short)(t_u8[((~(unsigned short)(t_s32[(((signed char)(t_u32[(((unsigned long)(a0) & (unsigned long)(t_s8[(((unsigned short)(t_u8[(((unsigned char)((*p_u8)) - (unsigned char)(a0))) & 3]) >> ((g_u32[3]) & 15))) & 3]))) & 3]) != (unsigned char)(g_u32[1]))) & 3]))) & 3])), ((unsigned short)(128) > (unsigned char)((*p_u8))), ((unsigned char)(t_u32[(((unsigned char)(0x10000UL) * (unsigned char)(v0))) & 3]) % ((unsigned char)(g_u32[1]) | 1)))));
        for (i2 = 0; i2 < 2; i2++) {
            g_s8[1] = (signed char)((~(unsigned char)(((short)(((unsigned char)(0xdeadbeefUL) << ((4660) & 7)))))));
            g_s16[1] = (short)(((signed char)(((((unsigned char)((*p_u32)) & (unsigned char)(t_s8[(((unsigned long)(t_u32[(((unsigned char)(g_u8[0]) * (unsigned char)(5))) & 3]) << ((g_u16[2]) & 31))) & 3]))) ? (((g_s32[0]) && (t_u16[((((*p_u32)) ? ((*p_u32)) : (t_s8[(127) & 3]))) & 3]))) : (((unsigned long)(g_u32[0]) << ((256) & 31))))) < (unsigned long)(((unsigned char)(((t_s16[((~(unsigned char)(3))) & 3]) ? (g_s8[0]) : (t_s8[(((short)(a2))) & 3]))) + (unsigned char)(((unsigned long)(t_u16[(f0(0x8000U, t_u32[(((unsigned long)(g_u32[1]) + (unsigned long)(g_u8[1]))) & 3], (*p_u32))) & 3])))))));
            (*p_u16) = (unsigned short)((~(unsigned char)(((unsigned short)(((long)(7) < (signed char)((*p_u8)))) >> ((((signed char)(g_u8[0]) >> ((t_s8[(g_u32[2]) & 3]) & 7))) & 15)))));
        }
    }
    if (((unsigned long)(((long)(t_u32[(v2) & 3]) == (unsigned short)(g_s16[3]))) << ((((long)(a2))) & 31))) {
        a2 = (long)(f1(f4(((unsigned short)((*p_u8)) - (unsigned short)(0x10000UL)), ((unsigned char)(t_u16[(((unsigned short)(g_u16[2]) + (unsigned short)(t_u32[(0xdeadbeefUL) & 3]))) & 3]) << (((*p_u16)) & 7)), ((unsigned char)(5) >> ((0x80000000UL) & 7))), g_s32[1], ((unsigned short)(a1) ^ (unsigned short)(((unsigned char)((*p_u16)) >> ((t_s32[(((signed char)(v1))) & 3]) & 7))))));
    } else {
        if (((unsigned short)(0) >> ((v1) & 15))) {
            v2 = (unsigned short)(((unsigned long)(v2) | (unsigned long)(0x80000000UL)));
        } else {
            g_u8[3] = (unsigned char)(((unsigned char)(((unsigned char)(((unsigned short)(255) == (short)(g_u16[2]))) + (unsigned char)(((unsigned short)(t_u16[(4660) & 3]) - (unsigned short)(g_s8[2]))))) % ((unsigned char)(((unsigned char)(((unsigned long)(0))) / ((unsigned char)((*p_u8)) | 1))) | 1)));
        }
    }
    p_u32 = &t_u32[(t_u8[(((unsigned char)(a2) / ((unsigned char)(t_s32[(((unsigned short)(t_u8[(((long)(v1))) & 3]) * (unsigned short)(g_s32[0]))) & 3]) | 1))) & 3]) & 3];
    return (unsigned long)(((unsigned char)((*p_u16)) << ((((unsigned short)(((unsigned char)(v0) - (unsigned char)(4660))) >= (unsigned char)(v0))) & 7)));
}

static unsigned char f6(unsigned short a0, short a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)0x12345UL;
    unsigned char v1 = (unsigned char)4660;
    unsigned short v2 = (unsigned short)2;
    unsigned char i1, i2, i3, i4;
    a0 ^= (unsigned short)(((unsigned long)(((unsigned short)(t_u16[(t_u16[(((unsigned char)(t_s32[((*p_u8)) & 3]))) & 3]) & 3]) >= (signed char)((*p_u16))))));
    g_u32[2] = (unsigned long)(((unsigned short)(((unsigned long)(((unsigned char)(g_s16[1]) >= (unsigned short)(v2))) | (unsigned long)(((t_u8[(f5((*p_u32), 1, v0)) & 3]) && (v0))))) << ((((unsigned short)(((unsigned short)(t_s16[(((unsigned short)(0x80000000UL) + (unsigned short)(t_u32[(((short)(3) >> ((t_u8[(((unsigned short)(0x12345UL) * (unsigned short)(g_u8[1]))) & 3]) & 15))) & 3]))) & 3]) << ((v0) & 15))) ^ (unsigned short)(((unsigned short)(g_u8[3]) >> ((g_s8[0]) & 15))))) & 15)));
    (*p_u16) += (unsigned short)(((short)(((unsigned char)(a2) << (((*p_u8)) & 7))) >= (unsigned long)(((v2) && (t_u32[((*p_u32)) & 3])))));
    t_s16[(((unsigned char)(g_u16[1]) < (unsigned short)(g_s32[3]))) & 3] = (short)(((unsigned long)(t_s32[(((v0) || (g_s16[2]))) & 3]) < (unsigned long)(((long)(a0)))));
    g_u16[0] = (unsigned short)(((unsigned short)(((unsigned char)(((long)(g_u8[1]))) + (unsigned char)(f0(g_s8[0], 0x8000U, a0)))) <= (unsigned short)(f3(((unsigned long)(v0) ^ (unsigned long)(0xffffffffUL)), a1, ((unsigned short)(0xdeadbeefUL) << ((t_s16[(((long)(t_u16[(((unsigned char)(t_u16[((*p_u8)) & 3]) >> ((7) & 7))) & 3]) < (unsigned short)((*p_u8)))) & 3]) & 15))))));
    g_u8[2] = (unsigned char)(((2) ? (((unsigned char)(((unsigned short)(g_u32[0]) ^ (unsigned short)(g_u16[2]))) | (unsigned char)(a2))) : (((unsigned char)(0x7fffffffUL) + (unsigned char)(t_s16[(((unsigned char)(g_s8[3]) % ((unsigned char)(0x7fffffffUL) | 1))) & 3])))));
    for (i1 = 0; i1 < 5; i1++) {
        (*p_u32) |= (unsigned long)(((0xdeadbeefUL) && (((long)(t_s8[(t_s16[(f3(t_u8[(((unsigned long)(g_u32[1]) & (unsigned long)(t_u32[(((signed char)((*p_u32)))) & 3]))) & 3], v0, 0x8000U)) & 3]) & 3]) != (short)(7)))));
    }
    return (unsigned char)(((signed char)(((unsigned short)(f3(t_s16[(((short)(a0))) & 3], (*p_u16), g_s16[0])) ^ (unsigned short)(((unsigned char)((*p_u32)) << ((255) & 7))))) < (signed char)(((a2) ? (((unsigned short)((*p_u32)) ^ (unsigned short)(5))) : (((short)((*p_u8)) >> ((a2) & 15)))))));
}

static unsigned long f7(long a0, long a1, unsigned long a2)
{
    long v0 = (long)0x12345UL;
    unsigned char i1, i2, i3, i4;
    (*p_u32) += (unsigned long)(((short)(((unsigned char)(g_s16[1]) & (unsigned char)(t_u32[(((unsigned char)(5) + (unsigned char)(7))) & 3])))));
    v0 = (long)(f0(((long)(((unsigned char)(g_s16[2]) * (unsigned char)(g_u16[1])))), ((unsigned char)(0xdeadbeefUL) - (unsigned char)(((short)(t_s16[(((a0) ? (0x12345UL) : (0x7fffffffUL))) & 3])))), ((unsigned long)(((unsigned char)(a0) - (unsigned char)(g_s32[1]))) ^ (unsigned long)(g_u16[2]))));
    g_s8[0] = (signed char)(a0);
    return (unsigned long)(((unsigned long)(((0x7fffffffUL) || (((short)(a0) == (short)(g_s32[3]))))) + (unsigned long)(0x8000U)));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (unsigned char)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((short)fz_in[j][3], (short)fz_in[j][4], (unsigned short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((long)fz_in[j][6], (unsigned short)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (signed char)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((signed char)fz_in[j][12], (unsigned char)fz_in[j][13], (unsigned char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned long)fz_in[j][15], (unsigned short)fz_in[j][16], (long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (short)fz_in[j][19], (unsigned char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((long)fz_in[j][21], (long)fz_in[j][22], (unsigned long)fz_in[j][23]);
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

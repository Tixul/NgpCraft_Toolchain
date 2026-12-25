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
    {0x800000ddUL, 0x6be3UL, 0x8b7eUL, 0x80004ed6UL, 0x8665UL, 0xf966UL, 0xa76dUL, 0x1d78UL, 0x6588UL, 0xba4cUL, 0xa4dUL, 0xdad2UL, 0xe125UL, 0xb7e9UL, 0x82d5UL, 0x3faaUL, 0xa9d3UL, 0x8df8UL, 0x7fffd9b4UL, 0x10cbUL, 0x8926UL, 0xbd93UL, 0xb129UL, 0xdeada78bUL, 0xab72UL, 0x5b79UL, 0xe8UL, 0xa30bUL, 0xc36cUL, 0xb5a0UL},
    {0xe315UL, 0x77b3UL, 0xcc84UL, 0x131e1UL, 0x924bUL, 0x800046adUL, 0x5694UL, 0x7fff2df0UL, 0x8d39UL, 0x9e79UL, 0x9fUL, 0x9b62UL, 0xdeadbd01UL, 0xffff9b62UL, 0xffff1facUL, 0x17e28UL, 0x8897UL, 0xdead4d95UL, 0xbcbeUL, 0x947dUL, 0x7fff8811UL, 0x9225UL, 0x82e3UL, 0x41bfUL, 0x15a5bUL, 0xc776UL, 0xdead3e2aUL, 0xc608UL, 0xdead3cf1UL, 0x3eeaUL},
    {0x3d53UL, 0xc073UL, 0xffff627cUL, 0x62cbUL, 0xb714UL, 0x9233UL, 0x8000982aUL, 0x7aaaUL, 0xc8c9UL, 0xac92UL, 0x7d57UL, 0xe81eUL, 0xe4e1UL, 0xec3aUL, 0x418UL, 0xdeadb0ebUL, 0xb073UL, 0x619UL, 0x1b4edUL, 0xa032UL, 0x1ef89UL, 0xc83fUL, 0x2078UL, 0x7fff3e30UL, 0x306eUL, 0xf5e0UL, 0xb13aUL, 0xf037UL, 0x7fff7aebUL, 0xdf0eUL},
    {0x1b6dUL, 0xd3eaUL, 0x4c9fUL, 0xc214UL, 0x5f31UL, 0x7fd6UL, 0x77f2UL, 0xf7c9UL, 0xe2c1UL, 0xd105UL, 0xec28UL, 0x924dUL, 0xdd67UL, 0x17853UL, 0x70d0UL, 0x4dffUL, 0x8000b8c8UL, 0x142bcUL, 0xaa1fUL, 0x1c053UL, 0x8000aff8UL, 0x9358UL, 0xdead0a00UL, 0xdead9940UL, 0x16558UL, 0x6d3fUL, 0x2577UL, 0xb8e7UL, 0x8000fa62UL, 0x7a26UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xf313edc5UL, 0x44b5aca6UL, 0x77a9982eUL, 0xe681f39eUL, 0x478dfe13UL, 0x4104dc15UL, 0xe27ea26cUL, 0xae6673feUL, 0x29ad6755UL, 0x4e237e22UL, 0xdf4533c0UL, 0x356b771aUL, 0x8ffd26dcUL, 0x61aab64bUL, 0x51e88d50UL, 0xefc13713UL, 0x2f297184UL, 0x220fb4aaUL, 0x4c45400UL, 0x93d7c821UL, 0x968a4503UL, 0x859d643eUL, 0x390f00b1UL, 0xc34b3202UL, 0x39294b42UL, 0x6be83af9UL, 0xfcc1f6e9UL, 0x92554568UL, 0xe094afb0UL, 0x448f68a5UL, 0x8b6956bcUL, 0xa55d4dfdUL, 0x31ea5e73UL, 0x42e9c0acUL, 0x4738987dUL, 0x38f444b5UL, 0x81060f5cUL, 0x859e9327UL, 0x69b8b930UL, 0x6432199bUL, 0x5afaf37aUL, 0x9072b9ecUL, 0xfff6b867UL, 0x60705590UL, 0xe3ca4914UL, 0x9f38bef5UL, 0xb0da760fUL, 0x5c8f61dcUL},
    {0x605970cUL, 0xff4f59d9UL, 0x1b1e5065UL, 0xefaaaeabUL, 0x18726c86UL, 0xae7c416aUL, 0x6605b0efUL, 0x4de55ca2UL, 0x4d3a34e0UL, 0xf60a4bd1UL, 0xd0d26bdaUL, 0xb3a8f190UL, 0x6e8ffaf1UL, 0x6126ba7aUL, 0x20e251beUL, 0xd5e11013UL, 0xb10a044fUL, 0x4e75ebe7UL, 0x2211248fUL, 0xb94b7a0aUL, 0x3d411332UL, 0x3e00e436UL, 0x66be1f68UL, 0x9403a4edUL, 0x8f7b85f7UL, 0x21bdc437UL, 0x53c91a19UL, 0x85f8037fUL, 0xfc751287UL, 0xd150d601UL, 0xb5eb680dUL, 0x36bc79caUL, 0x4af8fd41UL, 0xadeb5496UL, 0x35974ff0UL, 0xf3d087f9UL, 0x3bbb7210UL, 0xa54ddbb8UL, 0xeaa9c07bUL, 0xdfec3076UL, 0x4c6ab342UL, 0xc28a71cfUL, 0xd9addae4UL, 0xc4f62bceUL, 0x89527eecUL, 0xd48d7488UL, 0xed140726UL, 0x3f34a449UL},
    {0x75c74876UL, 0xd9f7ab24UL, 0xeba27507UL, 0xc1500e81UL, 0x93788be5UL, 0xc6156d51UL, 0xdf9650f8UL, 0xfaf75121UL, 0x730833aeUL, 0x61ec50dcUL, 0xe4a0bb5cUL, 0x715ea8c2UL, 0x25e6ab35UL, 0xc4cfb3a1UL, 0x6f479dbfUL, 0xf0622521UL, 0x791d864fUL, 0x995b163aUL, 0x4d9d4188UL, 0xd844ae8UL, 0x8c129478UL, 0x9991a272UL, 0x9b934a08UL, 0xb29276cbUL, 0xaa5dc517UL, 0x52b63407UL, 0x12512ba1UL, 0xd9bdbd6aUL, 0x65fd7628UL, 0x9572f6cUL, 0xfc491752UL, 0xde171f7dUL, 0xf7ac2b5UL, 0xb5eedf71UL, 0xe255e8e4UL, 0xf8cae5c9UL, 0xe13f7436UL, 0x84475f82UL, 0xa9d316cdUL, 0x198bc9e6UL, 0xae36b8acUL, 0xebbfc682UL, 0x86036195UL, 0x39dbd1fbUL, 0x8c14fedcUL, 0xa1781UL, 0xd1869aeUL, 0xf791be79UL},
    {0xa73b9bb6UL, 0x33b2d8eeUL, 0xb6067786UL, 0x2f3b0518UL, 0xf00d9f4UL, 0x1a448530UL, 0x9163a72UL, 0x46574fc8UL, 0xf015218bUL, 0xe9ad3547UL, 0x8086aac1UL, 0x43d5775UL, 0x70e1e848UL, 0xe38afc10UL, 0x2b98e85dUL, 0x490d2c94UL, 0x21883e0UL, 0x5dcba114UL, 0x6c4dfaf9UL, 0x9ea918caUL, 0xe80f758cUL, 0x540eeafaUL, 0xe012ac8cUL, 0xa73c63c0UL, 0xa24662f1UL, 0x91b62889UL, 0xc2449a0aUL, 0x14f3ec65UL, 0x84574437UL, 0xe12e4c17UL, 0x7534aedfUL, 0x95baf337UL, 0xbb816600UL, 0x9f19f430UL, 0x65c8cb05UL, 0x935d40a6UL, 0x6127662UL, 0xc7906622UL, 0x6e01425eUL, 0xbba6b100UL, 0xb49bbc6fUL, 0xe7036adbUL, 0x4a7bfe7eUL, 0x534d1f7fUL, 0x1654c52dUL, 0x7ccd3fcbUL, 0x1cbd395eUL, 0x275e0596UL},
};

static unsigned short f0(unsigned char a0, long a1, unsigned short a2);
static unsigned short f1(unsigned long a0, unsigned long a1, unsigned char a2);
static unsigned short f2(signed char a0, long a1, unsigned long a2);
static long f3(unsigned long a0, short a1, short a2);
static unsigned char f4(unsigned char a0, long a1, unsigned char a2);
static unsigned char f5(unsigned long a0, unsigned long a1, unsigned char a2);
static signed char f6(long a0, signed char a1, signed char a2);
static long f7(unsigned short a0, long a1, long a2);
static signed char f8(unsigned char a0, unsigned short a1, signed char a2);
static short f9(short a0, unsigned long a1, signed char a2);

static unsigned short f0(unsigned char a0, long a1, unsigned short a2)
{
    short v0 = (short)0x10000UL;
    unsigned char i1, i2, i3, i4;
    a1 = (long)((!(unsigned short)(0xdeadbeefUL)));
    a2 = (unsigned short)(g_u16[3]);
    if (((unsigned long)(g_s16[1]))) {
        a1 = (long)(((unsigned short)(g_u8[1]) << ((((unsigned char)(a0))) & 15)));
    }
    return (unsigned short)(0x10000UL);
}

static unsigned short f1(unsigned long a0, unsigned long a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)256;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = (unsigned long)(a1);
    (*p_u16) = (unsigned short)(((unsigned short)(((unsigned char)(t_s16[(((v0) || (2))) & 3]) < (unsigned char)((*p_u16)))) >> ((g_s16[3]) & 15)));
    if (((unsigned short)(4660) - (unsigned short)(g_s8[0]))) {
        g_s16[0] = (short)(((unsigned char)(0x12345UL) ^ (unsigned char)(0xffffU)));
    }
    return (unsigned short)(((signed char)(g_s16[3])));
}

static unsigned short f2(signed char a0, long a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)128;
    unsigned char i1, i2, i3, i4;
    if (a2 == 0) return t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u32[(((unsigned char)(0x12345UL))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((signed char)((*p_u16)) == (long)(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(256) >> 2) & 15) << 8) + (((unsigned short)(t_u8[(((g_s8[2]) ? (t_u8[(((unsigned char)(127) | (unsigned char)(255))) & 3]) : (32767))) & 3]) >> 2) & 255)]) & 3]))) >> 2) & 255)]) & 3];
    g_s32[3] = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(4660) >> ((127) & 31))) >> 2) & 15) << 8) + (((unsigned short)(t_s32[(((unsigned short)(g_s32[1]) + (unsigned short)(a1))) & 3]) >> 2) & 255)]);
    a2 = (unsigned long)(((unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a1) & (unsigned char)(g_u8[0]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_u8[3]))) >> 2) & 255)]) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)((*p_u8)) - (unsigned short)(2))) >> 2) & 255)]) | (unsigned long)(((256) ? (0x12345UL) : (g_s32[1])))));
    return (unsigned short)(t_u8[(((short)(0x80000000UL) >> ((t_u32[(a1) & 3]) & 15))) & 3]);
}

static long f3(unsigned long a0, short a1, short a2)
{
    signed char v0 = (signed char)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if (a1 == 0) return a1;
    a2 = (short)(((unsigned char)(t_u32[(((signed char)(v0) < (long)(a2))) & 3]) & (unsigned char)(((short)(g_u16[1]) >> ((g_u8[0]) & 15)))));
    a2 = (short)(((unsigned short)(((unsigned long)(0xffffU) | (unsigned long)(v0))) * (unsigned short)(((unsigned char)(t_s16[(g_u8[0]) & 3]) | (unsigned char)(t_u8[(((unsigned char)((*p_u16)) * (unsigned char)(0x10000UL))) & 3])))));
    return (long)(((long)(g_u16[2]) >> ((g_s32[1]) & 31)));
}

static unsigned char f4(unsigned char a0, long a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)0x10000UL;
    unsigned char i1, i2, i3, i4;
    t_u32[(((unsigned short)(t_s32[(((unsigned short)((*p_u32)) << ((a2) & 15))) & 3]) << ((a1) & 15))) & 3] = (unsigned long)(((unsigned char)(((unsigned char)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)((*p_u32)) != (short)(g_u16[2]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(0x12345UL) > (short)(g_u16[3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_s8[1]) & (unsigned char)(t_u32[(((unsigned char)(v0) % ((unsigned char)(t_u8[(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(4660) - (unsigned short)(g_s32[2]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(32767) << ((g_u32[3]) & 15))) >> 2) & 15) << 8) + (((unsigned short)(t_u8[(((unsigned char)((*p_u8)) * (unsigned char)(a1))) & 3]) >> 2) & 255)]) >> 2) & 255)]) & 3]) & 3]) | 1))) & 3]))) >> 2) & 255)]) >> 2) & 255)]) & 3]))) + (unsigned char)(a1)));
    if (((unsigned char)(g_s8[1]) & (unsigned char)(255))) {
        a1 = (long)(v0);
    } else {
        (*p_u32) = (unsigned long)(((unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((((*p_u32)) && (t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(g_s16[0]) & (unsigned long)(g_u16[3]))) >> 2) & 15) << 8) + (((unsigned short)(((short)(128))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((a1) ? (g_u32[0]) : ((*p_u8)))) >> 2) & 255)]) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(3) >> 2) & 255)]) | (unsigned long)((*p_u16))));
    }
    return (unsigned char)(((unsigned char)(0) >> (((*p_u16)) & 7)));
}

static unsigned char f5(unsigned long a0, unsigned long a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (a0 == 0) return t_s16[(((unsigned short)(0x10000UL) * (unsigned short)(0x8000U))) & 3];
    g_s8[2] = (signed char)(((unsigned char)(((unsigned char)(a2) << ((a1) & 7))) == (signed char)(((4660) ? (7) : (1)))));
    if ((-(unsigned long)((*p_u8)))) {
        t_u16[(((unsigned short)(0xdeadbeefUL) | (unsigned short)(t_u16[(4660) & 3]))) & 3] = (unsigned short)(0xffffffffUL);
    }
    return (unsigned char)(((short)(t_u32[(((unsigned long)(g_u32[2]) >> ((g_u16[3]) & 31))) & 3]) >> ((v0) & 15)));
}

static signed char f6(long a0, signed char a1, signed char a2)
{
    signed char v0 = (signed char)3;
    unsigned char i1, i2, i3, i4;
    (*p_u8) = (unsigned char)(0xffffU);
    g_u16[1] = (unsigned short)(127);
    return (signed char)(g_s8[1]);
}

static long f7(unsigned short a0, long a1, long a2)
{
    unsigned char v0 = (unsigned char)255;
    unsigned short v1 = (unsigned short)0xffffU;
    short v2 = (short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)((*p_u16)) - (unsigned char)((*p_u8)))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(g_s8[3]) & (unsigned long)(g_u32[1]))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(t_u32[(v0) & 3]) % ((unsigned char)(g_s8[3]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(127) >> 2) & 255)]) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(127) / ((unsigned short)(32767) | 1))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((v1) ? (a2) : (7))) >> 2) & 255)]) >> 2) & 255)]) & 3] = (unsigned long)(t_s32[(((unsigned short)(t_s8[(f1(300, 0, ((g_u16[0]) || (32767)))) & 3]))) & 3]);
    v1 = (unsigned short)(((signed char)(f6(0, a1, (~(unsigned long)(a0)))) >> (((*p_u16)) & 7)));
    (void)f6(g_u16[0], ((unsigned short)(t_u8[(((signed char)(t_u8[(((a0) ? (g_u16[0]) : (0xdeadbeefUL))) & 3]) >= (unsigned long)(v1))) & 3]) >> (((*p_u16)) & 15)), ((signed char)((*p_u8)) < (signed char)(a0)));
    for (i1 = 0; i1 < 1; i1++) {
        v0 = (unsigned char)(f0(200, ((unsigned char)(7) | (unsigned char)(a1)), ((unsigned short)(a0) / ((unsigned short)(0x10000UL) | 1))));
    }
    p_u16 = &t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(v0) - (unsigned short)(1))) >> 2) & 15) << 8) + (((unsigned short)(((t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_u16[2]) >> ((a2) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a2) >> ((7) & 15))) >> 2) & 255)]) & 3]) ? ((*p_u32)) : (g_s32[2]))) >> 2) & 255)]) & 3];
    return (long)(0xffffU);
}

static signed char f8(unsigned char a0, unsigned short a1, signed char a2)
{
    signed char v0 = (signed char)7;
    long v1 = (long)3;
    short v2 = (short)7;
    unsigned char i1, i2, i3, i4;
    g_u32[3] = (unsigned long)(f0(((unsigned char)(g_u32[1]) - (unsigned char)(a2)), 3, 7));
    a1 &= (unsigned short)(((unsigned long)(((unsigned short)(g_u8[2]) - (unsigned short)(0))) << ((f1((-(unsigned short)(g_s8[3])), 0xffffU, 0x80000000UL)) & 31)));
    (void)f2(0x10000UL, (((*p_u32)) && (a0)), f2(2, ((unsigned long)(a0) >> ((v1) & 31)), ((short)(a2) >> ((t_u8[(((unsigned char)(a2) / ((unsigned char)(v1) | 1))) & 3]) & 15))));
    (*p_u8) |= (unsigned char)(((unsigned short)((~(unsigned char)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(t_u16[(((signed char)(v1) >> ((a2) & 7))) & 3]) & (unsigned char)(v0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_s16[(((unsigned char)(v1) * (unsigned char)(g_s8[2]))) & 3]) ^ (unsigned short)(g_s32[3]))) >> 2) & 255)]) & 3]))) * (unsigned short)(f6(0, 200, ((short)(g_u8[0]))))));
    g_u16[0] = (unsigned short)(((unsigned short)(f0(((unsigned long)(t_u32[(((unsigned short)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(t_u8[(0x10000UL) & 3]) * (unsigned char)(t_u32[(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(7) - (unsigned long)(g_u32[2]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(v0))) >> 2) & 255)]) & 3]) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(v1) >> 2) & 255)]) & 3]) << ((0xdeadbeefUL) & 15))) & 3]) & (unsigned long)(a1)), 200, 300)) << ((f2(((unsigned long)(0) + (unsigned long)(t_s32[(((unsigned long)(g_u8[2]))) & 3])), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(v1) - (unsigned long)(a0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(v0))) >> 2) & 255)], g_u32[2])) & 15)));
    if (f3(127, v2, (*p_u8))) {
        t_s32[(f6(0, a2, v1)) & 3] = (long)(((unsigned char)(f1(100, t_u32[(((unsigned short)(v2) ^ (unsigned short)(v1))) & 3], 0x7fffffffUL)) ^ (unsigned char)(((unsigned char)(g_u16[0]) ^ (unsigned char)(t_s8[(t_u16[(((long)(a0) >> ((0x12345UL) & 31))) & 3]) & 3])))));
        for (i2 = 0; i2 < 4; i2++) {
            a1 = (unsigned short)(0x12345UL);
        }
    } else {
        a0 = (unsigned char)(f5(a0, ((unsigned short)(g_u8[0])), ((unsigned long)(g_u32[2]))));
        g_u16[3] = (unsigned short)(((t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_u8[1]))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u32[0]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_u16[(((unsigned long)(g_u8[0]) - (unsigned long)(v0))) & 3]) << ((a1) & 15))) >> 2) & 255)]) & 3]) != (unsigned char)(g_s32[2]))) >> 2) & 255)]) & 3]) || (f1(((unsigned char)(t_u32[(((unsigned short)(v2) >> ((g_s8[1]) & 15))) & 3]) | (unsigned char)(g_s8[2])), ((unsigned short)(v0) - (unsigned short)(v2)), ((unsigned short)(g_s32[2]) * (unsigned short)(0x12345UL))))));
    }
    return (signed char)(a2);
}

static short f9(short a0, unsigned long a1, signed char a2)
{
    unsigned short v0 = (unsigned short)0x8000U;
    signed char v1 = (signed char)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    (void)f4(((g_u16[1]) ? (0xdeadbeefUL) : (v1)), f3(300, 3, 1), (~(unsigned char)(a1)));
    return (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u32[(((unsigned long)(a1) << ((g_s32[2]) & 31))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(0x80000000UL) & (unsigned short)(t_s16[(((unsigned short)(4660) & (unsigned short)(v0))) & 3]))) >> 2) & 255)]);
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
        fz_res[j * 10 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (long)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (unsigned long)fz_in[j][4], (unsigned char)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (long)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (short)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (long)fz_in[j][13], (unsigned char)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((unsigned long)fz_in[j][15], (unsigned long)fz_in[j][16], (unsigned char)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((long)fz_in[j][18], (signed char)fz_in[j][19], (signed char)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((unsigned short)fz_in[j][21], (long)fz_in[j][22], (long)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((unsigned char)fz_in[j][24], (unsigned short)fz_in[j][25], (signed char)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((short)fz_in[j][27], (unsigned long)fz_in[j][28], (signed char)fz_in[j][29]);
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

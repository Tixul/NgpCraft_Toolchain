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
    {0xcfb0UL, 0x7e8aUL, 0x8000e718UL, 0x6630UL, 0x7c53UL, 0xfcfaUL, 0x3a8fUL, 0x3952UL, 0x905cUL, 0x650cUL, 0x7fffd681UL, 0xacbdUL, 0x5afaUL, 0x8614UL, 0xaaf9UL, 0xd7e2UL, 0x980cUL, 0x14db1UL, 0x80004bfbUL, 0xf8c2UL, 0xe1b0UL, 0x1af94UL, 0x557UL, 0x8c89UL, 0x6aa3UL, 0xfb18UL, 0x1f6deUL, 0x590fUL, 0x8000b40fUL, 0x7fff2f9aUL},
    {0x1e48UL, 0xffff3b4dUL, 0xb671UL, 0x20a8UL, 0x8000868eUL, 0xdead726aUL, 0x572bUL, 0x5a43UL, 0x5f0UL, 0xdead26d5UL, 0x73adUL, 0x45a2UL, 0x80002e83UL, 0xdb88UL, 0x68a7UL, 0xdeadbe48UL, 0xb740UL, 0x6bbaUL, 0x80004333UL, 0xffff5e25UL, 0x4920UL, 0xff67UL, 0xeb91UL, 0x5083UL, 0x718aUL, 0xd550UL, 0xffff2ab3UL, 0x6369UL, 0xdead2ea1UL, 0xac4bUL},
    {0x1f526UL, 0x17ac0UL, 0x1498UL, 0x1eb19UL, 0x577fUL, 0xa057UL, 0xdead310fUL, 0xffff9672UL, 0xc29aUL, 0x13a83UL, 0xccccUL, 0xed10UL, 0x11aaUL, 0x7fff78fbUL, 0x7cfbUL, 0x9e49UL, 0x7fff2363UL, 0x1a72dUL, 0xffffbec8UL, 0xfffff0c7UL, 0xabc7UL, 0xa36UL, 0x7411UL, 0x7fffb094UL, 0xabf2UL, 0xffff4fcbUL, 0xffff8919UL, 0x4b27UL, 0x4105UL, 0xe03eUL},
    {0x2d4dUL, 0xf709UL, 0x3c4cUL, 0xb891UL, 0xf61aUL, 0x8000d74bUL, 0x8000dbdbUL, 0x66feUL, 0x69bcUL, 0x87f5UL, 0x4cd0UL, 0x800065d1UL, 0x10236UL, 0x7fff58dcUL, 0xffff2457UL, 0x9141UL, 0x7fff180fUL, 0xdead77ceUL, 0x9adeUL, 0x7ed9UL, 0xeaacUL, 0x1210fUL, 0xb54aUL, 0xf4e1UL, 0x68b1UL, 0x190fUL, 0x3fe2UL, 0xe20eUL, 0xea0aUL, 0x93a1UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xc3f350deUL, 0xa902f966UL, 0x127b4d61UL, 0x35bb922UL, 0x6a22af0dUL, 0xa5066a40UL, 0x2e0b3eb0UL, 0x2bf6ff9eUL, 0xb0d0861fUL, 0x3202bc8cUL, 0xd4237a1fUL, 0x7aa4559cUL, 0xe0e0ce8bUL, 0x924aaec3UL, 0x4170bbfeUL, 0xd1d689d7UL, 0x1049639cUL, 0x42e7da2aUL, 0xa3f1ebc3UL, 0xc2433828UL, 0x35378843UL, 0x20056fc4UL, 0x14b3f0e8UL, 0x28e5c06dUL, 0x91282ab6UL, 0xc8adf762UL, 0x1217666dUL, 0x84d07257UL, 0xd8eaaeb9UL, 0xe25c3886UL, 0xf1f25909UL, 0x876e1d1eUL, 0xd072e7aUL, 0xbf000954UL, 0x6a22bd83UL, 0x694bb95aUL, 0xf5d0653fUL, 0xed2ca030UL, 0xbd92951fUL, 0x8692866UL, 0xe8ce0344UL, 0x514aa0c2UL, 0x1610a0d3UL, 0xce42dfdaUL, 0x84174e0bUL, 0xc409c4e1UL, 0x28f2311eUL, 0x5b2a242bUL},
    {0xe271f3d3UL, 0x1f157516UL, 0xac45e66cUL, 0xb4ab0005UL, 0x228eb6cfUL, 0x4bed3e62UL, 0xb5a29bc6UL, 0x4aa8e2c6UL, 0xb78d4435UL, 0xe0c2e378UL, 0xa171750UL, 0x18f5d7f5UL, 0xb74eadbeUL, 0x2b9a2e1aUL, 0xfa28f063UL, 0xd885c3e0UL, 0x635ba6ccUL, 0xf40dc76fUL, 0xa721d400UL, 0xbb97578aUL, 0x8e18e78fUL, 0x90fb50b0UL, 0x57e05857UL, 0x21c20125UL, 0xa152c0c3UL, 0xfe882968UL, 0x8331e0e2UL, 0x5c4d8c71UL, 0xcd16e9dfUL, 0xa9831a03UL, 0xce1613f4UL, 0xefdee9ccUL, 0x40546b57UL, 0x48d0190cUL, 0xf90ed36fUL, 0x7a1b8d54UL, 0xdc44f121UL, 0x73b2da7aUL, 0x12e15e13UL, 0xa74608a2UL, 0x557b1147UL, 0x51cb2bc8UL, 0x3fb788f2UL, 0xfaa81440UL, 0xf810b044UL, 0xb41ee4c3UL, 0x4ce507f3UL, 0xc96fb99dUL},
    {0x1cbf2261UL, 0x202f36bdUL, 0x2adb2ec2UL, 0x1b7743d7UL, 0x812a61c5UL, 0x32a906caUL, 0x353472ebUL, 0x66ee3ae2UL, 0x35a44479UL, 0x139237e8UL, 0xfddeb7c0UL, 0xa7f50743UL, 0xfc1243cUL, 0x59107d60UL, 0x7d842bc2UL, 0x5e65e3a8UL, 0x78033fefUL, 0x729a8cd1UL, 0xd3aab1f4UL, 0x44f5671UL, 0x8f88aeedUL, 0x31e5ab66UL, 0x9c237c5bUL, 0xbea6b21cUL, 0xdfda837bUL, 0x55ce7dUL, 0x67c386beUL, 0x1f0568d8UL, 0xbed04c1fUL, 0x5347e343UL, 0x2a93f7f2UL, 0x8ffc02ccUL, 0x130b5309UL, 0x8bcf7ca0UL, 0x3b66d688UL, 0xd46b6f70UL, 0x3f3ad3baUL, 0x28d234d5UL, 0x55d2db4bUL, 0xac5c5953UL, 0xeb221be4UL, 0x5080cee3UL, 0xf5f481daUL, 0xe549b69aUL, 0x540389bfUL, 0x3a6aba78UL, 0xef30bb24UL, 0x9995a1f7UL},
    {0xf1140a91UL, 0xddd7b5c5UL, 0xa0708d3eUL, 0xb0abf723UL, 0xed3bfe26UL, 0x69aa5580UL, 0x9393c305UL, 0xe3bb1cabUL, 0xdcf77a61UL, 0x4a1a5e03UL, 0x9a962780UL, 0x26d53f91UL, 0x3502300fUL, 0xcf3c2c5dUL, 0xcb809ac8UL, 0xf3e9a651UL, 0xf2087e7fUL, 0x2a45142fUL, 0xa3daca7fUL, 0x97e693bfUL, 0x1bbbb277UL, 0xe50d19f7UL, 0x1255d3b5UL, 0x2884f33fUL, 0xc8000979UL, 0x5cda9cccUL, 0x8696e24bUL, 0x30d40e2bUL, 0x42fdece9UL, 0xd2de9786UL, 0x6b729274UL, 0x23cd84caUL, 0x7bf72e75UL, 0xdd2dc7ecUL, 0x23f1487fUL, 0x72816eafUL, 0x58549342UL, 0xd8a75c87UL, 0xc5edd049UL, 0x86c4b39UL, 0x64331f16UL, 0x7aeb4079UL, 0xf9428159UL, 0x7e0008e1UL, 0xeacf8ed8UL, 0x68807430UL, 0x2842598dUL, 0x9f0bd208UL},
};

static signed char f0(unsigned long a0, signed char a1, short a2);
static unsigned char f1(signed char a0, long a1, short a2);
static unsigned char f2(unsigned short a0, short a1, unsigned short a2);
static unsigned char f3(signed char a0, short a1, unsigned char a2);
static unsigned char f4(signed char a0, long a1, short a2);
static short f5(unsigned char a0, unsigned short a1, short a2);
static signed char f6(signed char a0, unsigned short a1, short a2);
static unsigned char f7(unsigned long a0, unsigned long a1, signed char a2);
static unsigned char f8(signed char a0, unsigned short a1, long a2);
static short f9(short a0, short a1, unsigned char a2);

static signed char f0(unsigned long a0, signed char a1, short a2)
{
    signed char v0 = (signed char)3;
    unsigned char i1, i2, i3, i4;
    a0 = (unsigned long)(((unsigned char)(t_s16[(((signed char)(a2))) & 3]) * (unsigned char)(((signed char)(t_s32[(((unsigned char)(a2))) & 3])))));
    if (((unsigned char)((*p_u32)) >> ((t_u8[(((3) && (g_u8[3]))) & 3]) & 7))) {
        g_u32[1] = (unsigned long)(((unsigned short)(((short)(a1) != (short)(g_s32[3]))) | (unsigned short)(((unsigned char)(t_u16[(((unsigned long)(g_s8[2]) - (unsigned long)(128))) & 3]) >= (unsigned short)(a1)))));
    }
    return (signed char)(((unsigned short)(a1) - (unsigned short)(g_s8[2])));
}

static unsigned char f1(signed char a0, long a1, short a2)
{
    unsigned long v0 = (unsigned long)1;
    unsigned char i1, i2, i3, i4;
    t_u16[(a0) & 3] = (unsigned short)(((unsigned short)(((unsigned char)(4660) & (unsigned char)(a1))) + (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((!(unsigned short)(a0))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(0xdeadbeefUL))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)((*p_u16)) & (unsigned char)(32767))) >> 2) & 255)]) >> 2) & 255)])));
    if (g_s16[1]) {
        a0 = (signed char)(((unsigned short)(((0x12345UL) ? (g_s8[3]) : (127))) | (unsigned short)(((unsigned short)(0xdeadbeefUL) & (unsigned short)(g_u16[1])))));
    } else {
        g_u32[2] = (unsigned long)(((unsigned char)((-(unsigned char)(t_u16[(((unsigned long)(t_u16[(((long)(a1) >> ((a2) & 31))) & 3]) + (unsigned long)(g_u8[1]))) & 3]))) + (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)((*p_u32)) / ((unsigned char)(t_s8[(t_s32[(t_s16[(((unsigned short)(0x7fffffffUL) & (unsigned short)(a1))) & 3]) & 3]) & 3]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u8[(((unsigned long)(t_u16[(v0) & 3]) & (unsigned long)(a0))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_u16[(((unsigned long)(t_u8[(((4660) && (g_u16[1]))) & 3]) >> ((a2) & 31))) & 3]) * (unsigned char)(g_s8[0]))) >> 2) & 255)]) >> 2) & 255)])));
    }
    return (unsigned char)(t_u32[(a0) & 3]);
}

static unsigned char f2(unsigned short a0, short a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)7;
    unsigned char i1, i2, i3, i4;
    if (a1 == 1) return 127;
    if (((unsigned long)(g_s16[1]) <= (unsigned short)(0x80000000UL))) {
        (*p_u16) = (unsigned short)(((long)(((unsigned char)(g_u16[3]) / ((unsigned char)(a2) | 1)))));
    }
    return (unsigned char)(t_s16[(((unsigned char)(a0) & (unsigned char)(v0))) & 3]);
}

static unsigned char f3(signed char a0, short a1, unsigned char a2)
{
    signed char v0 = (signed char)255;
    unsigned char i1, i2, i3, i4;
    if (t_u32[(((unsigned long)(a1) << (((*p_u32)) & 31))) & 3]) {
        t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(v0) << ((g_u8[1]) & 15))) >> 2) & 15) << 8) + (((unsigned short)(a1) >> 2) & 255)]) & 3] = (short)((~(unsigned short)(((unsigned char)(a0) * (unsigned char)(t_u8[(((unsigned short)(a1) >> ((g_u32[1]) & 15))) & 3])))));
    } else {
        a0 = (signed char)(((unsigned char)((-(unsigned char)(t_s32[((*p_u32)) & 3]))) >> ((((unsigned char)(0x8000U) >> (((*p_u32)) & 7))) & 7)));
    }
    return (unsigned char)((*p_u16));
}

static unsigned char f4(signed char a0, long a1, short a2)
{
    unsigned char i1, i2, i3, i4;
    return (unsigned char)(0);
}

static short f5(unsigned char a0, unsigned short a1, short a2)
{
    unsigned char i1, i2, i3, i4;
    return (short)(0);
}

static signed char f6(signed char a0, unsigned short a1, short a2)
{
    unsigned long v0 = (unsigned long)256;
    unsigned char i1, i2, i3, i4;
    if (a0 == 1) return t_s32[(((unsigned short)(2) != (unsigned long)(0xffffffffUL))) & 3];
    t_s32[(((unsigned short)(a0))) & 3] = (long)(((short)(((short)(7) >> ((t_s32[(((unsigned short)(t_u32[(((long)((*p_u16)) > (long)((*p_u16)))) & 3]) << ((g_u32[0]) & 15))) & 3]) & 15))) >> ((((short)(a0) >= (signed char)(a1))) & 15)));
    g_s8[3] = (signed char)(((unsigned short)(((unsigned long)((*p_u16)) ^ (unsigned long)(g_u16[1]))) / ((unsigned short)(((unsigned long)(g_u32[1]) >> ((128) & 31))) | 1)));
    if (g_s32[0]) {
        t_u16[(((short)(a0) == (unsigned long)(g_u8[1]))) & 3] = (unsigned short)(((unsigned long)(((unsigned char)(g_u8[2]))) & (unsigned long)(v0)));
    }
    return (signed char)(a2);
}

static unsigned char f7(unsigned long a0, unsigned long a1, signed char a2)
{
    signed char v0 = (signed char)0x8000U;
    unsigned long v1 = (unsigned long)0x1fd;
    unsigned short v2 = (unsigned short)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    g_s16[1] = (short)(0);
    t_s8[(0) & 3] = (signed char)(((signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u32[0]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a2) & (unsigned char)(v1))) >> 2) & 255)])));
    t_u16[(((unsigned char)(v2) >> (0))) & 3] = (unsigned short)(f4(f5(200, v1, ((const unsigned char *)0x00A000)[(unsigned short)(0) + (((unsigned short)(((unsigned char)(0) % ((unsigned char)(g_u8[1]) | 1))) >> 2) & 255)]), (0), (0)));
    return (unsigned char)(0);
}

static unsigned char f8(signed char a0, unsigned short a1, long a2)
{
    short v0 = (short)1;
    short v1 = (short)0xdeadbeefUL;
    short v2 = (short)2;
    unsigned char i1, i2, i3, i4;
    v2 = (short)(f2(((unsigned short)(1) % ((unsigned short)(g_s8[3]) | 1)), 3, 2));
    a1 = (unsigned short)(((unsigned short)(f5(t_s16[(((unsigned short)(a1) == (unsigned long)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u16[((-(unsigned char)(v1))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_s32[(v0) & 3]) * (unsigned short)(t_s32[(((unsigned long)(0xffffffffUL) ^ (unsigned long)(7))) & 3]))) >> 2) & 255)]) & 3]))) & 3], t_s32[(((unsigned long)(t_s16[(f1(((unsigned long)(g_s16[0]) >> (((*p_u16)) & 31)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((!(unsigned short)((*p_u32)))) >> 2) & 15) << 8) + (((unsigned short)(((short)(a1) < (short)(g_u8[1]))) >> 2) & 255)], 0x80000000UL)) & 3]) >> ((a2) & 31))) & 3], 32767)) | (unsigned short)(32767)));
    g_s8[1] = (signed char)(f2(((unsigned char)((*p_u16)) - (unsigned char)(v1)), ((v1) && (128)), 2));
    return (unsigned char)(((f3(g_u32[3], v0, ((unsigned long)(t_s8[(g_u16[0]) & 3])))) || (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a2) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s8[(((unsigned long)(0x12345UL) | (unsigned long)((*p_u8)))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a1))) >> 2) & 255)]) >> 2) & 255)])));
}

static short f9(short a0, short a1, unsigned char a2)
{
    long v0 = (long)0xdeadbeefUL;
    unsigned long v1 = (unsigned long)0x8000U;
    unsigned short v2 = (unsigned short)255;
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[((((*p_u32)) && (g_s32[1]))) & 3];
    (void)f6((~(unsigned short)(0xffffffffUL)), f0(0, 32768, ((unsigned char)(0) << ((t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0x8000U) >> 2) & 15) << 8) + (((unsigned short)(((long)(g_u8[3]))) >> 2) & 255)]) & 3]) & 7))), f1(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(0xffffffffUL))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_u32[2]) & (unsigned short)(0x12345UL))) >> 2) & 255)], 2, 0));
    v1 |= (unsigned long)(f3(2, 32767, (!(unsigned short)((*p_u32)))));
    a2 -= (unsigned char)(((unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(t_s8[(((unsigned char)(t_s8[(0x10000UL) & 3]) * (unsigned char)(0x8000U))) & 3]) >= (long)(4660))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(v0) / ((unsigned char)(t_u8[(((unsigned long)(g_u16[0]) << ((g_u8[1]) & 31))) & 3]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_s16[1]))) >> 2) & 255)]) >> 2) & 255)])));
    return (short)(f6(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_u8[2]) | (unsigned char)(v2))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(0) == (short)(g_u8[3]))) >> 2) & 255)], f0(((unsigned long)(a1)), 200, ((unsigned char)(g_s32[1]) << ((v0) & 7))), ((unsigned char)((*p_u16)) & (unsigned char)(a0))));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (signed char)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (long)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (short)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (short)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((signed char)fz_in[j][12], (long)fz_in[j][13], (short)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((unsigned char)fz_in[j][15], (unsigned short)fz_in[j][16], (short)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((signed char)fz_in[j][18], (unsigned short)fz_in[j][19], (short)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((unsigned long)fz_in[j][21], (unsigned long)fz_in[j][22], (signed char)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((signed char)fz_in[j][24], (unsigned short)fz_in[j][25], (long)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((short)fz_in[j][27], (short)fz_in[j][28], (unsigned char)fz_in[j][29]);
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

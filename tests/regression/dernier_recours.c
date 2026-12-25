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
    {0xdead3be6UL, 0x7556UL, 0x3b9aUL, 0x45d3UL, 0x7fffa520UL, 0xe54aUL, 0xb0c4UL, 0x1bed1UL, 0x7fff8fedUL, 0x8000fa36UL, 0x74d7UL, 0x19afUL, 0x8000d419UL, 0xdeada50cUL, 0x800027eeUL, 0xdead8bdfUL, 0xffffdf7cUL, 0x1a0d9UL, 0x80002f30UL, 0xdead2c56UL, 0xaa71UL, 0x54bdUL, 0x8cf4UL, 0xce7cUL, 0x8000f123UL, 0xffff9ce0UL, 0x7344UL, 0x8873UL, 0x80003115UL, 0x731dUL},
    {0x75f6UL, 0xa75UL, 0x7fffea31UL, 0x1395UL, 0x33d6UL, 0xa640UL, 0xa932UL, 0x8655UL, 0xdeada15aUL, 0xda69UL, 0xfacbUL, 0x7fff8ae2UL, 0x8e1aUL, 0xdeadf277UL, 0x5e68UL, 0x27eaUL, 0x3085UL, 0x1438UL, 0x12782UL, 0xacccUL, 0x124d5UL, 0x9a49UL, 0xd2fdUL, 0x3ec8UL, 0xa938UL, 0x6bf0UL, 0x4809UL, 0x7fff661cUL, 0x10084UL, 0xdeadb33fUL},
    {0x6fdUL, 0x3d7UL, 0x54e6UL, 0x5a3UL, 0xfffff4a3UL, 0xe616UL, 0x182dUL, 0x9ee9UL, 0x1081UL, 0x6c19UL, 0xb9c9UL, 0xffff8e0eUL, 0x800057b2UL, 0xa95fUL, 0x9e91UL, 0x19aeUL, 0x14e2UL, 0x7fff4fa8UL, 0x80009a86UL, 0x3cf1UL, 0x5be1UL, 0xda3dUL, 0x5278UL, 0x80004e95UL, 0x55c9UL, 0x8682UL, 0xd0ddUL, 0x8521UL, 0xd82UL, 0x1b7aaUL},
    {0x5d86UL, 0xbc0dUL, 0xdeadaa8bUL, 0x37f5UL, 0x76f0UL, 0x9346UL, 0x1a6aaUL, 0xffffd855UL, 0x507cUL, 0x5e08UL, 0x3a76UL, 0x693cUL, 0x1f035UL, 0x7fff965cUL, 0x9dbdUL, 0x1d13cUL, 0x4678UL, 0x373eUL, 0x8cfaUL, 0x8e7fUL, 0x647UL, 0xfa79UL, 0x39beUL, 0xd506UL, 0xd759UL, 0xdeadef53UL, 0x1ff1bUL, 0x8000005fUL, 0xd383UL, 0xd6afUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xa8bfff4cUL, 0x78f3f95bUL, 0x6a244dd0UL, 0xdde9925fUL, 0x6bc0bef5UL, 0xc135ed92UL, 0x4cf2eadaUL, 0x3c8187f2UL, 0xc3f45eb6UL, 0x8a55013cUL, 0xc0a3b89fUL, 0x17f6065cUL, 0x40ba69a6UL, 0xd5992eb6UL, 0x82a9aa9aUL, 0xcc6d840cUL, 0x39c8f885UL, 0x55b6be61UL, 0xc8609ff5UL, 0xe38d437aUL, 0xd77141b8UL, 0xdc71ee90UL, 0x620c0072UL, 0xb11d2ccfUL, 0x48507223UL, 0x513fe54UL, 0x126f71a1UL, 0xef32c411UL, 0x15922adaUL, 0x35d7a299UL, 0xd8616a3aUL, 0x1fd9a57aUL, 0xefb8b7ecUL, 0xa14b020dUL, 0x2291793aUL, 0xe98bebe4UL, 0x1e67a513UL, 0x488dcfa4UL, 0x754ec810UL, 0xe2d56692UL, 0x94de3671UL, 0x69ce23daUL, 0xaffdd05cUL, 0x892c0baUL, 0x18956fd3UL, 0x6a714043UL, 0x35b511b3UL, 0x73d1f3f4UL},
    {0x2ae4a3c5UL, 0xf37c2a57UL, 0x52cbe785UL, 0xb122ef9aUL, 0x8c85bbd5UL, 0x2eec6d9bUL, 0x11a1c85aUL, 0xcd2485e1UL, 0xb6e30465UL, 0x3972d33eUL, 0xdccaf988UL, 0x232f9f90UL, 0xfcc5b072UL, 0xc9a8b250UL, 0x69ab257cUL, 0x956965b3UL, 0x440be484UL, 0xddc0edafUL, 0xa510a733UL, 0x717b9484UL, 0x3840fc18UL, 0xd86e2bd4UL, 0xd1d61044UL, 0xf4ec0b1bUL, 0x6288deb7UL, 0xe74735eaUL, 0x7632a857UL, 0xe35a6de9UL, 0x8e838172UL, 0xb252b0b8UL, 0xee028ba6UL, 0x5a6d15efUL, 0x353ba942UL, 0x253190d7UL, 0x3d2b14d7UL, 0x4e701e6cUL, 0x418a289eUL, 0xd7023f1eUL, 0xad69250fUL, 0xa5251a48UL, 0xe937da8fUL, 0xbe8c4c3cUL, 0x56199fbbUL, 0xcf2691eUL, 0xc0c778beUL, 0xff4bdaa0UL, 0xdf52339fUL, 0xc7a19b27UL},
    {0xbafb482bUL, 0x5535d5f1UL, 0xa09649adUL, 0x72861568UL, 0xbd23f218UL, 0xab42d622UL, 0x2982f62bUL, 0x85d776d7UL, 0x62b0c5c4UL, 0x94669701UL, 0x105bcf3bUL, 0x4c603518UL, 0xfe855cd6UL, 0x2639036eUL, 0xdc0d99b0UL, 0x1f2187f5UL, 0xbdd735b0UL, 0xdc1aaf63UL, 0x5ebc8e08UL, 0x7faa57c8UL, 0x5342f16cUL, 0x333714d6UL, 0x91a9e889UL, 0x295807e4UL, 0xdbe5d1c8UL, 0x42f6337eUL, 0x19c2dbd3UL, 0xa28ed099UL, 0xfbe86552UL, 0xb3b65c91UL, 0xc57c8c74UL, 0x56a874fbUL, 0x932cc76fUL, 0x3bce8b60UL, 0x1f525426UL, 0xef365edbUL, 0x5dc76766UL, 0xc12114caUL, 0x7d061d12UL, 0xec541294UL, 0xfffa725bUL, 0x275e1edbUL, 0x91fb34eeUL, 0xd2e8ea1dUL, 0xbfdee19dUL, 0x86d1ac87UL, 0x4c3bdc36UL, 0x363754b5UL},
    {0x937beac9UL, 0x388dc02aUL, 0x7f4a0616UL, 0xb0f9d4cfUL, 0x459e524eUL, 0x3c31a469UL, 0xdae63e31UL, 0x31c524e9UL, 0x26192af3UL, 0xffeca48fUL, 0xff466211UL, 0x846ffed7UL, 0x467ad6ebUL, 0x50b850d5UL, 0xf13cbeafUL, 0x1d4388a8UL, 0x8ddff549UL, 0xe5e9b6b2UL, 0xc211bb46UL, 0x45553d28UL, 0x831b6fc0UL, 0x8587f54bUL, 0xf053e4e3UL, 0x1549032aUL, 0x6c3438a7UL, 0x872d4999UL, 0x8b9169b6UL, 0xf77811cdUL, 0x2e0b94bUL, 0x2b990937UL, 0x82cde1edUL, 0x3bf7a239UL, 0xd62fa3a9UL, 0xd1be1161UL, 0x4d85a037UL, 0xc5a7c5a4UL, 0xaacc88c6UL, 0xf5266f9eUL, 0xf733909bUL, 0xeb664085UL, 0xa7247274UL, 0xfda0842cUL, 0x39c1cdf7UL, 0x20a67ff4UL, 0x9f9228a6UL, 0xe9640f38UL, 0xc86c8672UL, 0xb5aade4eUL},
};

static unsigned short f0(unsigned short a0, signed char a1, unsigned short a2);
static short f1(unsigned char a0, unsigned long a1, long a2);
static signed char f2(short a0, long a1, short a2);
static signed char f3(unsigned char a0, short a1, unsigned short a2);
static short f4(unsigned long a0, unsigned short a1, signed char a2);
static long f5(signed char a0, unsigned char a1, unsigned short a2);
static unsigned char f6(long a0, short a1, short a2);
static signed char f7(unsigned short a0, long a1, unsigned short a2);
static unsigned long f8(unsigned char a0, unsigned short a1, unsigned char a2);
static signed char f9(unsigned short a0, unsigned long a1, unsigned char a2);

static unsigned short f0(unsigned short a0, signed char a1, unsigned short a2)
{
    long v0 = (long)1;
    unsigned char i1, i2, i3, i4;
    if (((unsigned long)((*p_u8)) - (unsigned long)(g_s32[1]))) {
        t_s32[(((unsigned short)((*p_u32)) ^ (unsigned short)(g_u16[1]))) & 3] = (long)(((unsigned short)(((unsigned char)(t_u32[(((unsigned char)(0x12345UL) >> ((t_u16[(t_u8[(((unsigned char)(128) - (unsigned char)(a0))) & 3]) & 3]) & 7))) & 3]) / ((unsigned char)(v0) | 1))) < (unsigned long)(((unsigned long)(g_u32[3]) >= (unsigned short)(a0)))));
    }
    return (unsigned short)(((unsigned char)((*p_u16)) >> ((a2) & 7)));
}

static short f1(unsigned char a0, unsigned long a1, long a2)
{
    unsigned long v0 = (unsigned long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    if (a0 == 0) return 0x10000UL;
    g_u32[2] = (unsigned long)(((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u8[(((unsigned char)(g_u16[3]) + (unsigned char)(t_u32[(((unsigned short)(32767) * (unsigned short)(a2))) & 3]))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a2) <= (signed char)(g_u16[3]))) >> 2) & 255)]) + (unsigned short)(((unsigned char)(v0) * (unsigned char)(0x12345UL)))));
    g_u16[3] = (unsigned short)(((unsigned short)(((unsigned short)(t_s8[(((unsigned char)(5) % ((unsigned char)(a0) | 1))) & 3]) + (unsigned short)(t_u32[(((unsigned short)(t_u32[(((unsigned char)(a0) < (short)((*p_u8)))) & 3]) * (unsigned short)(g_s8[0]))) & 3])))));
    return (short)(t_u32[(((short)(g_u8[3]))) & 3]);
}

static signed char f2(short a0, long a1, short a2)
{
    long v0 = (long)7;
    unsigned char i1, i2, i3, i4;
    t_u32[(((unsigned char)(256) / ((unsigned char)(a1) | 1))) & 3] = (unsigned long)(g_u16[2]);
    if ((~(unsigned short)(0x12345UL))) {
        v0 = (long)(g_u16[1]);
    } else {
        (*p_u32) = (unsigned long)(g_u32[1]);
    }
    return (signed char)(a2);
}

static signed char f3(unsigned char a0, short a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(v0) & (unsigned short)(128))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(g_u8[1]) < (unsigned long)(3))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(g_u32[3]) >> ((0xffffffffUL) & 7))) >> 2) & 15) << 8) + (((unsigned short)(g_s32[1]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(g_s16[3]) >> 2) & 255)]) & 3]) + (unsigned long)(a1))) >> 2) & 255)]) {
        a2 = (unsigned short)((-(unsigned long)(((v0) ? ((*p_u16)) : (0xdeadbeefUL)))));
    } else {
        t_u8[(g_u32[0]) & 3] = (unsigned char)(((long)(v0) != (short)(((unsigned long)(a2) - (unsigned long)(0x8000U)))));
    }
    return (signed char)(a0);
}

static short f4(unsigned long a0, unsigned short a1, signed char a2)
{
    unsigned short v0 = (unsigned short)255;
    unsigned char i1, i2, i3, i4;
    return (short)(((unsigned char)(a2) | (unsigned char)(g_u32[2])));
}

static long f5(signed char a0, unsigned char a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)1;
    unsigned char i1, i2, i3, i4;
    if (a2 == 0) return a1;
    a0 = (signed char)(((unsigned char)(((long)(128))) & (unsigned char)(((unsigned short)((*p_u8)) % ((unsigned short)(0x7fffffffUL) | 1)))));
    if (((short)((*p_u8)) >> (((*p_u32)) & 15))) {
        a0 = (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(3) / ((unsigned short)(256) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(0x8000U) & (unsigned char)(t_s8[(a0) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(v0))) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(g_u32[1]) >> 2) & 255)]);
    } else {
        (*p_u16) = (unsigned short)(a1);
    }
    return (long)(g_s16[0]);
}

static unsigned char f6(long a0, short a1, short a2)
{
    signed char v0 = (signed char)0x8000U;
    unsigned char i1, i2, i3, i4;
    if (a2 == 0) return 4660;
    return (unsigned char)(((signed char)(a1) >> ((t_u8[((*p_u16)) & 3]) & 7)));
}

static signed char f7(unsigned short a0, long a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)255;
    long v1 = (long)7;
    short v2 = (short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (((unsigned char)(f3(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(g_u32[0]) - (unsigned long)(127))) >> 2) & 15) << 8) + (((unsigned short)(127) >> 2) & 255)]) & 3], ((unsigned char)(t_s32[(((signed char)(t_s8[(((unsigned short)(t_u16[(((g_u32[3]) && (0x8000U))) & 3]) * (unsigned short)(g_s16[2]))) & 3]) != (unsigned short)(g_u32[1]))) & 3]) << ((4660) & 7)), ((unsigned short)(t_u32[(((unsigned long)((*p_u16)) > (short)((*p_u8)))) & 3]) % ((unsigned short)(7) | 1)))) * (unsigned char)(g_u32[3]))) {
        g_s8[2] = (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(t_u32[(a0) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(0x8000U) >> 2) & 255)]);
        a1 = (long)((unsigned long)a1 + (unsigned long)(((unsigned long)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u16)) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_s8[1]) % ((unsigned short)((*p_u16)) | 1))) >> 2) & 255)]) & 3]) | (unsigned long)(f1(((unsigned long)(32767) <= (unsigned long)(a2)), ((unsigned char)(t_u32[(v0) & 3])), 0)))));
    } else {
        g_u16[3] = (unsigned short)(a0);
        (*p_u16) ^= (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((a1) && (t_u16[(((unsigned long)(32767) | (unsigned long)(t_s8[(((unsigned short)(32767) * (unsigned short)(t_u32[((*p_u32)) & 3]))) & 3]))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(a0) >> ((g_s8[2]) & 7))) >> 2) & 255)]);
    }
    (*p_u8) = (unsigned char)(f6(((unsigned char)((*p_u32)) / ((unsigned char)(0) | 1)), ((signed char)(1) >> ((t_u16[(g_u32[1]) & 3]) & 7)), (*p_u16)));
    for (i1 = 0; i1 < 5; i1++) {
        for (i2 = 0; i2 < 1; i2++) {
            g_s32[1] = (long)(f0(g_u32[1], ((unsigned short)(t_u8[(((unsigned char)(t_s16[(((unsigned char)(a2) & (unsigned char)(0x8000U))) & 3]) - (unsigned char)(127))) & 3]) % ((unsigned short)(3) | 1)), ((127) && (g_s16[2]))));
        }
        (void)f2(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a1) / ((unsigned char)(0x12345UL) | 1))) >> 2) & 15) << 8) + (((unsigned short)(t_u32[(32767) & 3]) >> 2) & 255)], ((0x80000000UL) || (a1)), f1(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u16)) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_u16[2]) ^ (unsigned char)(128))) >> 2) & 255)]) & 3]) && (g_u8[2]))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(256) - (unsigned char)(t_s16[((!(unsigned char)(v1))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((a2) ? ((*p_u8)) : (a1))) >> 2) & 255)]) & 3]) >= (long)((*p_u32)))) >> 2) & 255)], 300, 2));
        for (i2 = 0; i2 < 3; i2++) {
            t_u16[(g_u16[1]) & 3] = (unsigned short)(f0(1, v1, ((signed char)(2) >> ((t_u8[(((unsigned long)(32767))) & 3]) & 7))));
            (*p_u16) = (unsigned short)(f1(((short)(a0) <= (signed char)(v2)), 0, 300));
            a1 = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a1) - (unsigned char)(t_u32[(((unsigned long)(v1) <= (unsigned short)((*p_u16)))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(t_s8[(((unsigned long)(a0) > (long)(t_s8[(((g_s16[1]) || (5))) & 3]))) & 3]) >> 2) & 255)]);
        }
    }
    if (((unsigned long)((((*p_u32)) || (t_u32[(f5(((unsigned short)(t_u32[(((short)(128))) & 3]) % ((unsigned short)(a0) | 1)), 7, ((unsigned char)(0x7fffffffUL)))) & 3]))) & (unsigned long)(((unsigned long)(0x8000U) | (unsigned long)(t_s8[(((unsigned char)(v1) << ((1) & 7))) & 3]))))) {
        if (((((unsigned long)(0) << ((t_u8[(a0) & 3]) & 31))) && (((unsigned long)(4660) ^ (unsigned long)(t_u8[(((unsigned short)(g_u16[1]) << ((v2) & 15))) & 3]))))) {
            g_u8[0] = (unsigned char)(f3(((unsigned short)(a1)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s8[2]) >> 2) & 15) << 8) + (((unsigned short)((-(unsigned long)(a1))) >> 2) & 255)], 0xffffffffUL));
            v1 = (long)(((f3(((a0) ? ((*p_u32)) : ((*p_u8))), 3, 3)) ? (f1(((short)(t_u8[(a2) & 3]) >> ((v0) & 15)), 300, 2)) : ((~(unsigned char)(t_s8[(((unsigned long)(t_u8[(((unsigned long)(t_u16[(a2) & 3]) + (unsigned long)(g_s32[1]))) & 3]) + (unsigned long)(0x7fffffffUL))) & 3])))));
            (*p_u16) = (unsigned short)(((unsigned long)(g_s32[1]) - (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(v0) >> ((t_s16[((*p_u32)) & 3]) & 31))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_s32[0]) - (unsigned short)(a2))) >> 2) & 255)])));
        } else {
            a2 = (unsigned short)(f6(0x80000000UL, ((unsigned long)(0x80000000UL) >> ((g_u32[1]) & 31)), ((unsigned short)((*p_u8)) >> ((g_u32[2]) & 15))));
            (*p_u32) = (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(v1) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_u16[2]) >> ((t_u16[(((unsigned long)((*p_u32)) - (unsigned long)(a0))) & 3]) & 15))) >> 2) & 255)]);
        }
        g_s16[2] = (short)(((unsigned long)(((unsigned char)(0xdeadbeefUL) * (unsigned char)(t_u16[(((unsigned short)(0xdeadbeefUL) >> (((*p_u8)) & 15))) & 3]))) + (unsigned long)(f3(((unsigned char)(g_s8[2]) <= (unsigned long)((*p_u8))), ((unsigned short)(a2) > (unsigned short)(v0)), g_s8[3]))));
    } else {
        g_u8[3] += (unsigned char)(f0(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_s32[2]) % ((unsigned short)(g_s8[0]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((-(unsigned char)((*p_u8)))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)((*p_u8)) & (unsigned long)(0x8000U))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(g_u16[0]) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((long)(g_s32[0]) >= (short)(g_u8[1]))) >> 2) & 255)]) & 3], 3, ((short)(a2) >> ((3) & 15))));
    }
    a2 = (unsigned short)(f2(2, 100, ((unsigned char)(a0) ^ (unsigned char)(t_u16[(((unsigned char)(g_u16[3]))) & 3]))));
    return (signed char)(((((unsigned short)(v1) != (unsigned long)(32767))) ? (((g_u8[1]) ? (g_s8[2]) : (a1))) : (((unsigned long)((*p_u32)) >> ((g_u32[2]) & 31)))));
}

static unsigned long f8(unsigned char a0, unsigned short a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)0xdeadbeefUL;
    short v1 = (short)32767;
    long v2 = (long)128;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = (unsigned long)(((long)(f4(g_u32[1], ((t_u32[(((unsigned char)((*p_u32)) != (unsigned char)(t_s32[(((t_s16[(((unsigned short)(g_s8[3]) / ((unsigned short)(32767) | 1))) & 3]) ? (a0) : ((*p_u32)))) & 3]))) & 3]) ? (g_s16[1]) : (t_s16[(g_u8[1]) & 3])), 3))));
    a1 = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(2))) >> 2) & 15) << 8) + (((unsigned short)(1) >> 2) & 255)]);
    (*p_u32) = (unsigned long)(((signed char)(a2) >> ((((unsigned short)(t_u32[(((unsigned short)(g_s8[2]) * (unsigned short)(g_u16[3]))) & 3]) | (unsigned short)(t_u32[(f6(t_u32[(((0xffffU) && (g_u8[1]))) & 3], a1, (*p_u8))) & 3]))) & 7)));
    p_u8 = &t_u8[(a2) & 3];
    t_s8[(((unsigned short)(7) - (unsigned short)(v0))) & 3] = (signed char)(f0(100, ((t_u16[(((unsigned short)(v2) * (unsigned short)(0x12345UL))) & 3]) ? (v1) : (g_u32[2])), ((unsigned char)(v1))));
    p_u32 = &t_u32[(((unsigned long)(a0) << ((g_u8[2]) & 31))) & 3];
    return (unsigned long)(f2(g_s16[1], ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(2) >> ((1) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(a1))) >> 2) & 255)], ((unsigned char)(g_s32[3]) - (unsigned char)(v0))));
}

static signed char f9(unsigned short a0, unsigned long a1, unsigned char a2)
{
    signed char v0 = (signed char)0x10000UL;
    unsigned char v1 = (unsigned char)127;
    short v2 = (short)7;
    unsigned char i1, i2, i3, i4;
    g_u8[1] = (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a1) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u16)) >> 2) & 15) << 8) + (((unsigned short)(v2) >> 2) & 255)]) >> 2) & 255)]);
    g_s32[2] = (long)(g_s8[1]);
    return (signed char)((!(unsigned char)(f3(0xffffU, 7, 100))));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (signed char)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((unsigned char)fz_in[j][3], (unsigned long)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((short)fz_in[j][6], (long)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((unsigned char)fz_in[j][9], (short)fz_in[j][10], (unsigned short)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (unsigned short)fz_in[j][13], (signed char)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (unsigned char)fz_in[j][16], (unsigned short)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((long)fz_in[j][18], (short)fz_in[j][19], (short)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((unsigned short)fz_in[j][21], (long)fz_in[j][22], (unsigned short)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((unsigned char)fz_in[j][24], (unsigned short)fz_in[j][25], (unsigned char)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((unsigned short)fz_in[j][27], (unsigned long)fz_in[j][28], (unsigned char)fz_in[j][29]);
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

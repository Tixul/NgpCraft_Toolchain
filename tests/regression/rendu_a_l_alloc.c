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
    {0xb89cUL, 0x16bbUL, 0x1aea2UL, 0x1ac7UL, 0x7fff34a8UL, 0x80005c14UL, 0x10db6UL, 0x8b9bUL, 0x3089UL, 0xb923UL, 0xd51UL, 0xffffa571UL, 0x16eeeUL, 0x1e76UL, 0x7fff638fUL, 0x7baUL, 0xdeadc647UL, 0xb082UL, 0x5036UL, 0x1727UL, 0x5990UL, 0xffff19d8UL, 0xdeadd47dUL, 0xa672UL, 0x6dcfUL, 0x32d7UL, 0x9367UL, 0x1df2UL, 0xdead2e5fUL, 0xfe7UL},
    {0x7fffc074UL, 0x12929UL, 0x3848UL, 0xf0c4UL, 0x5c92UL, 0x33d2UL, 0x362dUL, 0xf6caUL, 0x6588UL, 0xfd20UL, 0x4abcUL, 0x4db1UL, 0x7fffdd7bUL, 0xab07UL, 0x2bd0UL, 0x5f85UL, 0x13531UL, 0x32b3UL, 0x7fff30ecUL, 0xffffd8e4UL, 0x80c1UL, 0x84b6UL, 0x17db2UL, 0x9dafUL, 0x71c6UL, 0xdead000bUL, 0xeb3eUL, 0xfb73UL, 0x7fff4252UL, 0x597bUL},
    {0x91aeUL, 0x7518UL, 0x7fff2269UL, 0x7fff75daUL, 0x7fffbe02UL, 0x7fffa77fUL, 0xffff3e44UL, 0x2a51UL, 0x67f0UL, 0x7fff5fc3UL, 0x5c41UL, 0xdeadcf03UL, 0xdeadbfd0UL, 0xea9dUL, 0x7fff1d11UL, 0xc1dbUL, 0x9f95UL, 0xba9UL, 0xe9edUL, 0x6e16UL, 0xafb9UL, 0xbafbUL, 0x8d78UL, 0xb1efUL, 0x9c10UL, 0x3fcbUL, 0x9217UL, 0x52b1UL, 0x5f7fUL, 0x1b574UL},
    {0x966cUL, 0xc2c1UL, 0xb0e1UL, 0xadc8UL, 0x7fffe806UL, 0x956UL, 0x8239UL, 0x656aUL, 0x8e25UL, 0xdead827aUL, 0x225fUL, 0xd7e3UL, 0x33beUL, 0xffffe562UL, 0x2010UL, 0xd5c3UL, 0xffff8257UL, 0x800025f3UL, 0xd72bUL, 0x103d8UL, 0xffff7f9aUL, 0x380cUL, 0x504fUL, 0xad02UL, 0x5987UL, 0xffff0ed9UL, 0x7fff975eUL, 0xdead3eb2UL, 0xf67aUL, 0xb75fUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x682a45fdUL, 0xc36d5dadUL, 0x12d6d95fUL, 0xa3e3f2f2UL, 0x46ba40bfUL, 0x12062d82UL, 0x3b6db6bUL, 0xe43ca808UL, 0x1fade9adUL, 0x6c3283ccUL, 0xb48dec65UL, 0xefc38784UL, 0xce08431fUL, 0x1f9fa9ffUL, 0xcd6f9c50UL, 0xd4fc93f9UL, 0xc6b4b926UL, 0x21bf11fdUL, 0x9a39d9d0UL, 0xc24463fbUL, 0x7f58bd28UL, 0xd193ddf5UL, 0xae171d73UL, 0x4e14f8daUL, 0xda15dce8UL, 0xc285b21cUL, 0x84a1b37aUL, 0x30bc9711UL, 0xfbf9265UL, 0x20ab3aeaUL, 0x99b9e676UL, 0xcdd3d74fUL, 0x7e0872cdUL, 0xa55f5063UL, 0x83e93f6fUL, 0x8c10fa00UL, 0xff4fd73aUL, 0x55b1cbd8UL, 0x5e49c9bfUL, 0x86e79f66UL, 0x73294d20UL, 0x11df84ddUL, 0x3a28a2f7UL, 0x46934f64UL, 0x72401054UL, 0x7abecbc8UL, 0xb32f6596UL, 0x98936698UL},
    {0x846309eUL, 0xf76da65bUL, 0xbada1263UL, 0xc382017bUL, 0xe61ce3d2UL, 0xd85f2ab9UL, 0x6d90529cUL, 0x3f680e7UL, 0xff055f38UL, 0x143059abUL, 0x1fe46795UL, 0x895d71f4UL, 0x9f4600eaUL, 0xea54f55dUL, 0x439d45b4UL, 0xe78a7db8UL, 0x5fd30f85UL, 0x27e31bb8UL, 0x69240474UL, 0x447c3af3UL, 0xc87d3f2bUL, 0x7b6c621fUL, 0xf6e1c1ccUL, 0x7e3e333bUL, 0x36e042ddUL, 0x21b3580aUL, 0xedeb5aa6UL, 0x64dec21aUL, 0xc6592d1aUL, 0x2b51416cUL, 0x2a3fe4a3UL, 0x43232bb1UL, 0x163f2f2cUL, 0x866e5066UL, 0x4fa995f7UL, 0xea8990a2UL, 0xc0fc267cUL, 0x51b97d64UL, 0x9aca704UL, 0x9a197a2eUL, 0xaac49168UL, 0xda3bf1f2UL, 0xc92ddfbdUL, 0x73a2173dUL, 0xe658e039UL, 0x3026043fUL, 0xa63b77e3UL, 0x4c770f31UL},
    {0xb03e591UL, 0x2b85b9c0UL, 0x1f982b54UL, 0xf36e05fdUL, 0xd19a483fUL, 0x75e3b790UL, 0x9880c167UL, 0xba096527UL, 0x77dfd8eaUL, 0x98f4425dUL, 0x83a07230UL, 0x29215bc5UL, 0xcff0c13fUL, 0x4c61fdb9UL, 0x7e34bb48UL, 0xff884f7fUL, 0xabf95c0fUL, 0xc52306a4UL, 0xe08415ffUL, 0x6e115ee1UL, 0x79f56841UL, 0x3343b78dUL, 0x51756ff8UL, 0x35c64218UL, 0xefea448eUL, 0x5c019a98UL, 0xe2544db8UL, 0x2e0fc04eUL, 0x348ac191UL, 0xeabc5660UL, 0x15f0e2e1UL, 0x58bd25a9UL, 0xb2944ae6UL, 0xe11998ddUL, 0x4661b1d5UL, 0xa629b1a3UL, 0xf76f5b0eUL, 0x6d160e3dUL, 0x5e48a63UL, 0x53401453UL, 0xf52fa5d5UL, 0x4c92cbccUL, 0x19db4fe7UL, 0x5a1f4606UL, 0xf3b81af2UL, 0x6b72c262UL, 0x8c0a2f90UL, 0x3e6e3002UL},
    {0x83a22f4aUL, 0x2b441244UL, 0x9c24eb76UL, 0x2c62b49dUL, 0xac883670UL, 0x9aef16f0UL, 0xa9805253UL, 0xc0b3c053UL, 0x5b31f1e6UL, 0x42c87c80UL, 0x98d3ace9UL, 0xa0858346UL, 0x56932951UL, 0x22f70c9bUL, 0xd02bb5a5UL, 0x9ede1115UL, 0x1f6503a0UL, 0x33f59fccUL, 0xfee37e5eUL, 0x2b55a9faUL, 0xf0109a78UL, 0xd75f675dUL, 0x4881d7ddUL, 0x7fc4459bUL, 0xcc662e99UL, 0xa987535aUL, 0xb9b7cab1UL, 0xe8fbd26cUL, 0x695fab2bUL, 0xdf55a45bUL, 0xe9a3bde6UL, 0xb4d3a379UL, 0x3a54a00eUL, 0x4f7115bdUL, 0x2d4ba908UL, 0xa993459aUL, 0x58d728f6UL, 0x17e40eefUL, 0xdd07cb51UL, 0x6befbaa8UL, 0x75d54caeUL, 0xfaf62e5aUL, 0x3c099687UL, 0x6b58c023UL, 0x152e39ccUL, 0xbf8f8962UL, 0x885f1325UL, 0xdf39557cUL},
};

static unsigned long f0(short a0, signed char a1, unsigned short a2);
static long f1(unsigned long a0, short a1, long a2);
static long f2(unsigned short a0, short a1, unsigned char a2);
static unsigned short f3(long a0, signed char a1, unsigned char a2);
static signed char f4(signed char a0, unsigned short a1, long a2);
static signed char f5(unsigned long a0, unsigned char a1, unsigned long a2);
static unsigned long f6(long a0, unsigned long a1, long a2);
static long f7(unsigned short a0, short a1, short a2);
static unsigned short f8(long a0, long a1, unsigned long a2);
static unsigned char f9(unsigned short a0, unsigned long a1, unsigned long a2);

static unsigned long f0(short a0, signed char a1, unsigned short a2)
{
    signed char v0 = (signed char)128;
    unsigned char i1, i2, i3, i4;
    return (unsigned long)(v0);
}

static long f1(unsigned long a0, short a1, long a2)
{
    signed char v0 = (signed char)0x8000U;
    unsigned char i1, i2, i3, i4;
    return (long)(((unsigned char)(v0) * (unsigned char)(a0)));
}

static long f2(unsigned short a0, short a1, unsigned char a2)
{
    signed char v0 = (signed char)127;
    unsigned char i1, i2, i3, i4;
    if (a2 == 1) return 255;
    g_s32[3] = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u32[1]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)((*p_u32)) << ((v0) & 7))) >> 2) & 255)]);
    return (long)(((unsigned short)((*p_u8)) % ((unsigned short)(t_u16[(32767) & 3]) | 1)));
}

static unsigned short f3(long a0, signed char a1, unsigned char a2)
{
    long v0 = (long)4660;
    unsigned char i1, i2, i3, i4;
    if (a1 == 0) return a2;
    if (((unsigned char)(a0) ^ (unsigned char)(g_s32[2]))) {
        v0 = (long)(((unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u32[(((t_s8[(((unsigned char)(g_s32[1]) * (unsigned char)((*p_u8)))) & 3]) || (a0))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(v0) >> 2) & 15) << 8) + (((unsigned short)(v0) >> 2) & 255)]) >> 2) & 255)]) >> ((a2) & 7)));
    } else {
        t_u8[(((g_u16[3]) && (g_u16[2]))) & 3] = (unsigned char)(((unsigned long)(((unsigned char)(g_s8[0]) << (((*p_u8)) & 7))) & (unsigned long)(a0)));
    }
    return (unsigned short)(((short)(v0) >> ((a2) & 15)));
}

static signed char f4(signed char a0, unsigned short a1, long a2)
{
    unsigned long v0 = (unsigned long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    a1 = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a1) % ((unsigned char)(t_s8[(3) & 3]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(t_s8[(((unsigned short)(a0) / ((unsigned short)(g_u8[0]) | 1))) & 3]) >> 2) & 255)]);
    if (a1) {
        (*p_u8) = (unsigned char)(a0);
    } else {
        a2 = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s32[0]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_s16[2]) | (unsigned char)(g_u32[0]))) >> 2) & 255)]);
    }
    return (signed char)(((unsigned short)(5) >> ((g_s32[3]) & 15)));
}

static signed char f5(unsigned long a0, unsigned char a1, unsigned long a2)
{
    signed char v0 = (signed char)127;
    unsigned char i1, i2, i3, i4;
    if (a0 == 0) return t_s8[((*p_u8)) & 3];
    a2 = (unsigned long)(g_u8[1]);
    (*p_u32) = (unsigned long)(((((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a2) % ((unsigned char)(128) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)((*p_u16)) * (unsigned char)(a0))) >> 2) & 255)]) && (((unsigned char)(a1) << ((g_u32[0]) & 7)))));
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_s16[0]) % ((unsigned short)(a0) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((long)(g_u16[1]))) >> 2) & 255)]) {
        a2 = (unsigned long)((-(unsigned char)(((unsigned short)(0x80000000UL) & (unsigned short)(127)))));
    } else {
        a1 = (unsigned char)(((signed char)(128) != (long)(((unsigned char)(a1) <= (unsigned long)((*p_u8))))));
    }
    return (signed char)(g_s16[3]);
}

static unsigned long f6(long a0, unsigned long a1, long a2)
{
    unsigned long v0 = (unsigned long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    t_u16[(((unsigned char)(0x8000U) / ((unsigned char)(a2) | 1))) & 3] = (unsigned short)(((unsigned short)(((unsigned long)(g_s16[1]) | (unsigned long)(0xdeadbeefUL))) / ((unsigned short)(((unsigned long)(32767) | (unsigned long)(a0))) | 1)));
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)((*p_u16)))) >> 2) & 15) << 8) + (((unsigned short)(t_u16[(((unsigned char)(255) | (unsigned char)(g_u16[2]))) & 3]) >> 2) & 255)]) {
        g_u32[0] = (unsigned long)(255);
    } else {
        t_u16[(((unsigned long)(127) | (unsigned long)((*p_u32)))) & 3] = (unsigned short)(g_s8[2]);
    }
    return (unsigned long)(((unsigned long)(g_u32[3]) + (unsigned long)(0x8000U)));
}

static long f7(unsigned short a0, short a1, short a2)
{
    unsigned short v0 = (unsigned short)0x7fffffffUL;
    unsigned long v1 = (unsigned long)32767;
    signed char v2 = (signed char)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    g_s16[0] = (short)(((unsigned short)(((signed char)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(v2) << ((g_s16[1]) & 31))) >> 2) & 15) << 8) + (((unsigned short)(7) >> 2) & 255)]) & 3]) >> (((*p_u32)) & 7))) * (unsigned short)(t_u8[(7) & 3])));
    (void)f1(((unsigned long)(g_s32[3]) & (unsigned long)(g_u32[0])), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0x10000UL) >> 2) & 15) << 8) + (((unsigned short)(((long)(t_s32[(t_u16[(((unsigned long)(v1) & (unsigned long)(t_u8[(v0) & 3]))) & 3]) & 3]))) >> 2) & 255)], ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((v1) && ((*p_u16)))) >> 2) & 15) << 8) + (((unsigned short)(((long)(t_s32[(((long)(256) >> ((t_s16[(0x8000U) & 3]) & 31))) & 3]))) >> 2) & 255)]);
    t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((!(unsigned long)(v2))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(t_s16[(((signed char)(a1) == (unsigned char)(a0))) & 3]) - (unsigned long)(g_u32[1]))) >> 2) & 255)]) & 3] = (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_s32[2]) >> ((256) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)((*p_u16)) * (unsigned short)(g_u8[0]))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_s16[(((unsigned long)(3) != (unsigned short)(g_u16[2]))) & 3]) - (unsigned short)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((~(unsigned long)(g_s32[2]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)((*p_u8)) % ((unsigned short)(255) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((t_u32[(((unsigned short)(4660) % ((unsigned short)(t_u8[(v2) & 3]) | 1))) & 3]) ? ((*p_u16)) : (t_u16[(((unsigned long)(t_s8[(((unsigned short)(g_u8[2]) | (unsigned short)(0xdeadbeefUL))) & 3]) ^ (unsigned long)(t_s32[(((unsigned long)(t_u8[(a0) & 3]) > (unsigned char)(t_s32[(((signed char)(g_u32[2]) >> ((v0) & 7))) & 3]))) & 3]))) & 3]))) >> 2) & 255)]) >> 2) & 255)]) & 3]))) >> 2) & 255)]);
    g_s16[1] = (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_u16[3]) - (unsigned char)(t_s32[(((unsigned short)(256) < (unsigned long)(t_s32[(((signed char)(v1) < (signed char)(0xdeadbeefUL))) & 3]))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((long)(a1))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((short)(a2) < (unsigned long)(a0))) >> 2) & 255)]);
    return 0;
}

static unsigned short f8(long a0, long a1, unsigned long a2)
{
    unsigned short v0 = (unsigned short)127;
    signed char v1 = (signed char)1;
    signed char v2 = (signed char)0x8000U;
    unsigned char i1, i2, i3, i4;
    p_u8 = &t_u8[(f4(7, ((unsigned char)(127) / ((unsigned char)(t_u32[(((unsigned char)(a2) << ((128) & 7))) & 3]) | 1)), 0)) & 3];
    t_u16[(f3(2, 200, 200)) & 3] += (unsigned short)(v0);
    a2 = (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(4660) | (unsigned char)((*p_u32)))) >> 2) & 15) << 8) + (((unsigned short)((-(unsigned short)(g_u8[3]))) >> 2) & 255)]);
    if (v1) {
        g_s32[2] = (long)(((long)(f4(3, 1, 3)) >> ((((unsigned short)(1) % ((unsigned short)(t_s32[(((unsigned char)(a0) >> ((1) & 7))) & 3]) | 1))) & 31)));
    } else {
        a0 = (long)(f4(((unsigned long)(g_s16[1]) >= (short)(2)), 32768, 300));
    }
    p_u16 = &t_u16[(((0x8000U) ? (t_u8[((!(unsigned short)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s16[2]) >> 2) & 15) << 8) + (((unsigned short)(((t_u8[(t_s8[(((0x12345UL) && (g_s16[1]))) & 3]) & 3]) ? (g_s32[1]) : (v1))) >> 2) & 255)]) & 3]))) & 3]) : (t_u8[(((unsigned short)(t_s32[(((signed char)((*p_u8)))) & 3]) << ((g_u32[0]) & 15))) & 3]))) & 3];
    return (unsigned short)(((signed char)(f3(1, ((unsigned char)(3)), 3))));
}

static unsigned char f9(unsigned short a0, unsigned long a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)0x8000U;
    unsigned char v1 = (unsigned char)1;
    unsigned short v2 = (unsigned short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (((long)((*p_u32)))) {
        a0 = (unsigned short)(f0(((unsigned long)(t_s32[(0x8000U) & 3]) ^ (unsigned long)(t_u16[(((unsigned char)(0x7fffffffUL) * (unsigned char)(128))) & 3])), ((unsigned long)(v0) - (unsigned long)(t_s16[(((0x10000UL) ? (a1) : ((*p_u32)))) & 3])), ((unsigned short)(0x8000U) - (unsigned short)(a1))));
    } else {
        p_u16 = &t_u16[(((long)(a1) >> ((g_s32[2]) & 31))) & 3];
        p_u16 = &t_u16[(v1) & 3];
    }
    (*p_u32) = (unsigned long)(((signed char)(v2) >> ((((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(v2) - (unsigned short)(g_s16[3]))) >> 2) & 255)]) & 7)));
    g_u8[2] |= (unsigned char)((~(unsigned long)(2)));
    g_u8[0] = (unsigned char)(((unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(a1) + (unsigned short)(a2))) >> 2) & 15) << 8) + (((unsigned short)((!(unsigned short)((*p_u8)))) >> 2) & 255)]) + (unsigned long)(((unsigned long)(a0) ^ (unsigned long)(g_u32[1])))));
    (void)f6(a2, f0(v0, t_s32[(((unsigned long)(a1) ^ (unsigned long)(a1))) & 3], 127), f2(2, t_u8[(((signed char)(a1) < (short)(128))) & 3], ((a2) ? (0x8000U) : (t_u16[(((unsigned long)(t_s16[(((g_s8[2]) && (t_s16[(((unsigned char)(a0) > (unsigned char)(t_s8[(((unsigned char)(0x8000U) + (unsigned char)(t_u16[(((unsigned short)(g_u16[2]) / ((unsigned short)(a0) | 1))) & 3]))) & 3]))) & 3]))) & 3]) >> ((t_s32[(1) & 3]) & 31))) & 3]))));
    return (unsigned char)(((((unsigned char)(0xffffU))) ? (((unsigned char)(t_s16[(g_s8[1]) & 3]))) : (((unsigned char)((*p_u8)) - (unsigned char)(a2)))));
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
        fz_res[j * 10 + 7] = (unsigned long)f7((unsigned short)fz_in[j][21], (short)fz_in[j][22], (short)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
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

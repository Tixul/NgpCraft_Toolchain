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
    {0x378aUL, 0xe4cbUL, 0xc502UL, 0x511dUL, 0x4c34UL, 0xb957UL, 0x7fff3256UL, 0xe73fUL, 0xd671UL, 0xdead0c0cUL, 0xc7c9UL, 0x80008179UL, 0xe880UL, 0x3ecdUL, 0x9d98UL, 0xdead7949UL, 0x7fff69ccUL, 0xdfbfUL, 0xe421UL, 0x441fUL, 0x6949UL, 0xba78UL, 0xc4e0UL, 0x75feUL, 0xf301UL, 0x800098baUL, 0x84a2UL, 0x8508UL, 0xf446UL, 0xaa62UL},
    {0xffff6d06UL, 0xe607UL, 0x3dccUL, 0x1099fUL, 0x54b0UL, 0x11aUL, 0xdead3b63UL, 0xe66eUL, 0x8aa9UL, 0x6380UL, 0xdd8UL, 0xf2f3UL, 0xc1bfUL, 0xdead1d2aUL, 0x8000617eUL, 0x14619UL, 0x800060a5UL, 0x8000bfeaUL, 0x60efUL, 0x7895UL, 0x6622UL, 0x28a6UL, 0x10703UL, 0x23UL, 0x78c2UL, 0xdead1bc7UL, 0x45cfUL, 0x2cccUL, 0xa7ceUL, 0x24f7UL},
    {0x196bUL, 0x470cUL, 0x6d49UL, 0xf02fUL, 0x3747UL, 0xa114UL, 0x1915UL, 0xcdf5UL, 0x973eUL, 0x7fffbe37UL, 0x497eUL, 0x83c6UL, 0xdead92c5UL, 0xd59UL, 0xe0acUL, 0x1a7abUL, 0x8422UL, 0x8000eeaeUL, 0x7fff3c0dUL, 0x9571UL, 0xc6eaUL, 0x5895UL, 0x38bUL, 0x6f3fUL, 0x8b0bUL, 0x1058fUL, 0x1ec2UL, 0x104ebUL, 0xb8ddUL, 0xd607UL},
    {0xd2c8UL, 0xffffead4UL, 0xe09fUL, 0xdb9cUL, 0x800049aeUL, 0x978eUL, 0xfffff85dUL, 0xdead3264UL, 0x9829UL, 0xf1aaUL, 0xffff07fbUL, 0x16c1bUL, 0x8c61UL, 0x66d6UL, 0x5299UL, 0x5040UL, 0x79efUL, 0xba8UL, 0x63bUL, 0x10fc3UL, 0xb56dUL, 0x800005aaUL, 0x7fff27ceUL, 0x2203UL, 0x8000a015UL, 0x31d6UL, 0xe6cUL, 0x8000f8b9UL, 0x81aaUL, 0xac83UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xf4eca2a3UL, 0xe8f467f2UL, 0x52276949UL, 0xe490aed9UL, 0xef314a3cUL, 0xe48c43d8UL, 0xcc9e6ce5UL, 0x3690e458UL, 0xec350608UL, 0x91feecc3UL, 0x4704174bUL, 0xdcaf91a3UL, 0x2fb0c6aUL, 0x152e428cUL, 0x6ab3d4ffUL, 0x6706ecb7UL, 0x719505a3UL, 0xc8b9e459UL, 0xd71c4787UL, 0x2dd4ae34UL, 0xaf0906fUL, 0xf463d286UL, 0xd02d744bUL, 0x19807488UL, 0x38d0f2e5UL, 0x20953994UL, 0xe6d64b10UL, 0x31989bb0UL, 0xfd12f3eUL, 0x80dfbb5UL, 0x2d0394d4UL, 0x4ef14fb4UL, 0xd695ac0dUL, 0xab282fb6UL, 0xb242236bUL, 0xbade4e62UL, 0x7f69f583UL, 0x7c3c8911UL, 0x2bf2c679UL, 0x999507eaUL, 0x9546d5b3UL, 0x5727ef3aUL, 0x8394ca35UL, 0x4065338cUL, 0x186938b6UL, 0xc9206d85UL, 0xa6a84e65UL, 0x58de56f9UL},
    {0x5c8db850UL, 0xa9fd2722UL, 0x3568a7d2UL, 0x9f40d023UL, 0xd8f0302cUL, 0x3c1576e4UL, 0xf7c41376UL, 0xed51f6ccUL, 0x283dc58bUL, 0x55526a8UL, 0xaf665c37UL, 0x65bb79cdUL, 0xf85f2ac8UL, 0x52b44751UL, 0xae582b96UL, 0x981b4b32UL, 0xe5ff3360UL, 0xc4452277UL, 0x65ace451UL, 0x1f04ec57UL, 0xf4eebc21UL, 0xe4f11324UL, 0x3828437dUL, 0xcd38a4ceUL, 0x9693b485UL, 0xac97895bUL, 0xe5b6f9feUL, 0xa7a6b271UL, 0x2aa226edUL, 0xc72f82fbUL, 0x41865ef9UL, 0x2ff5e7e0UL, 0x4211097UL, 0x7a910814UL, 0xbfd598a9UL, 0xafd23f25UL, 0x996413caUL, 0xedd7da2aUL, 0x625a4d09UL, 0x4af82197UL, 0x586beef4UL, 0x28b545eeUL, 0x2d9b76c0UL, 0xc441e210UL, 0x966f72d8UL, 0xd5ba28e6UL, 0xd8bfbdaeUL, 0xdd92f740UL},
    {0x4317a381UL, 0x98c928baUL, 0xcc02556aUL, 0xec21c45aUL, 0xf5d7ca07UL, 0x3c4c957UL, 0x38fb67eUL, 0x343ab79UL, 0x72ecf690UL, 0x81330adcUL, 0xfe7b8521UL, 0x240d827fUL, 0x257e8496UL, 0x12fc419cUL, 0x5eb901d1UL, 0x59e1ab31UL, 0xfc29e93UL, 0x378efc0dUL, 0x49dc1550UL, 0x1f1fb171UL, 0x52cca962UL, 0xd2b1adb5UL, 0x55d19357UL, 0x37775c4aUL, 0xf8cc970eUL, 0x4cb5d638UL, 0x96ee4620UL, 0xc9a050UL, 0xabf21a23UL, 0x99383ed6UL, 0x7290cc6dUL, 0xa25006ebUL, 0xfa2a06c4UL, 0x7ce798c1UL, 0x510c551fUL, 0xc3b288a6UL, 0xbcaa8356UL, 0xac166915UL, 0xa79b8437UL, 0x2e92b91bUL, 0x3649d4d7UL, 0x31ad238bUL, 0x591815daUL, 0x9e6578eaUL, 0xdaa584b9UL, 0xdbe8346fUL, 0xdf4d3204UL, 0x60995bf6UL},
    {0x8c460bf8UL, 0x3acf81f9UL, 0xa23b0db0UL, 0xd2ff124bUL, 0x7aa19237UL, 0xb319fa6fUL, 0xb2265c61UL, 0x1c58faf1UL, 0x83e26c6UL, 0x89c02861UL, 0x646f2674UL, 0x331dc56fUL, 0x177a85ceUL, 0x3f54691eUL, 0xdaaa7278UL, 0x86373574UL, 0x216394f1UL, 0xee1512b0UL, 0xa067db8fUL, 0x44e0df31UL, 0xbb543e12UL, 0x61d102e0UL, 0x6b6da181UL, 0x39fe1fe9UL, 0xc8dcb32eUL, 0xbb1be816UL, 0x7ec8d3e0UL, 0xf2928b92UL, 0xe68daea2UL, 0x7a1ef9baUL, 0x58589c73UL, 0xf344b9c0UL, 0xc475782fUL, 0x15a2679dUL, 0x5bf08aefUL, 0x66e3673bUL, 0x6a167b0dUL, 0x25576cabUL, 0xba8264cUL, 0x98ef0936UL, 0xefa4ff34UL, 0x1ac4dafeUL, 0x1f81fa45UL, 0x99ea842dUL, 0xc4bacd19UL, 0x9d135fe5UL, 0x572fbd5dUL, 0x9b8abd33UL},
};

static unsigned char f0(unsigned short a0, unsigned char a1, unsigned long a2);
static long f1(unsigned long a0, long a1, unsigned char a2);
static short f2(short a0, short a1, signed char a2);
static long f3(signed char a0, unsigned short a1, unsigned long a2);
static unsigned short f4(unsigned char a0, unsigned short a1, unsigned char a2);
static unsigned short f5(unsigned char a0, unsigned long a1, short a2);
static short f6(short a0, long a1, signed char a2);
static unsigned char f7(long a0, unsigned long a1, unsigned long a2);
static short f8(signed char a0, unsigned long a1, unsigned short a2);
static signed char f9(unsigned char a0, signed char a1, short a2);

static unsigned char f0(unsigned short a0, unsigned char a1, unsigned long a2)
{
    unsigned char i1, i2, i3, i4;
    t_u16[(((unsigned short)(g_s32[1]) ^ (unsigned short)(g_u32[3]))) & 3] = (unsigned short)(((unsigned char)(((unsigned long)(g_u32[0]) >> ((4660) & 31))) | (unsigned char)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s16[3]) >> 2) & 15) << 8) + (((unsigned short)((((*p_u8)) ? (1) : (t_u32[(((unsigned short)(255) >> ((g_s8[2]) & 15))) & 3]))) >> 2) & 255)]) & 3])));
    return (unsigned char)(0xffffffffUL);
}

static long f1(unsigned long a0, long a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    if (a2 == 0) return a1;
    return (long)(t_u8[(((unsigned long)(t_u16[(a0) & 3]) ^ (unsigned long)(t_s8[((*p_u32)) & 3]))) & 3]);
}

static short f2(short a0, short a1, signed char a2)
{
    unsigned char v0 = (unsigned char)0xffffU;
    unsigned char i1, i2, i3, i4;
    a1 = (short)(((signed char)(t_u8[((((*p_u32)) ? (g_u16[1]) : (g_s16[3]))) & 3]) >= (short)(t_u8[(((unsigned long)(t_u16[(((a0) || (1))) & 3]) ^ (unsigned long)(v0))) & 3])));
    if (((unsigned short)(a1) * (unsigned short)(t_s16[(((unsigned long)((*p_u32)) << ((0xffffU) & 31))) & 3]))) {
        a1 = (short)(((signed char)(((unsigned short)(t_u16[(((unsigned char)(t_u16[(((unsigned char)(g_s32[2]) * (unsigned char)(t_u8[(0x7fffffffUL) & 3]))) & 3]) * (unsigned char)(a2))) & 3]) & (unsigned short)(2))) > (unsigned short)(((unsigned long)(a1) + (unsigned long)(a2)))));
    } else {
        (*p_u32) = (unsigned long)(a1);
    }
    return (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((!(unsigned short)(v0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a0) << ((a0) & 15))) >> 2) & 255)]);
}

static long f3(signed char a0, unsigned short a1, unsigned long a2)
{
    short v0 = (short)128;
    unsigned char i1, i2, i3, i4;
    (*p_u8) = (unsigned char)(((unsigned char)(t_u16[(v0) & 3])));
    return (long)(t_s16[(((v0) ? (3) : (a1))) & 3]);
}

static unsigned short f4(unsigned char a0, unsigned short a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)127;
    unsigned char i1, i2, i3, i4;
    a1 = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_u32[1]) * (unsigned char)((*p_u8)))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)((*p_u8)) ^ (unsigned long)(g_s8[1]))) >> 2) & 15) << 8) + (((unsigned short)(0x12345UL) >> 2) & 255)]) >> 2) & 255)]);
    if (a0) {
        a2 = (unsigned char)(((unsigned char)(a0) | (unsigned char)(((signed char)(2)))));
    }
    return (unsigned short)(((unsigned char)(g_u8[1]) ^ (unsigned char)(t_u32[(((unsigned long)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s16[3]) >> 2) & 15) << 8) + (((unsigned short)(2) >> 2) & 255)]) & 3]) << ((v0) & 31))) & 3])));
}

static unsigned short f5(unsigned char a0, unsigned long a1, short a2)
{
    signed char v0 = (signed char)0xffffU;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((a2) ? (a1) : (g_s16[1]))) >> 2) & 15) << 8) + (((unsigned short)(((v0) ? (v0) : (0xffffU))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(32767) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a2) >> 2) & 15) << 8) + (((unsigned short)(0) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 255)]);
    return (unsigned short)(((unsigned long)(g_s8[3]) >> ((g_u16[3]) & 31)));
}

static short f6(short a0, long a1, signed char a2)
{
    signed char v0 = (signed char)3;
    unsigned char i1, i2, i3, i4;
    if (a0 == 1) return v0;
    return (short)(((signed char)(1)));
}

static unsigned char f7(long a0, unsigned long a1, unsigned long a2)
{
    short v0 = (short)7;
    unsigned char i1, i2, i3, i4;
    t_u16[(f3(((const unsigned char *)0x00A000)[(unsigned short)((0) << 8) + (0)], 256, 100)) & 3] = (unsigned short)(((unsigned long)(((short)(a0) != (unsigned long)(t_s32[((!(unsigned char)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a2) < (unsigned char)(g_s32[0]))) >> 2) & 15) << 8) + (0)]) & 3]))) & 3]))) >= (unsigned short)(f3(v0, ((unsigned char)(a0) | (unsigned char)(0xdeadbeefUL)), (0)))));
    g_s8[3] = (signed char)(((unsigned char)(f3(0, ((unsigned long)(v0) >> (0)), (~(unsigned short)(g_s16[2])))) / ((unsigned char)(f0(32768, 0, (0))) | 1)));
    return (unsigned char)(0);
}

static short f8(signed char a0, unsigned long a1, unsigned short a2)
{
    short v0 = (short)1;
    signed char v1 = (signed char)5;
    unsigned short v2 = (unsigned short)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    p_u16 = &t_u16[(a2) & 3];
    if (((unsigned short)(((unsigned long)((*p_u32)) + (unsigned long)(0x10000UL))) != (long)(((short)(t_s32[(f4(300, ((unsigned long)(t_u32[((-(unsigned long)(t_s32[(((unsigned short)(g_u32[2]) / ((unsigned short)(g_s32[2]) | 1))) & 3]))) & 3]) + (unsigned long)(0x12345UL)), 300)) & 3]))))) {
        g_s8[2] = (signed char)(f2(t_u16[(((unsigned long)((*p_u32)) >> ((g_s8[0]) & 31))) & 3], 100, 2));
        (void)f3((-(unsigned char)(7)), ((0xdeadbeefUL) && (t_s16[(((unsigned long)(t_s16[(((signed char)(255) >> ((0xffffffffUL) & 7))) & 3]) >> ((v2) & 31))) & 3])), f5(300, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(3) & (unsigned long)(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_u32[2]) * (unsigned short)(a1))) >> 2) & 15) << 8) + (((unsigned short)(((short)(0xdeadbeefUL))) >> 2) & 255)]) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(32767) >> 2) & 255)], 100));
        g_s8[2] = (signed char)(((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_s32[1]) >> (((*p_u16)) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_s16[0]) * (unsigned char)(t_u16[(((unsigned char)(0xffffU) & (unsigned char)(g_s32[0]))) & 3]))) >> 2) & 255)]) * (unsigned short)(f4(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(v0) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(t_u32[(t_s8[(((unsigned short)((*p_u32)) | (unsigned short)(0x8000U))) & 3]) & 3]) >> (((*p_u8)) & 31))) >> 2) & 255)], 3, 1))));
    } else {
        v0 = (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a2) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_u8[3]) & (unsigned short)(127))) >> 2) & 255)]);
    }
    g_u32[0] = (unsigned long)(((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((!(unsigned long)(g_u32[3]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_s8[3]) >> ((v0) & 15))) >> 2) & 15) << 8) + (((unsigned short)(2) >> 2) & 255)]) >> 2) & 255)]) & (unsigned short)(f5(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a2) ^ (unsigned char)(256))) >> 2) & 15) << 8) + (((unsigned short)(v1) >> 2) & 255)], 0, t_u32[(((32767) ? (a1) : (0x8000U))) & 3]))));
    v2 -= (unsigned short)(((signed char)(((unsigned char)(t_u16[(((unsigned char)(g_s32[0]) - (unsigned char)(t_s16[(((unsigned short)(v2) + (unsigned short)((*p_u32)))) & 3]))) & 3]) | (unsigned char)(g_u8[2]))) >> ((((unsigned char)(128) | (unsigned char)(a2))) & 7)));
    return (short)(a1);
}

static signed char f9(unsigned char a0, signed char a1, short a2)
{
    signed char v0 = (signed char)127;
    short v1 = (short)0x12345UL;
    unsigned char v2 = (unsigned char)5;
    unsigned char i1, i2, i3, i4;
    (*p_u32) += (unsigned long)(((unsigned char)(((unsigned long)(v1))) * (unsigned char)(((a0) ? (a2) : (3)))));
    a0 = (unsigned char)(((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(5))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_s8[(((long)(0x12345UL) > (signed char)(0xffffU))) & 3]) ^ (unsigned char)((*p_u8)))) >> 2) & 255)])));
    return (signed char)(f3(100, 100, (!(unsigned short)(32767))));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (unsigned char)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (long)fz_in[j][4], (unsigned char)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((short)fz_in[j][6], (short)fz_in[j][7], (signed char)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned short)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (unsigned short)fz_in[j][13], (unsigned char)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((unsigned char)fz_in[j][15], (unsigned long)fz_in[j][16], (short)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((short)fz_in[j][18], (long)fz_in[j][19], (signed char)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((long)fz_in[j][21], (unsigned long)fz_in[j][22], (unsigned long)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((signed char)fz_in[j][24], (unsigned long)fz_in[j][25], (unsigned short)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((unsigned char)fz_in[j][27], (signed char)fz_in[j][28], (short)fz_in[j][29]);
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

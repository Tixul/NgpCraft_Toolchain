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
    {0xffffc47fUL, 0x7fffd77bUL, 0xe420UL, 0xfeb4UL, 0x1d6c8UL, 0xffffe431UL, 0x43f5UL, 0xa5aaUL, 0x32e8UL, 0x5d4eUL, 0x18fd1UL, 0xd78bUL, 0xffff5699UL, 0x5643UL, 0xcb7aUL, 0xdead8814UL, 0x49bdUL, 0xc731UL, 0x1311UL, 0x3ed7UL, 0x520bUL, 0xa8c7UL, 0xfeeaUL, 0x6cd8UL},
    {0x15b87UL, 0x4de0UL, 0x627UL, 0xc5d0UL, 0x5738UL, 0x80003426UL, 0xef84UL, 0x200cUL, 0xfffff2e6UL, 0xb0beUL, 0xdead2dfeUL, 0x3735UL, 0x800024f3UL, 0x2fcbUL, 0x7ec4UL, 0x14dceUL, 0x29a8UL, 0x7dbeUL, 0xf0eaUL, 0x7fddUL, 0xe590UL, 0xdb89UL, 0xd1a2UL, 0xc1f5UL},
    {0x61c1UL, 0x1bd4UL, 0x12992UL, 0xdce6UL, 0x1ec3UL, 0xe2b0UL, 0x80006be0UL, 0xffff7558UL, 0x6838UL, 0x1926eUL, 0x385dUL, 0x542UL, 0xb15aUL, 0x3f6cUL, 0xffff939eUL, 0x13e49UL, 0xe182UL, 0x819fUL, 0x4621UL, 0xdead8addUL, 0xb4d2UL, 0x948fUL, 0x360bUL, 0xc1eeUL},
    {0x7fff34c8UL, 0x9c6dUL, 0x1efc1UL, 0x220eUL, 0x103fUL, 0x11deUL, 0x3bf0UL, 0xf2c8UL, 0x5e17UL, 0x9ee1UL, 0x800031f2UL, 0x1b36UL, 0x4a3fUL, 0x80001fcfUL, 0x4deUL, 0x3c91UL, 0x7fff859bUL, 0x835fUL, 0xb13UL, 0x7fffb3d9UL, 0xd610UL, 0x8858UL, 0x1eb8UL, 0x51a8UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x13ac67ebUL, 0xcb7f738aUL, 0x561a2cbeUL, 0x8a7cce7cUL, 0x6bdff5c7UL, 0xe4827cecUL, 0x85de4a85UL, 0xf82e2ffdUL, 0x71df1bccUL, 0xf89d6410UL, 0x7ae85e5aUL, 0xb80b72a9UL, 0x7ebe934bUL, 0xdaf74638UL, 0x8be727e6UL, 0xb160d1bcUL, 0xe9111990UL, 0x2998a463UL, 0x824f07a7UL, 0x68cea18dUL, 0xbc05cf69UL, 0xb119b6d3UL, 0x75a78be7UL, 0x36f30d9UL, 0x3978329dUL, 0xf2dca8a0UL, 0xaca5a1e8UL, 0x67df695bUL, 0xa3ee4c78UL, 0x76838048UL, 0x2b1d52f1UL, 0x55574e77UL, 0xdc1e6805UL, 0xef15e162UL, 0xd1039411UL, 0xd68daad8UL, 0x1958bc23UL, 0x40090c20UL, 0x618fa33eUL, 0x52918008UL, 0x30472e2UL, 0x34b6636dUL, 0x8e1d05caUL, 0x13dfae92UL, 0x30a6f961UL, 0xd0609b4dUL, 0x9f8884eeUL, 0x1584bb19UL},
    {0x2d60f59fUL, 0x11209c25UL, 0x1124c22aUL, 0x929c7db7UL, 0xd7288b82UL, 0xcb74d25eUL, 0x27f5e841UL, 0x22a62b91UL, 0x7b76d2cUL, 0x5b73187UL, 0x9c15c43aUL, 0xdbf40296UL, 0xa05026dUL, 0xf8053839UL, 0x10d51b70UL, 0xc40b9b36UL, 0x3e428066UL, 0xc7680a70UL, 0xd12444ecUL, 0xf4d84168UL, 0x5b97ce74UL, 0x89bd3d14UL, 0x529d8fbeUL, 0x8ee05ab7UL, 0xfa63ca7cUL, 0x11200442UL, 0x43fa858UL, 0xe2779aadUL, 0x1ddd1dd0UL, 0x77a4dbe0UL, 0xb556ebdfUL, 0xe29f0460UL, 0xcfee63a6UL, 0x53f7d68aUL, 0xed7097b0UL, 0x9d5769cbUL, 0x9bb7fdedUL, 0x1c3ad8c7UL, 0x9a701d24UL, 0xa9998654UL, 0xdfd5d605UL, 0x13b75a90UL, 0xc144f5c0UL, 0x342460b3UL, 0x93d5458cUL, 0xda16e0b3UL, 0xb15435d5UL, 0xf4260849UL},
    {0x25e13d73UL, 0x961e1e4cUL, 0x27271547UL, 0x47c262d0UL, 0xa29ebd6fUL, 0xc61d0f76UL, 0xe35b8309UL, 0xa951d28dUL, 0x7061bc3aUL, 0xb73e935bUL, 0xe0c4dd6dUL, 0xbb8ff463UL, 0xfc25c6fbUL, 0x22b46363UL, 0x1f22d69bUL, 0xef48562aUL, 0x3de57e86UL, 0x2fe393cUL, 0xb5b5d87bUL, 0x8ec67087UL, 0xe2745f7aUL, 0x6ee8d44cUL, 0x70d96ce0UL, 0xb5a9d0ceUL, 0x5c94f723UL, 0xbbf8a943UL, 0x404bca97UL, 0x7dd95bbbUL, 0x18cb8048UL, 0x3fbfb21eUL, 0xbe330776UL, 0x6a1f7bc6UL, 0x4b0aec3eUL, 0x6a27056eUL, 0x2ff94ed3UL, 0xdae40a0cUL, 0xb60af564UL, 0x53e82adUL, 0x2933e6f6UL, 0xd56ab7e3UL, 0xb5049da1UL, 0x5677e87aUL, 0x4fc7b1deUL, 0xc4ced69eUL, 0xd5a694a8UL, 0xdee471d1UL, 0xc39b984aUL, 0x5124a09cUL},
    {0x5b93e39cUL, 0x8a2c6e81UL, 0x6fb43885UL, 0x979cb7deUL, 0x947f5593UL, 0x338e64eUL, 0xc6e82270UL, 0x20bc03edUL, 0xe8942727UL, 0x26ed7eaeUL, 0xa2e766a1UL, 0xbf3a39afUL, 0x6915afc5UL, 0x41c79addUL, 0x1258abb5UL, 0xedc3e6bdUL, 0x706547f8UL, 0x45d570fcUL, 0x10ad48f0UL, 0x3ededa27UL, 0xa96e2a94UL, 0xcf7e5542UL, 0xb88c23d8UL, 0x2c8eae70UL, 0x31c8f675UL, 0xda3d3f07UL, 0xc6b383d6UL, 0xea01e728UL, 0x215826e4UL, 0xbf7b08a0UL, 0xbead0dedUL, 0x1eb095d8UL, 0x5b157d04UL, 0x1177590dUL, 0x356fe4ecUL, 0xeeda91bfUL, 0xa19a294dUL, 0x96f0411cUL, 0xb0f13988UL, 0x6b5c322dUL, 0xaa54298fUL, 0xa99a74caUL, 0x4310a16dUL, 0x4d0e4a04UL, 0x44ea1ac1UL, 0x5751a103UL, 0x49c1215aUL, 0x976e2c8bUL},
};

static unsigned long f0(signed char a0, long a1, signed char a2);
static short f1(signed char a0, unsigned char a1, unsigned short a2);
static unsigned long f2(unsigned long a0, short a1, unsigned long a2);
static short f3(unsigned char a0, long a1, unsigned short a2);
static short f4(long a0, unsigned short a1, unsigned short a2);
static signed char f5(unsigned short a0, signed char a1, unsigned long a2);
static long f6(unsigned long a0, unsigned char a1, unsigned char a2);
static unsigned short f7(unsigned char a0, signed char a1, unsigned short a2);

static unsigned long f0(signed char a0, long a1, signed char a2)
{
    signed char v0 = (signed char)32767;
    unsigned char i1, i2, i3, i4;
    t_u8[((*p_u8)) & 3] ^= (unsigned char)(((unsigned short)(((unsigned char)(g_u32[0]))) / ((unsigned short)(g_s8[2]) | 1)));
    for (i1 = 0; i1 < 3; i1++) {
        a0 = (signed char)((unsigned char)a0 ^ (unsigned char)(t_s32[(((unsigned char)(t_u8[(0x7fffffffUL) & 3]) % ((unsigned char)(0) | 1))) & 3]));
        g_s16[3] = (short)(((unsigned short)(((signed char)(((long)(a0))) >> ((((unsigned long)(g_s16[2]) & (unsigned long)(a0))) & 7)))));
    }
    a2 = (signed char)(((unsigned long)(((unsigned char)(t_u32[((~(unsigned long)(t_u32[(((unsigned long)(256) ^ (unsigned long)(v0))) & 3]))) & 3]) | (unsigned char)(((short)(t_s8[(3) & 3]) >> (((*p_u16)) & 15))))) ^ (unsigned long)(((unsigned long)((~(unsigned char)(7))) | (unsigned long)(((unsigned char)(a0) % ((unsigned char)((*p_u32)) | 1)))))));
    (*p_u32) = (unsigned long)(v0);
    g_u16[1] = (unsigned short)(((unsigned long)(((unsigned short)(g_u8[2]) % ((unsigned short)(4660) | 1)))));
    a0 = (signed char)((~(unsigned short)(((unsigned char)(((unsigned short)(g_s32[3]) >> ((g_s8[2]) & 15))) << ((5) & 7)))));
    return (unsigned long)(((unsigned long)(((unsigned short)(((unsigned char)(v0) << ((g_s16[1]) & 7))) - (unsigned short)(((unsigned long)(g_u32[2]) >> ((a2) & 31))))) + (unsigned long)(((unsigned short)(t_u32[(((unsigned char)(g_u32[3]) + (unsigned char)(v0))) & 3])))));
}

static short f1(signed char a0, unsigned char a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)2;
    unsigned long v1 = (unsigned long)3;
    signed char v2 = (signed char)256;
    unsigned long v3 = (unsigned long)127;
    unsigned char i1, i2, i3, i4;
    t_s32[(((unsigned char)(a0) / ((unsigned char)(0x8000U) | 1))) & 3] = (long)(((unsigned short)(a1) / ((unsigned short)(((unsigned short)(((unsigned long)(g_u16[3]))) / ((unsigned short)(((unsigned long)(t_s16[(((signed char)(t_u16[(g_s8[1]) & 3]) >> ((g_u16[2]) & 7))) & 3]) ^ (unsigned long)(v3))) | 1))) | 1)));
    return (short)(((unsigned char)(a1) + (unsigned char)(f0(((unsigned char)(v1) / ((unsigned char)(128) | 1)), ((short)(t_u16[(t_u32[(((g_s32[0]) ? (g_s16[1]) : (g_s8[2]))) & 3]) & 3]) >> (((*p_u8)) & 15)), ((unsigned long)(0x10000UL) >> ((g_u32[3]) & 31))))));
}

static unsigned long f2(unsigned long a0, short a1, unsigned long a2)
{
    short v0 = (short)0xdeadbeefUL;
    short v1 = (short)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    a2 &= (unsigned long)(((((unsigned char)(1) * (unsigned char)(g_s32[0]))) || (a0)));
    v1 = (short)((unsigned short)v1 | (unsigned short)(((long)(((unsigned long)(t_u16[(g_s16[2]) & 3]) != (short)(t_s32[(((unsigned long)(0x12345UL) & (unsigned long)(7))) & 3]))) >> ((f1(a2, 2, t_s32[(((7) || ((*p_u8)))) & 3])) & 31))));
    if (((unsigned char)(g_s8[2]) % ((unsigned char)(((unsigned short)(g_s16[2]) > (signed char)(v0))) | 1))) {
        t_u32[(t_s32[(t_s32[(0x10000UL) & 3]) & 3]) & 3] = (unsigned long)(((unsigned short)(((((unsigned long)(127) | (unsigned long)(a2))) ? (((unsigned char)(t_s8[(t_u16[(g_u8[3]) & 3]) & 3]) >> ((128) & 7))) : (0xffffU))) + (unsigned short)(((unsigned char)(((long)(a0))) >> ((((unsigned char)(a0) | (unsigned char)(7))) & 7)))));
    } else {
        g_u32[1] = (unsigned long)(((unsigned char)(((unsigned short)(0x7fffffffUL) - (unsigned short)(a0))) & (unsigned char)(g_u8[1])));
    }
    return (unsigned long)(((unsigned long)(((unsigned char)(((unsigned char)(t_s8[(((long)(0xdeadbeefUL))) & 3]) & (unsigned char)(0xffffffffUL))) * (unsigned char)(v1))) >> ((((signed char)(((unsigned long)(a1) & (unsigned long)(g_s16[2]))) >> ((((unsigned short)(256) > (short)((*p_u32)))) & 7))) & 31)));
}

static short f3(unsigned char a0, long a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)0xffffffffUL;
    unsigned short v1 = (unsigned short)32767;
    short v2 = (short)255;
    unsigned char i1, i2, i3, i4;
    p_u16 = &t_u16[(0x12345UL) & 3];
    return (short)(((unsigned char)(((long)(((unsigned short)(0x80000000UL) * (unsigned short)(g_s16[3]))))) | (unsigned char)(((unsigned short)(v2) << ((((short)(t_u16[(f0(g_s16[1], t_u16[(((v0) ? (1) : (t_s8[(255) & 3]))) & 3], a2)) & 3]) >> ((t_s32[(((unsigned short)(t_u16[(((signed char)(3) <= (unsigned long)(2))) & 3]) % ((unsigned short)(32767) | 1))) & 3]) & 15))) & 15)))));
}

static short f4(long a0, unsigned short a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)1;
    long v1 = (long)256;
    unsigned long v2 = (unsigned long)0;
    unsigned long v3 = (unsigned long)0;
    unsigned char i1, i2, i3, i4;
    if (((unsigned char)(((unsigned char)(g_s16[1]) - (unsigned char)(a0))) ^ (unsigned char)(v1))) {
        p_u32 = &t_u32[((((*p_u8)) || (g_u8[1]))) & 3];
    } else {
        t_s8[(((v2) ? (t_u8[(a2) & 3]) : (v3))) & 3] = (signed char)((unsigned char)t_s8[(((v2) ? (t_u8[(a2) & 3]) : (v3))) & 3] ^ (unsigned char)(((unsigned short)(((signed char)(1) >> (((*p_u8)) & 7))) * (unsigned short)(((unsigned char)(g_s32[2]) * (unsigned char)(t_u32[(g_s8[0]) & 3]))))));
        v0 |= (unsigned long)(((short)((*p_u32)) <= (unsigned long)(((a0) && (a1)))));
    }
    p_u16 = &t_u16[(((unsigned short)(g_s16[1]) >> ((v3) & 15))) & 3];
    g_u32[0] = (unsigned long)(((signed char)(((short)(((unsigned char)(0x10000UL))) >> ((f1(1, 0xffffU, 0x8000U)) & 15))) > (long)(((unsigned char)(((unsigned char)(g_s8[0]) < (short)(a0))) >> ((((unsigned long)(g_s16[1]) >> ((g_u16[3]) & 31))) & 7)))));
    return (short)(v0);
}

static signed char f5(unsigned short a0, signed char a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)5;
    unsigned char v1 = (unsigned char)7;
    unsigned long v2 = (unsigned long)0xffffffffUL;
    unsigned long v3 = (unsigned long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    (*p_u16) = (unsigned short)((*p_u32));
    (void)f4(((unsigned char)(g_u16[3]) * (unsigned char)(t_s32[(((unsigned char)(v2) * (unsigned char)(0x8000U))) & 3])), ((unsigned long)(a1) << ((t_s32[(((long)(2))) & 3]) & 31)), ((long)(t_u8[(((unsigned long)(g_s16[2]) >> ((32767) & 31))) & 3])));
    return (signed char)(((short)(((unsigned char)(a1) <= (short)(a1))) >> ((f4(((unsigned long)(v0) != (unsigned char)(g_s32[0])), ((unsigned short)(v3) * (unsigned short)(0x8000U)), g_s32[2])) & 15)));
}

static long f6(unsigned long a0, unsigned char a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)256;
    long v1 = (long)0xffffU;
    unsigned char i1, i2, i3, i4;
    if (g_s32[1]) {
        (void)f2((-(unsigned short)(t_u8[(a0) & 3])), ((unsigned char)(g_s16[1])), ((unsigned short)(t_s8[(((signed char)(5) < (long)(t_s8[(((unsigned char)(0x12345UL) * (unsigned char)((*p_u8)))) & 3]))) & 3]) * (unsigned short)(t_u32[(g_u16[3]) & 3])));
        g_s8[3] = (signed char)(((unsigned short)(((unsigned short)(((0x80000000UL) ? (t_u32[(v1) & 3]) : (g_s16[3]))) / ((unsigned short)(f4(32767, v1, t_u8[(((long)(t_u16[(((unsigned char)(g_u32[1]) * (unsigned char)(g_s32[1]))) & 3]) < (unsigned long)(g_u32[2]))) & 3])) | 1))) * (unsigned short)(g_s16[2])));
        a2 &= (unsigned char)(((long)(f2(t_u16[((*p_u32)) & 3], 128, t_s8[(0x10000UL) & 3])) >> ((((unsigned char)(0xdeadbeefUL) / ((unsigned char)((*p_u8)) | 1))) & 31)));
    } else {
        if ((-(unsigned long)(((unsigned short)(v1) & (unsigned short)(g_s32[0]))))) {
            g_u32[0] = (unsigned long)(((unsigned char)(g_s16[2]) * (unsigned char)(((((long)(g_u32[2]) >> ((t_u16[(((a2) || (0xffffffffUL))) & 3]) & 31))) && (((unsigned char)(t_u8[((~(unsigned long)(g_u32[3]))) & 3]) * (unsigned char)(a0)))))));
        } else {
            g_u8[3] = (unsigned char)(0xffffffffUL);
        }
        v1 = (long)((unsigned long)v1 ^ (unsigned long)(((signed char)(a0))));
    }
    g_s16[0] = (short)(f0(a0, ((signed char)(((unsigned short)(t_s32[(((unsigned char)(a2) * (unsigned char)((*p_u16)))) & 3]) - (unsigned short)(a0))) >> ((((unsigned short)(t_u32[(32767) & 3]) % ((unsigned short)(256) | 1))) & 7)), ((signed char)(((unsigned short)(t_s16[(f3(0x12345UL, (*p_u8), (*p_u8))) & 3]) >> ((g_s32[1]) & 15))) > (unsigned short)(((unsigned char)((*p_u8)))))));
    (*p_u16) = (unsigned short)(f3((*p_u16), ((unsigned short)(((unsigned long)(t_s32[(0x8000U) & 3]) - (unsigned long)(7))) / ((unsigned short)(t_s16[(((signed char)(t_s16[(((unsigned char)((*p_u32)) * (unsigned char)(0x7fffffffUL))) & 3]) != (unsigned char)(a1))) & 3]) | 1)), ((unsigned char)(((unsigned long)(v0) & (unsigned long)(t_s32[(((unsigned long)(a1) ^ (unsigned long)(a1))) & 3]))) >> ((a0) & 7))));
    return (long)(4660);
}

static unsigned short f7(unsigned char a0, signed char a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)32767;
    long v1 = (long)255;
    unsigned long v2 = (unsigned long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    t_u32[(((unsigned char)((*p_u8)) * (unsigned char)(t_s16[(((unsigned short)(t_s8[(((unsigned long)(32767) & (unsigned long)(g_s8[3]))) & 3]) + (unsigned short)(a2))) & 3]))) & 3] = (unsigned long)(t_u32[(((unsigned short)(g_s16[3]) / ((unsigned short)(127) | 1))) & 3]);
    if (((((unsigned long)(g_u16[0]) << ((a2) & 31))) ? (g_s32[1]) : (((unsigned char)(g_s32[3]) >> ((0x80000000UL) & 7))))) {
        for (i2 = 0; i2 < 3; i2++) {
            g_u32[0] = (unsigned long)(f2(((unsigned char)(((a2) && (t_s8[(((unsigned short)(a1) - (unsigned short)(v0))) & 3]))) & (unsigned char)(((unsigned char)(t_s16[(((short)(0xffffffffUL))) & 3]) % ((unsigned char)(v1) | 1)))), ((long)(t_u32[(a0) & 3])), ((unsigned char)(((short)(v2) >> ((t_u16[(f1(a1, g_u32[1], 127)) & 3]) & 15))) == (short)(7))));
            g_u16[2] = (unsigned short)(((short)(((unsigned long)(((unsigned char)(a0) % ((unsigned char)(0xdeadbeefUL) | 1))) >> ((((unsigned long)((*p_u32)) >> ((t_s32[(((long)(t_u8[(((unsigned short)(0x12345UL) * (unsigned short)(127))) & 3]) >> ((g_u32[2]) & 31))) & 3]) & 31))) & 31)))));
        }
        p_u8 = &t_u8[(f2(t_s8[(((g_s32[1]) || (v0))) & 3], a0, t_u8[(((unsigned short)(0x12345UL) - (unsigned short)((*p_u32)))) & 3])) & 3];
    } else {
        a2 = (unsigned short)(((long)(((unsigned short)(((signed char)(g_u8[0]))) > (unsigned char)(((unsigned short)((*p_u32)) % ((unsigned short)(7) | 1))))) >= (unsigned long)(((unsigned long)(((unsigned char)(v2) * (unsigned char)(g_s16[3]))) + (unsigned long)(((unsigned long)(g_s16[2]) >> ((g_s16[0]) & 31)))))));
    }
    g_u32[3] = (unsigned long)(((unsigned short)(0x7fffffffUL) - (unsigned short)(((unsigned short)(((unsigned long)(g_u32[2]) + (unsigned long)(t_u16[(((unsigned char)(v0) % ((unsigned char)(g_u8[1]) | 1))) & 3]))) | (unsigned short)(((unsigned char)(v0) >> ((128) & 7)))))));
    g_u8[3] = (unsigned char)(((long)(t_u16[(((v0) ? (t_u8[(t_u32[(((signed char)(v1))) & 3]) & 3]) : (0x7fffffffUL))) & 3])));
    p_u16 = &t_u16[(f1(a2, 127, t_s8[(((long)(g_u32[2]) >> ((t_u32[(((unsigned char)(v2) & (unsigned char)(g_s16[3]))) & 3]) & 31))) & 3])) & 3];
    for (i1 = 0; i1 < 3; i1++) {
        (*p_u32) = (unsigned long)(((unsigned long)(((unsigned short)(((unsigned short)(0x12345UL) * (unsigned short)(a0))) & (unsigned short)(f4(g_s8[1], t_u32[(((unsigned short)(t_s8[(f2(v1, (*p_u32), t_s16[(((unsigned long)(v1) ^ (unsigned long)((*p_u32)))) & 3])) & 3]) ^ (unsigned short)(v1))) & 3], t_u8[(((long)(v1) <= (unsigned short)(v2))) & 3])))) + (unsigned long)(1)));
    }
    return (unsigned short)(((unsigned char)(f3(((unsigned short)(t_u16[(((unsigned short)(v2) - (unsigned short)(g_s8[3]))) & 3])), v2, ((unsigned short)(g_s32[0]) - (unsigned short)(a2)))) < (signed char)((-(unsigned long)(g_u8[1])))));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((signed char)fz_in[j][0], (long)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (unsigned char)fz_in[j][4], (unsigned short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (short)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned char)fz_in[j][9], (long)fz_in[j][10], (unsigned short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((long)fz_in[j][12], (unsigned short)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned short)fz_in[j][15], (signed char)fz_in[j][16], (unsigned long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned long)fz_in[j][18], (unsigned char)fz_in[j][19], (unsigned char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (signed char)fz_in[j][22], (unsigned short)fz_in[j][23]);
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

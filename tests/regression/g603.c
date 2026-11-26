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
    {0xd8dUL, 0xa72cUL, 0x6db6UL, 0x7fff7741UL, 0xdeadf965UL, 0xa8a2UL, 0x836bUL, 0x5818UL, 0x1256UL, 0x5368UL, 0xaa45UL, 0xa1e6UL, 0x7fff067cUL, 0xffff4e13UL, 0xdead2b5eUL, 0x5a86UL, 0xdead4787UL, 0x80005762UL, 0x2ebbUL, 0x6f53UL, 0xffff488eUL, 0xffff95b8UL, 0x4c3UL, 0x7fffd4aaUL},
    {0xca80UL, 0x650UL, 0xdde9UL, 0x6baUL, 0xdcbaUL, 0x8000e37eUL, 0x14a26UL, 0x9ed7UL, 0x5e7cUL, 0x92a2UL, 0xffff5adcUL, 0x602cUL, 0x6ba1UL, 0x3a8UL, 0xdead82f0UL, 0x626bUL, 0x9396UL, 0x800091a5UL, 0xe226UL, 0x7fff58adUL, 0xd5edUL, 0x159b4UL, 0x8000bc64UL, 0xc4efUL},
    {0x108d4UL, 0x5a30UL, 0xc021UL, 0x4340UL, 0x464eUL, 0x6770UL, 0xc683UL, 0x8b8eUL, 0xffffbfabUL, 0xc2faUL, 0x7fffd838UL, 0xffffc7e4UL, 0xc5f9UL, 0x3f1bUL, 0xdead747cUL, 0x7fff93a6UL, 0x18b2UL, 0x84a2UL, 0xc8d0UL, 0x83f9UL, 0xb8d0UL, 0x1f6daUL, 0x13f52UL, 0x7fffe348UL},
    {0x17102UL, 0xb3adUL, 0x80002c1dUL, 0x84d2UL, 0x52ceUL, 0x2762UL, 0x3ee8UL, 0xbf6fUL, 0xdead856fUL, 0x5896UL, 0x4d5fUL, 0x9813UL, 0x80006a1eUL, 0xd185UL, 0x57daUL, 0x800070a4UL, 0x8638UL, 0xffff81bbUL, 0x97ebUL, 0x1231UL, 0x5997UL, 0xca90UL, 0xfd92UL, 0xa639UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xf9b47be7UL, 0xc22b2199UL, 0x6660521fUL, 0xa4db3784UL, 0xcc3c812dUL, 0x4343e47cUL, 0x1d9efd5eUL, 0x6fc40ae7UL, 0x3a3cdc5fUL, 0x5e16ca50UL, 0x7e788692UL, 0x4c8ad452UL, 0xb036be98UL, 0xa1ba59eUL, 0x933a8257UL, 0x4d2d66e5UL, 0xba374aabUL, 0x51252267UL, 0xb65c7e6bUL, 0x7ed95b4aUL, 0x65e4d794UL, 0x1d60231UL, 0xdda5c50cUL, 0xfbfac998UL, 0x3a7c9e05UL, 0x490087ddUL, 0x68091d85UL, 0x5e383a38UL, 0xfcaceb66UL, 0x5d60fd2UL, 0xaadda475UL, 0x8e24c120UL, 0xe473c4a4UL, 0x4abe2c8UL, 0x5737647eUL, 0x7dca006bUL, 0x412929a6UL, 0xc4390fe9UL, 0xf9b48d8aUL, 0x1f856cffUL, 0x6cfeac4eUL, 0xc979cf74UL, 0x10e96e27UL, 0xb2132e85UL, 0x462645c8UL, 0xdc654045UL, 0x5870d8d9UL, 0xb3d73044UL},
    {0x73afe8f7UL, 0xca6defd2UL, 0x50631af2UL, 0xae88def2UL, 0x8996f090UL, 0x773983bUL, 0x9ac4da61UL, 0xcdd9cb53UL, 0x9fb798e1UL, 0xa78e7e64UL, 0xe27e3909UL, 0x6a28c713UL, 0x810d3491UL, 0xbdad304fUL, 0xa2b8c3f7UL, 0xf49706c8UL, 0x9fb69a9eUL, 0xa61726eaUL, 0xcd763207UL, 0x321a0db9UL, 0xd08fc571UL, 0x7e9fa439UL, 0x7e187554UL, 0x8f25aa4dUL, 0x92b9146fUL, 0xe409cb5dUL, 0xdd4227daUL, 0x850da1bUL, 0x759624afUL, 0xe70e8c1bUL, 0x4aca9307UL, 0x728822f5UL, 0x29f7900UL, 0x49d705fcUL, 0x1143a8aUL, 0x465fe27bUL, 0xa983f784UL, 0x9f0eb41dUL, 0x1835206cUL, 0x2e46db77UL, 0xf8123741UL, 0xd61a0fc1UL, 0x9ca942b0UL, 0x6df671c9UL, 0xba4c04d1UL, 0x72eec07fUL, 0xc564a908UL, 0x80b76f90UL},
    {0xc3ee6145UL, 0xd47d15abUL, 0xa5a92268UL, 0x78bdf920UL, 0x78a2f346UL, 0x2ac82c87UL, 0x34c990a3UL, 0x4663e505UL, 0x57f2f934UL, 0x1cad2925UL, 0xd2053270UL, 0x58596436UL, 0xca38e4ddUL, 0xe6a29114UL, 0x4cc32264UL, 0x4fa9228UL, 0xe4e9596cUL, 0x7194012fUL, 0xa9d5d5cfUL, 0x3f817fcdUL, 0xb48d930eUL, 0xbe645807UL, 0x8c64d87eUL, 0xa6ea8b7cUL, 0xb02ce702UL, 0x428661e8UL, 0x11a86efdUL, 0xfc20f7f8UL, 0x7f8c2489UL, 0x7c86b750UL, 0x88ad6330UL, 0x7bc47f4UL, 0xa251e86aUL, 0x2b8c7a95UL, 0xe898fcc2UL, 0xfc94a7aeUL, 0x5a792d14UL, 0x6d15bee7UL, 0x9eabdb44UL, 0x107547c8UL, 0x83f2884bUL, 0x901e6139UL, 0x1e24dd28UL, 0x1e031a34UL, 0x8aa10a53UL, 0x2d82611dUL, 0x450efdb2UL, 0xcc712b7fUL},
    {0x74c77cc2UL, 0x426c4aedUL, 0xa8d5afeaUL, 0x20d0e31eUL, 0x10a85cacUL, 0x9eaf77c0UL, 0x48191a24UL, 0x72128018UL, 0xab6628d1UL, 0x170075aeUL, 0x18dd38fbUL, 0xc4f0fea6UL, 0x3fcb9c1UL, 0xc5d95660UL, 0x2455aab6UL, 0x422cfefdUL, 0xaa7ec925UL, 0xa5c1796eUL, 0xdb622bc0UL, 0x5de8ca9eUL, 0xdaa9eb90UL, 0xd0906254UL, 0x623148b7UL, 0xe428af46UL, 0xa2d5b968UL, 0xe211fd32UL, 0xa6146ef6UL, 0xfa4bf1d9UL, 0xf0d9fccfUL, 0xa05c9f5dUL, 0xead5fd4dUL, 0xfaa89a95UL, 0x9243d6bbUL, 0x87a8af8fUL, 0x65937106UL, 0x329aac80UL, 0xb4faa08cUL, 0x65ae392fUL, 0xde628306UL, 0xfe9f8e17UL, 0x29f78c9eUL, 0x10b59225UL, 0xd179e15bUL, 0x6d92ea6eUL, 0x7530a582UL, 0x497c4403UL, 0xc7d15943UL, 0xa7f10dd6UL},
};

static signed char f0(unsigned long a0, unsigned long a1, unsigned short a2);
static unsigned long f1(signed char a0, unsigned long a1, unsigned char a2);
static unsigned short f2(unsigned long a0, short a1, long a2);
static long f3(short a0, signed char a1, long a2);
static unsigned long f4(unsigned char a0, short a1, long a2);
static long f5(long a0, signed char a1, short a2);
static unsigned long f6(signed char a0, signed char a1, unsigned long a2);
static short f7(signed char a0, short a1, long a2);

static signed char f0(unsigned long a0, unsigned long a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)0xffffU;
    unsigned long v1 = (unsigned long)0x10000UL;
    long v2 = (long)128;
    unsigned long v3 = (unsigned long)255;
    unsigned char i1, i2, i3, i4;
    a0 = (unsigned long)(((signed char)(g_u8[1]) >= (short)(3)));
    if (((unsigned char)(256) + (unsigned char)(((unsigned char)(g_s8[2]) ^ (unsigned char)(v0))))) {
        t_s8[(g_s8[0]) & 3] = (signed char)(((unsigned long)(((unsigned char)(t_u32[((-(unsigned long)(v0))) & 3]) % ((unsigned char)(((long)(0x80000000UL))) | 1))) >> ((((unsigned short)(t_u32[(((0xffffU) ? (0xffffffffUL) : (g_u16[1]))) & 3]) ^ (unsigned short)((*p_u32)))) & 31)));
        g_u8[2] ^= (unsigned char)(t_s8[((-(unsigned char)(1))) & 3]);
        for (i2 = 0; i2 < 2; i2++) {
            g_u16[1] = (unsigned short)(t_s8[(((unsigned char)(v3) % ((unsigned char)(7) | 1))) & 3]);
        }
    } else {
        if (g_s8[2]) {
            (*p_u32) = (unsigned long)(0x10000UL);
            v2 = (long)(((short)(((((signed char)(g_s8[3]) >> ((256) & 7))) ? (((unsigned long)((*p_u32)))) : (((unsigned char)((*p_u8)) / ((unsigned char)(v0) | 1))))) >> ((((unsigned short)(t_u16[(((short)(a1) < (long)(3))) & 3]))) & 15)));
        } else {
            a1 = (unsigned long)(((((unsigned short)(((short)(g_u8[1]) >> (((*p_u16)) & 15))) | (unsigned short)(a0))) || (((unsigned long)((*p_u16)) - (unsigned long)(((unsigned char)(g_s8[0]) * (unsigned char)(t_u32[(((unsigned long)(v2) << ((a1) & 31))) & 3])))))));
            (*p_u32) = (unsigned long)(a1);
        }
        t_s8[(((unsigned long)(g_u16[3]))) & 3] = (signed char)((unsigned char)t_s8[(((unsigned long)(g_u16[3]))) & 3] + (unsigned char)(t_s8[((*p_u16)) & 3]));
    }
    if ((*p_u8)) {
        p_u16 = &t_u16[(((unsigned char)(g_u16[1]) * (unsigned char)(t_u16[(((signed char)(a0))) & 3]))) & 3];
    } else {
        t_u32[(((unsigned char)(0x8000U) | (unsigned char)(4660))) & 3] = (unsigned long)(t_u16[(((long)(g_s32[1]) == (unsigned short)(v2))) & 3]);
        if (((unsigned short)(v0))) {
            t_u32[((((*p_u32)) && (t_u32[(3) & 3]))) & 3] = (unsigned long)(((unsigned short)(((unsigned short)(((unsigned char)(t_u32[(((unsigned short)(v3) > (long)(2))) & 3]) | (unsigned char)(g_s16[1]))) + (unsigned short)(((unsigned char)(g_s8[3]) ^ (unsigned char)(t_u8[(((g_u32[0]) ? (a2) : (t_s8[(((unsigned short)(g_s8[0]) << ((255) & 15))) & 3]))) & 3]))))) + (unsigned short)(((unsigned short)(((unsigned short)(0x80000000UL) <= (unsigned char)(t_u16[(((signed char)(1) != (long)(t_s8[(v1) & 3]))) & 3]))) % ((unsigned short)(0) | 1)))));
            t_u32[(((unsigned short)(t_u16[(((unsigned char)(v3) << ((a0) & 7))) & 3]) << ((g_s16[0]) & 15))) & 3] = (unsigned long)((-(unsigned long)(((unsigned short)(((signed char)(v2) >> ((0x8000U) & 7))) - (unsigned short)(((unsigned char)((*p_u8)) << ((a1) & 7)))))));
            v3 = (unsigned long)(((unsigned long)(t_s32[(((unsigned short)(32767) << ((g_u16[0]) & 15))) & 3]) ^ (unsigned long)(v0)));
        } else {
            g_s32[3] = (long)(((unsigned long)(a1) | (unsigned long)(((unsigned char)(((unsigned char)(t_u16[(g_u8[3]) & 3]) * (unsigned char)(v3))) ^ (unsigned char)(((g_u16[3]) || ((*p_u8))))))));
        }
    }
    p_u32 = &t_u32[(256) & 3];
    p_u8 = &t_u8[(v3) & 3];
    for (i1 = 0; i1 < 2; i1++) {
        if (((unsigned char)(g_s32[2]))) {
            g_u8[3] = (unsigned char)(((unsigned char)(v1) * (unsigned char)(((long)(((unsigned long)(32767) | (unsigned long)(0xffffffffUL))) >> ((0x8000U) & 31)))));
            g_u16[1] = (unsigned short)(0xdeadbeefUL);
        } else {
            v1 = (unsigned long)(((unsigned short)(((unsigned char)(((long)(0x7fffffffUL) >> ((t_u8[(((signed char)(t_u32[(((unsigned short)(v3) * (unsigned short)(g_u16[3]))) & 3]) >> ((g_u8[1]) & 7))) & 3]) & 31))))) / ((unsigned short)(g_s32[2]) | 1)));
        }
    }
    p_u8 = &t_u8[(((unsigned long)(a0) - (unsigned long)(g_s16[2]))) & 3];
    return (signed char)(t_s8[(((unsigned long)(0xffffffffUL) + (unsigned long)(0xffffffffUL))) & 3]);
}

static unsigned long f1(signed char a0, unsigned long a1, unsigned char a2)
{
    signed char v0 = (signed char)256;
    unsigned char v1 = (unsigned char)0x12345UL;
    unsigned char i1, i2, i3, i4;
    (void)f0(((unsigned short)(0x12345UL) >> ((g_s32[2]) & 15)), ((long)(127) == (signed char)(t_s32[(((g_u8[2]) ? ((*p_u32)) : (a0))) & 3])), 3);
    t_s8[(g_s16[0]) & 3] = (signed char)(((signed char)(((unsigned long)(((unsigned short)(0x8000U))) + (unsigned long)(v0))) >> ((((unsigned short)(((unsigned short)(a1) < (unsigned long)(t_s16[(a0) & 3]))) & (unsigned short)(t_s8[((((*p_u16)) || (0x10000UL))) & 3]))) & 7)));
    if (1) {
        p_u16 = &t_u16[(((unsigned long)(4660) - (unsigned long)(3))) & 3];
    } else {
        g_u16[0] = (unsigned short)(((unsigned long)(a0) - (unsigned long)(t_s16[(32767) & 3])));
        (*p_u8) = (unsigned char)(((v0) && (((((unsigned long)(g_u32[0]) | (unsigned long)(a0))) || (g_s32[0])))));
    }
    g_u8[1] |= (unsigned char)(((signed char)(((unsigned char)(g_u16[2]) / ((unsigned char)(t_s8[(((unsigned char)(128) <= (unsigned short)(4660))) & 3]) | 1))) >> ((2) & 7)));
    g_s16[1] = (short)(v1);
    return (unsigned long)((-(unsigned short)(a0)));
}

static unsigned short f2(unsigned long a0, short a1, long a2)
{
    long v0 = (long)0x8000U;
    signed char v1 = (signed char)127;
    unsigned short v2 = (unsigned short)0;
    unsigned char i1, i2, i3, i4;
    (*p_u32) ^= (unsigned long)((~(unsigned short)(((unsigned short)(t_u16[(a2) & 3]) + (unsigned short)(255)))));
    v2 = (unsigned short)(t_s16[(f1(t_s8[(((v2) || (a0))) & 3], t_s8[(((short)(t_u16[(g_s16[1]) & 3]) <= (unsigned short)(g_s32[3]))) & 3], 0x8000U)) & 3]);
    return (unsigned short)(((unsigned short)(t_s8[(g_s32[1]) & 3]) ^ (unsigned short)(g_s16[0])));
}

static long f3(short a0, signed char a1, long a2)
{
    short v0 = (short)7;
    unsigned short v1 = (unsigned short)1;
    unsigned char i1, i2, i3, i4;
    p_u16 = &t_u16[(((signed char)(0xffffU) >> ((255) & 7))) & 3];
    for (i1 = 0; i1 < 5; i1++) {
        (*p_u32) |= (unsigned long)(((g_u32[3]) ? (((unsigned long)(g_s16[3]))) : (((unsigned long)(0) >> ((g_s16[1]) & 31)))));
        a2 = (long)(((unsigned short)((*p_u16)) & (unsigned short)((((~(unsigned char)(a1))) || (v1)))));
    }
    g_s32[3] = (long)(((unsigned long)(((unsigned long)(((unsigned short)(a2) - (unsigned short)(t_s8[(((t_s32[(((unsigned short)(0x7fffffffUL) % ((unsigned short)(t_s16[(((short)(t_u16[(((unsigned char)(0xffffffffUL) / ((unsigned char)(t_u16[(((unsigned long)(g_s16[3]))) & 3]) | 1))) & 3]) >> (((*p_u16)) & 15))) & 3]) | 1))) & 3]) || (1))) & 3]))) | (unsigned long)(((unsigned short)(t_u16[(((unsigned char)(t_s8[(((unsigned char)(127) == (long)(127))) & 3]) ^ (unsigned char)((*p_u16)))) & 3]))))) & (unsigned long)(((((unsigned char)(0x10000UL) >> ((a2) & 7))) || (a0)))));
    (*p_u32) = (unsigned long)(((unsigned long)(((unsigned short)(t_u16[(((unsigned char)(t_s16[(((unsigned short)((*p_u8)) + (unsigned short)(t_s32[(((long)(a0))) & 3]))) & 3]) * (unsigned char)(g_u16[2]))) & 3]) + (unsigned short)(((unsigned char)(g_u8[0]) % ((unsigned char)(t_u16[(((unsigned short)(t_s8[(((unsigned char)(a1))) & 3]) | (unsigned short)(7))) & 3]) | 1))))) & (unsigned long)(((unsigned char)(((unsigned char)((*p_u32)) - (unsigned char)(v1))) << ((((unsigned char)(0xffffffffUL) * (unsigned char)(5))) & 7)))));
    g_s32[0] = (long)(0x12345UL);
    (void)f1(5, t_u32[(((unsigned short)(v1) >= (short)(g_u16[2]))) & 3], f1(g_s8[2], 0x10000UL, g_u32[0]));
    return (long)(((unsigned long)(v0) ^ (unsigned long)(((unsigned short)(((signed char)(128) == (unsigned short)((*p_u32)))) + (unsigned short)(((short)((*p_u32)) != (signed char)(t_u32[((~(unsigned long)(a2))) & 3])))))));
}

static unsigned long f4(unsigned char a0, short a1, long a2)
{
    short v0 = (short)0x8000U;
    long v1 = (long)256;
    unsigned short v2 = (unsigned short)0x12345UL;
    long v3 = (long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        p_u16 = &t_u16[(((unsigned long)(t_u32[(t_s32[(((short)(g_s32[1]) == (unsigned long)(t_u32[(f1(v2, g_s16[0], 255)) & 3]))) & 3]) & 3]) ^ (unsigned long)(256))) & 3];
    }
    t_u8[(t_s16[(((unsigned short)(v0) == (signed char)(g_s16[0]))) & 3]) & 3] = (unsigned char)(((unsigned long)(((unsigned long)(((unsigned long)(g_s16[3]) >> ((t_s16[(((unsigned char)(v1) >> ((t_s8[(((signed char)(g_s8[0]) >> ((127) & 7))) & 3]) & 7))) & 3]) & 31))) - (unsigned long)(((signed char)(t_u8[(((signed char)((*p_u32)))) & 3]))))) - (unsigned long)(((((unsigned long)(t_s16[(a1) & 3]) | (unsigned long)(g_s8[3]))) ? (t_s32[(f2(0x80000000UL, t_u8[((*p_u8)) & 3], t_s8[((-(unsigned char)(t_s8[(((long)(v2) >> ((v0) & 31))) & 3]))) & 3])) & 3]) : (((signed char)(g_s16[1]) >> ((g_u8[2]) & 7)))))));
    g_s16[0] = (short)(t_s16[(f1(5, 5, a0)) & 3]);
    t_u16[(((unsigned short)(2) + (unsigned short)(t_u32[(((unsigned short)(a1) != (unsigned short)(g_s8[0]))) & 3]))) & 3] = (unsigned short)(((unsigned long)((-(unsigned long)(0))) - (unsigned long)(a2)));
    if (((unsigned short)(((unsigned char)(t_s32[(0x8000U) & 3]) % ((unsigned char)(v0) | 1))) - (unsigned short)(((unsigned long)(g_s32[3]) | (unsigned long)(a0))))) {
        (void)f3(((unsigned short)(a0) >> ((0x10000UL) & 15)), ((unsigned long)((*p_u16)) & (unsigned long)(v0)), ((unsigned long)(t_u32[(((g_s16[3]) ? (t_s32[(((unsigned short)(t_u16[(((unsigned char)(0x7fffffffUL))) & 3]))) & 3]) : (4660))) & 3]) < (unsigned short)(g_s16[3])));
        if (((signed char)(((unsigned short)(a1) != (unsigned short)(g_u32[1]))))) {
            a0 = (unsigned char)(((unsigned short)((((~(unsigned char)(t_u16[(0xdeadbeefUL) & 3]))) || (((unsigned long)(t_s16[(t_u16[(((unsigned short)(t_u32[((-(unsigned short)(t_u32[(((v0) ? (t_s16[(((unsigned long)(t_u32[(((unsigned char)(g_s32[1]) >> ((a2) & 7))) & 3]) | (unsigned long)(t_u16[(((short)(128) >> ((v1) & 15))) & 3]))) & 3]) : (a1))) & 3]))) & 3]) != (unsigned char)(255))) & 3]) & 3]) + (unsigned long)(a1)))))));
        } else {
            g_s16[3] = (short)(((unsigned short)(0x12345UL) >> ((((unsigned short)(((unsigned short)(t_s8[(((long)(t_s8[(0x10000UL) & 3]))) & 3]) == (unsigned short)(g_u16[3]))) << ((((unsigned short)(a0) | (unsigned short)(t_u16[(g_s16[0]) & 3]))) & 15))) & 15)));
            a2 = (long)(((unsigned short)(0x80000000UL) & (unsigned short)(f2(v0, ((unsigned char)(t_s8[(((unsigned long)(128) << ((g_s8[1]) & 31))) & 3]) * (unsigned char)(g_u8[2])), t_u16[(g_s16[3]) & 3]))));
        }
        if (((unsigned char)(((unsigned long)(t_s32[(((unsigned long)(a2) - (unsigned long)(t_u16[(a2) & 3]))) & 3]) <= (unsigned long)(a2))) / ((unsigned char)(((unsigned char)(a0) - (unsigned char)(g_u8[2]))) | 1))) {
            (*p_u8) = (unsigned char)(((unsigned char)(v3) / ((unsigned char)(g_u16[3]) | 1)));
            a1 = (short)(((unsigned short)(a0) < (unsigned long)(g_s32[0])));
            v0 = (short)(f2(((unsigned char)(g_u16[1]) ^ (unsigned char)(((unsigned short)(g_u16[3]) % ((unsigned short)(t_u16[(((unsigned long)(t_u32[(((unsigned char)((*p_u32)) >= (unsigned short)(t_s32[(((unsigned short)(g_s32[0]) - (unsigned short)(t_u8[(t_u8[((*p_u8)) & 3]) & 3]))) & 3]))) & 3]) + (unsigned long)(a2))) & 3]) | 1)))), ((unsigned short)((*p_u8)) & (unsigned short)(3)), ((((unsigned long)(t_u16[(128) & 3]) | (unsigned long)(t_u16[(f2(t_s8[(((long)(t_u32[(((unsigned short)((*p_u32)) % ((unsigned short)(5) | 1))) & 3]) >= (short)(a0))) & 3], t_s32[(g_s16[2]) & 3], 0xffffU)) & 3]))) || (((unsigned short)((*p_u16)) * (unsigned short)(t_u32[(((unsigned char)(v2) & (unsigned char)(v3))) & 3]))))));
        } else {
            t_s16[(((unsigned short)(v3) - (unsigned short)(v2))) & 3] = (short)(((long)(((unsigned char)(((unsigned char)(0x80000000UL) ^ (unsigned char)(t_s8[(g_u8[3]) & 3]))))) <= (long)(128)));
            t_s32[(((unsigned long)((*p_u32)) <= (unsigned long)(t_u32[(((long)(g_u16[0]))) & 3]))) & 3] = (long)(((g_u16[0]) || (((unsigned short)(((signed char)(t_u16[(((unsigned char)(g_u8[1]) >> ((t_u8[(((v1) ? (t_s16[(a0) & 3]) : (t_u16[(((short)(g_u8[2]))) & 3]))) & 3]) & 7))) & 3])))))));
        }
    } else {
        (*p_u32) = (unsigned long)(((short)(((unsigned short)(((signed char)(g_u32[0]) <= (unsigned long)(0x7fffffffUL))) > (unsigned long)(((unsigned short)(g_u32[3]) << ((t_u16[((!(unsigned long)(v1))) & 3]) & 15)))))));
        t_s32[(((a1) ? (t_u8[(((signed char)(v2))) & 3]) : (g_s16[3]))) & 3] = (long)((unsigned long)t_s32[(((a1) ? (t_u8[(((signed char)(v2))) & 3]) : (g_s16[3]))) & 3] - (unsigned long)(((unsigned long)(((unsigned short)(g_s32[1]) - (unsigned short)(g_s16[2]))) + (unsigned long)(((unsigned short)(v3) & (unsigned short)(0x8000U))))));
    }
    if ((-(unsigned short)(((unsigned long)(2) | (unsigned long)(t_s16[((!(unsigned short)(t_u8[(((unsigned short)(g_s16[0]))) & 3]))) & 3]))))) {
        (void)f3(((unsigned char)(0xffffU) % ((unsigned char)(t_u16[(((unsigned long)(g_s8[1]) & (unsigned long)(v0))) & 3]) | 1)), (!(unsigned long)(32767)), (((*p_u8)) || (5)));
        (void)f2(((unsigned short)(g_s32[2]) - (unsigned short)(t_s16[(g_u16[2]) & 3])), ((unsigned char)(a0) * (unsigned char)((*p_u32))), ((unsigned char)(g_s16[2]) & (unsigned char)(a1)));
        v1 = (long)((unsigned long)v1 | (unsigned long)(((unsigned short)(2))));
    } else {
        (void)f1(((unsigned short)(v2) + (unsigned short)(t_u16[(((unsigned short)(v2))) & 3])), ((unsigned short)(t_s32[(((signed char)((*p_u32)) >> ((127) & 7))) & 3]) * (unsigned short)(a1)), ((long)(t_u32[(((short)((*p_u32)) == (unsigned short)(v1))) & 3])));
    }
    if (((unsigned long)(((unsigned short)(a1) | (unsigned short)((*p_u32)))))) {
        g_s16[2] = (short)(g_s32[2]);
        if (((long)(((signed char)(t_u16[((!(unsigned char)(g_u8[2]))) & 3]) >> (((*p_u32)) & 7))) >> ((t_u16[(t_s8[(((unsigned long)(v2) - (unsigned long)(127))) & 3]) & 3]) & 31))) {
            g_u16[3] = (unsigned short)(((signed char)(v3) >> ((g_s32[3]) & 7)));
            g_s32[1] = (long)(((unsigned short)(((((unsigned long)(3))) || (((unsigned char)(3) << (((*p_u16)) & 7))))) >> ((256) & 15)));
        } else {
            g_s16[3] = (short)(t_u8[(((signed char)(t_u16[(g_s8[0]) & 3]))) & 3]);
            (*p_u8) = (unsigned char)(((unsigned long)(((unsigned short)(((unsigned short)((*p_u32)) | (unsigned short)(0x80000000UL))) >> ((((short)(g_s32[3]))) & 15))) + (unsigned long)(g_s8[1])));
        }
        a2 = (long)(((unsigned long)(((short)(((unsigned short)(a0) << ((t_s8[(((unsigned char)(g_s32[2]) <= (signed char)(v1))) & 3]) & 15))) >> ((((unsigned long)(t_s16[(((unsigned long)(g_s16[3]) & (unsigned long)(g_s16[3]))) & 3]) << ((g_u8[1]) & 31))) & 15))) ^ (unsigned long)(((unsigned char)(f0((*p_u8), 255, a0))))));
    } else {
        v0 = (short)(((unsigned long)(f3(t_s16[(((unsigned long)(t_s16[(((unsigned long)(v1) ^ (unsigned long)(t_s8[(((unsigned short)(a1) << ((g_u32[1]) & 15))) & 3]))) & 3]) >> ((g_s32[2]) & 31))) & 3], ((unsigned long)((*p_u8)) >> ((a1) & 31)), ((unsigned short)(g_u16[2]) & (unsigned short)(g_u16[1])))) & (unsigned long)(((unsigned short)(((unsigned char)((*p_u32)) % ((unsigned char)(a0) | 1))) != (long)(((unsigned long)(a0)))))));
        (*p_u16) = (unsigned short)(t_u32[(g_s16[3]) & 3]);
    }
    return (unsigned long)(((long)(((unsigned short)(((unsigned short)(v2) ^ (unsigned short)(v0))) & (unsigned short)(((long)(v2) >> ((255) & 31))))) >> ((((t_s16[(((3) ? (t_u32[(((unsigned short)(t_u8[(((a0) && (t_s16[(((unsigned char)(v1) ^ (unsigned char)(1))) & 3]))) & 3]) == (long)(v3))) & 3]) : (a2))) & 3]) || (((signed char)(v2) >> ((0x80000000UL) & 7))))) & 31)));
}

static long f5(long a0, signed char a1, short a2)
{
    unsigned char v0 = (unsigned char)127;
    signed char v1 = (signed char)255;
    unsigned short v2 = (unsigned short)0xffffffffUL;
    unsigned short v3 = (unsigned short)127;
    unsigned char i1, i2, i3, i4;
    v2 = (unsigned short)(((unsigned char)(((((signed char)(v3) >> ((g_u32[1]) & 7))) ? (g_s8[0]) : (((long)(g_s32[0]) >> ((g_s32[0]) & 31))))) != (signed char)(0x10000UL)));
    return (long)(((unsigned char)((*p_u16)) & (unsigned char)(((signed char)(((short)(4660)))))));
}

static unsigned long f6(signed char a0, signed char a1, unsigned long a2)
{
    signed char v0 = (signed char)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    g_s8[2] = (signed char)(((unsigned short)(((long)(((unsigned char)(t_s32[(((long)((*p_u32)))) & 3]) << ((t_s16[(((unsigned char)(0x7fffffffUL) - (unsigned char)(t_u8[(((unsigned short)(g_s16[0]) & (unsigned short)(t_s8[(0xdeadbeefUL) & 3]))) & 3]))) & 3]) & 7))))) * (unsigned short)(((unsigned short)(((long)(1))) * (unsigned short)(((unsigned long)(g_s8[0]) != (unsigned short)(0xffffU)))))));
    (void)f4(a1, ((256) && (1)), a1);
    a1 = (signed char)(255);
    (*p_u16) = (unsigned short)(t_s32[(((long)(v0) < (long)(a0))) & 3]);
    if (((t_s16[(t_u32[(((unsigned short)((*p_u8)))) & 3]) & 3]) && (((short)((*p_u8)) <= (unsigned long)(v0))))) {
        if (v0) {
            v0 = (signed char)(a1);
            (*p_u16) = (unsigned short)(((long)(t_s8[(((unsigned char)(t_s32[(g_s8[3]) & 3]) & (unsigned char)(g_u32[1]))) & 3]) >> ((((long)(((0x10000UL) ? (255) : (256))) < (unsigned char)(((long)(a2) >> ((0x7fffffffUL) & 31))))) & 31)));
            v0 = (signed char)(((g_u32[2]) || (f3(((signed char)(3) >> ((255) & 7)), f5((*p_u32), t_u8[(((unsigned char)(t_s8[(0x80000000UL) & 3]) - (unsigned char)(v0))) & 3], (*p_u8)), ((unsigned short)(g_s16[2]) * (unsigned short)(g_u8[1]))))));
        } else {
            (*p_u32) = (unsigned long)(((unsigned long)((-(unsigned long)(((signed char)((*p_u16)) >> ((g_u32[2]) & 7))))) - (unsigned long)(f4(((unsigned char)(0xffffU) / ((unsigned char)(t_u32[(f0(a0, a1, 0xdeadbeefUL)) & 3]) | 1)), ((unsigned char)(g_u16[2]) ^ (unsigned char)(t_u16[(((unsigned short)(3) % ((unsigned short)(t_u32[(((unsigned long)(a2) == (long)(v0))) & 3]) | 1))) & 3])), ((t_s8[(f4((*p_u32), v0, g_u16[1])) & 3]) && (g_u32[1]))))));
        }
        (*p_u32) += (unsigned long)(a2);
    } else {
        t_s32[(0x12345UL) & 3] = (long)(((signed char)(((unsigned long)(((unsigned char)(a1) >= (long)(g_s8[2]))))) <= (unsigned short)(((unsigned short)(((unsigned long)(0x7fffffffUL) << (((*p_u16)) & 31))) > (unsigned char)(g_s8[2])))));
        if (g_u16[2]) {
            t_s8[(((0xffffffffUL) && (255))) & 3] = (signed char)(f2((*p_u8), ((signed char)(((unsigned char)((*p_u16)))) > (long)(((unsigned char)(0xffffU) * (unsigned char)(0x12345UL)))), ((unsigned long)(((unsigned short)(4660) >> ((a1) & 15))) | (unsigned long)(((unsigned short)(0x7fffffffUL) - (unsigned short)(t_u32[(((unsigned short)(a2) >> ((g_u8[3]) & 15))) & 3]))))));
        } else {
            a2 = (unsigned long)(((unsigned short)(t_s32[(((unsigned char)(a2) - (unsigned char)(g_s8[0]))) & 3]) * (unsigned short)(((short)(g_s16[1])))));
        }
    }
    return (unsigned long)(f1(a2, ((unsigned long)(((long)(a2) >> ((0xffffU) & 31))) & (unsigned long)(f0(0x80000000UL, a0, g_u32[1]))), g_u32[2]));
}

static short f7(signed char a0, short a1, long a2)
{
    unsigned long v0 = (unsigned long)32767;
    unsigned char i1, i2, i3, i4;
    (*p_u16) ^= (unsigned short)(2);
    return (short)(0xdeadbeefUL);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (unsigned long)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (unsigned long)fz_in[j][4], (unsigned char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (short)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (signed char)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (short)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((long)fz_in[j][15], (signed char)fz_in[j][16], (short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((signed char)fz_in[j][18], (signed char)fz_in[j][19], (unsigned long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((signed char)fz_in[j][21], (short)fz_in[j][22], (long)fz_in[j][23]);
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

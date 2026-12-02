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
    {0xce1bUL, 0xcd0cUL, 0x91a4UL, 0x54eeUL, 0xdead0f27UL, 0x3b56UL, 0x4e32UL, 0x416fUL, 0xfffbUL, 0x44c6UL, 0x15a35UL, 0x9621UL, 0x1e51UL, 0x5d16UL, 0x7fff354eUL, 0xa6ebUL, 0xe856UL, 0xdead5969UL, 0x80003ef0UL, 0xefdeUL, 0x67d5UL, 0x8000fbfaUL, 0xf79cUL, 0x8c0bUL},
    {0x28b4UL, 0x14cebUL, 0xff7fUL, 0x13daUL, 0x5e3dUL, 0x2b86UL, 0xbae1UL, 0x8ac7UL, 0xc19eUL, 0xdeadd246UL, 0x1a752UL, 0x6c27UL, 0x7fff9147UL, 0x7fc5UL, 0xffff98ebUL, 0x1d45aUL, 0xbe8cUL, 0xbbbbUL, 0xe0eeUL, 0xec47UL, 0xeb0cUL, 0x7fff0ec3UL, 0xffffd7b0UL, 0xc74aUL},
    {0xc756UL, 0x7fff8108UL, 0x28a6UL, 0xe429UL, 0x747aUL, 0x9884UL, 0x74deUL, 0x3d53UL, 0xa6adUL, 0xc453UL, 0xf0aUL, 0x8000d236UL, 0x3763UL, 0xffff7d34UL, 0x5ec9UL, 0x1c82dUL, 0xd0e2UL, 0x7fff0f7aUL, 0xa47dUL, 0xac87UL, 0xdead8b5fUL, 0xe3ccUL, 0x4736UL, 0x7fffe5b5UL},
    {0x7ffff45bUL, 0xffff71a0UL, 0xedc0UL, 0xdcfeUL, 0x45bcUL, 0x8974UL, 0x80002675UL, 0x17c78UL, 0x7fff8eebUL, 0x14d01UL, 0x80004fd3UL, 0xddcfUL, 0xde4UL, 0x9a5bUL, 0xcf14UL, 0xbbe3UL, 0xcd14UL, 0xb141UL, 0x2669UL, 0x64d8UL, 0x80004b7cUL, 0x89bbUL, 0xdbfcUL, 0x9e5cUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x5032f9aaUL, 0x2e8fc331UL, 0x5876bc35UL, 0x8d5ec5e0UL, 0xf910be6cUL, 0xa3858ec8UL, 0x2d072cc8UL, 0xf39272ccUL, 0xd38b6122UL, 0x370c780fUL, 0x89d6d8a2UL, 0xc56751ebUL, 0xa4ca561aUL, 0x75989394UL, 0x4742ea2eUL, 0x95069b32UL, 0x15be2876UL, 0xe26caba9UL, 0x29df9f3fUL, 0xacf0509dUL, 0xaee9ba4eUL, 0x13a8371bUL, 0xb3358e3bUL, 0xae3a8158UL, 0xdf7a4acbUL, 0xed925eeaUL, 0x77232f55UL, 0x2a8d1410UL, 0x3fe5d831UL, 0x8ad5217aUL, 0x594e99f3UL, 0x8602c0c9UL, 0x1e51e85eUL, 0xb30bd82aUL, 0x38f1f607UL, 0x78f4e50cUL, 0x499a28d9UL, 0x1deabd26UL, 0x6306b5eaUL, 0xeca00c90UL, 0xa9b0d646UL, 0x1f6758c8UL, 0xda23b8a6UL, 0xaa901e50UL, 0x84ec4a6eUL, 0xfba925b7UL, 0xdb33c196UL, 0xff47be7eUL},
    {0xe3872492UL, 0x9ff846e4UL, 0xbf4fa626UL, 0x4bb2da6aUL, 0xd4b5790fUL, 0x49d6b353UL, 0x33722f89UL, 0x5377f57aUL, 0xe47524cfUL, 0xaa30a7ceUL, 0xdd4d53d0UL, 0x6f20f963UL, 0xf6ff0ddeUL, 0xdafc30eUL, 0x4ef77cbUL, 0x7d06c9c7UL, 0x71c9e54cUL, 0xd537b10bUL, 0xd37e04UL, 0x5fdaeedaUL, 0xb297115eUL, 0x6fa11322UL, 0x7faf9d3UL, 0xf10cd674UL, 0x4eb8296eUL, 0xc6b1128eUL, 0x4dae654eUL, 0xb91c378eUL, 0x611c65aaUL, 0x5d5002e0UL, 0x13915602UL, 0x8024c420UL, 0x76a364bfUL, 0x1266b638UL, 0xe0e62ec8UL, 0xd50dd719UL, 0x342e282eUL, 0xedd80fcfUL, 0x7a7417cUL, 0x203e98a2UL, 0x4911958bUL, 0xd3871706UL, 0x4a0c1489UL, 0x35ff4980UL, 0x8d985ff3UL, 0x9bfa998cUL, 0xc6ceb8f5UL, 0xa8b10598UL},
    {0xf1aa3c68UL, 0x400552f2UL, 0xc82d7619UL, 0x69029cffUL, 0x6f808b6cUL, 0xee0aa7f0UL, 0x6d5046d4UL, 0xbc66d8deUL, 0xfcb39811UL, 0x5b224e9UL, 0xfa9b295UL, 0x737b4060UL, 0x4afc72b2UL, 0x6c4d94e7UL, 0xc480770eUL, 0x4d96b8dUL, 0x8e966098UL, 0x326ab0b7UL, 0x92ce5cabUL, 0x9da21fdeUL, 0xbbe29983UL, 0xfa5c778fUL, 0x9c2e8308UL, 0xc90cb593UL, 0x1a2605c2UL, 0x4a7fed04UL, 0x954aea70UL, 0x70f5f222UL, 0xa96adaefUL, 0x822e3f22UL, 0x485c27adUL, 0x68d7cd81UL, 0xcce12f35UL, 0x11ca02baUL, 0xd0f32a7dUL, 0x77ee2e7eUL, 0x703f8cf9UL, 0x1c0624e5UL, 0xac8536b2UL, 0xff7629f0UL, 0xd8f3a69bUL, 0x5f5fc85cUL, 0xc05ee4dcUL, 0x3a40ca9fUL, 0xefb41611UL, 0xccf66005UL, 0xec9de1dbUL, 0x4ee83f4dUL},
    {0x4290e319UL, 0x448530e4UL, 0xf21bb26fUL, 0xd14bf59UL, 0xc64497caUL, 0x174624a9UL, 0xb1c450UL, 0xd8383f63UL, 0xf239a50eUL, 0x1c1b3f6bUL, 0xeb9d77d5UL, 0x3cab292aUL, 0x98cb3a0cUL, 0x2356b41aUL, 0xc627f0d2UL, 0x7108882dUL, 0x8963e6e2UL, 0xaa362fd4UL, 0x63c37061UL, 0xed8ba401UL, 0xbf972ca3UL, 0x1683f9a5UL, 0xbf44c7fUL, 0x8c7e1c1fUL, 0x42c28678UL, 0x36cda482UL, 0x6a462468UL, 0xe43f893eUL, 0xb4568999UL, 0x16ab51f3UL, 0xa2fd3f18UL, 0xcbe8bccdUL, 0x86d7a85cUL, 0x27115cb9UL, 0x1b2c1585UL, 0x1f83c31aUL, 0x6534a74cUL, 0xbbf912d9UL, 0x7f4ddc00UL, 0xf8461a85UL, 0x75f544f3UL, 0x7955ca42UL, 0xe740241UL, 0xe3cef767UL, 0xd5c77760UL, 0x2690cba3UL, 0x6d2d203dUL, 0xb2edd0b9UL},
};

static short f0(short a0, long a1, unsigned short a2);
static unsigned char f1(short a0, short a1, signed char a2);
static long f2(signed char a0, signed char a1, unsigned short a2);
static short f3(long a0, unsigned short a1, unsigned char a2);
static unsigned long f4(unsigned char a0, short a1, unsigned long a2);
static short f5(unsigned char a0, short a1, signed char a2);
static signed char f6(long a0, unsigned short a1, unsigned long a2);
static short f7(short a0, unsigned long a1, long a2);

static short f0(short a0, long a1, unsigned short a2)
{
    signed char v0 = (signed char)2;
    unsigned short v1 = (unsigned short)255;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        for (i2 = 0; i2 < 5; i2++) {
            (*p_u16) = (unsigned short)(((unsigned long)(((unsigned char)(((unsigned short)(0x8000U) % ((unsigned short)(4660) | 1))) << ((((long)(g_s16[1]) <= (unsigned short)(0xffffU))) & 7))) ^ (unsigned long)(((signed char)(((v1) ? (4660) : (t_s16[(((unsigned short)(v1) / ((unsigned short)(v1) | 1))) & 3])))))));
            (*p_u8) = (unsigned char)(((unsigned char)(((unsigned long)((!(unsigned short)(v0))) | (unsigned long)(((unsigned short)(v1) & (unsigned short)(t_u8[(t_s32[(g_u8[1]) & 3]) & 3]))))) ^ (unsigned char)(0x80000000UL)));
        }
    }
    g_s16[3] = (short)(((unsigned long)(((unsigned long)(g_u32[0]) << ((((unsigned char)(4660) % ((unsigned char)(g_s8[2]) | 1))) & 31))) >> ((((signed char)(((unsigned char)(t_u32[(((short)(t_s16[(((unsigned short)(0) | (unsigned short)(g_s16[3]))) & 3]) >> ((g_s8[0]) & 15))) & 3]) / ((unsigned char)(t_u8[((((*p_u16)) ? (g_s8[1]) : (a0))) & 3]) | 1))) >> ((a0) & 7))) & 31)));
    g_s16[2] = (short)(((unsigned short)(((((unsigned char)(v0) | (unsigned char)(t_s16[(g_s16[2]) & 3]))) || (((unsigned char)(g_u32[1]) / ((unsigned char)(v1) | 1))))) < (unsigned short)(((unsigned long)(((unsigned short)(0x10000UL) - (unsigned short)(0xffffffffUL))) | (unsigned long)(t_s16[(((unsigned char)(g_u8[1]) | (unsigned char)((*p_u8)))) & 3])))));
    a1 = (long)((unsigned long)a1 - (unsigned long)(0x7fffffffUL));
    return (short)(((unsigned char)(((long)((*p_u32)) >> ((((unsigned long)(t_s8[(0x80000000UL) & 3]) <= (unsigned short)(a0))) & 31))) / ((unsigned char)(((unsigned char)(t_u8[(((unsigned char)(g_u16[2]) << ((g_u8[1]) & 7))) & 3]) ^ (unsigned char)(((signed char)(t_u32[(((short)(t_u32[(t_s32[(((unsigned long)(7) + (unsigned long)((*p_u32)))) & 3]) & 3]) >> ((g_s8[0]) & 15))) & 3]) >> ((v1) & 7))))) | 1)));
}

static unsigned char f1(short a0, short a1, signed char a2)
{
    unsigned short v0 = (unsigned short)0x7fffffffUL;
    unsigned char v1 = (unsigned char)32767;
    unsigned long v2 = (unsigned long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[(((unsigned long)(g_u16[1]))) & 3];
    return (unsigned char)(a2);
}

static long f2(signed char a0, signed char a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)127;
    signed char v1 = (signed char)3;
    unsigned long v2 = (unsigned long)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    t_u32[(((unsigned long)(t_s8[(((unsigned long)(4660) > (unsigned char)(t_s16[(((unsigned short)(g_s16[2]) >= (unsigned short)(g_s32[1]))) & 3]))) & 3]) > (unsigned char)(g_s16[1]))) & 3] += (unsigned long)(f0(a0, ((long)(a1) >> ((v1) & 31)), ((unsigned short)(g_u32[3]) << ((t_u8[(((long)(g_u32[0]))) & 3]) & 15))));
    for (i1 = 0; i1 < 2; i1++) {
        (void)f1(((v2) ? (g_s8[0]) : (a2)), ((unsigned long)(g_u16[1]) >> ((t_s8[(((unsigned char)(a1) / ((unsigned char)(v1) | 1))) & 3]) & 31)), g_s16[0]);
    }
    for (i1 = 0; i1 < 1; i1++) {
        for (i2 = 0; i2 < 3; i2++) {
            v0 = (unsigned short)(((unsigned char)((*p_u16)) * (unsigned char)(((unsigned short)(((short)(g_s8[2]))) * (unsigned short)(((unsigned long)(v0) >= (signed char)(3)))))));
        }
        (void)f1(((unsigned short)(g_u32[3]) * (unsigned short)((*p_u32))), ((v0) ? ((*p_u8)) : (a0)), v1);
        t_u8[(((unsigned char)(t_u32[(f0(a2, 0xdeadbeefUL, 255)) & 3]) == (unsigned short)(a0))) & 3] = (unsigned char)(a0);
    }
    a2 = (unsigned short)(t_u32[(f0(0xffffU, g_s32[1], 0x80000000UL)) & 3]);
    for (i1 = 0; i1 < 4; i1++) {
        if (((unsigned char)(((unsigned short)(t_s32[((((*p_u16)) ? ((*p_u16)) : (32767))) & 3]) & (unsigned short)(a1))) | (unsigned char)(g_u32[2]))) {
            t_u32[(((unsigned short)(0x10000UL) | (unsigned short)(0))) & 3] = (unsigned long)((!(unsigned char)(((((signed char)(a1))) ? (t_s32[(((unsigned char)(5) + (unsigned char)(0))) & 3]) : (((unsigned short)(g_u32[3]) % ((unsigned short)(t_u8[(g_u16[1]) & 3]) | 1)))))));
            a1 = (signed char)(0x7fffffffUL);
        } else {
            t_u8[(((unsigned short)(127) ^ (unsigned short)(v2))) & 3] = (unsigned char)(f1(((signed char)(((unsigned char)(a0) / ((unsigned char)(g_u16[2]) | 1)))), v1, ((((unsigned short)(g_u8[0]) << ((4660) & 15))) ? (((long)(g_s8[0]) != (unsigned char)(g_u32[1]))) : (f0(g_s16[3], a2, g_s8[3])))));
            (*p_u8) = (unsigned char)(1);
        }
    }
    (*p_u32) = (unsigned long)(((unsigned char)((!(unsigned long)(t_u32[(((unsigned short)(t_u32[(f0(g_s32[2], v2, g_u8[0])) & 3]))) & 3]))) * (unsigned char)(((unsigned short)((~(unsigned long)(g_u8[3]))) % ((unsigned short)(((unsigned short)(5) >> ((t_s16[(((long)(g_s16[0]) >> ((128) & 31))) & 3]) & 15))) | 1)))));
    return (long)(((unsigned long)(((unsigned short)(((unsigned short)(g_s32[1]) << ((0xdeadbeefUL) & 15))) | (unsigned short)(t_u32[(((long)(t_u32[(((long)(a1) < (unsigned char)(0x80000000UL))) & 3]))) & 3])))));
}

static short f3(long a0, unsigned short a1, unsigned char a2)
{
    long v0 = (long)0x7fffffffUL;
    unsigned long v1 = (unsigned long)0xffffffffUL;
    long v2 = (long)7;
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[(((unsigned char)(v2) | (unsigned char)(a2))) & 3];
    t_s32[(((unsigned long)(g_u32[3]) == (signed char)(0xffffffffUL))) & 3] = (long)(((unsigned short)(g_s32[0]) - (unsigned short)(((((unsigned char)(a2) << ((a0) & 7))) && (((long)(g_s16[1]) == (signed char)(a0)))))));
    g_u16[2] = (unsigned short)(((unsigned short)(t_s32[(((unsigned short)(a1) & (unsigned short)(0x10000UL))) & 3])));
    v0 = (long)(v1);
    a1 = (unsigned short)(t_u8[(((g_u8[2]) ? ((*p_u16)) : ((*p_u32)))) & 3]);
    if (((signed char)(f2(0x8000U, t_s32[(((signed char)(128))) & 3], v2)))) {
        for (i2 = 0; i2 < 3; i2++) {
            v0 = (long)(t_s16[(((short)((*p_u32)) != (unsigned char)(a0))) & 3]);
        }
        if (g_s16[0]) {
            v1 = (unsigned long)(((unsigned char)(g_s8[2]) | (unsigned char)(g_s32[2])));
        } else {
            t_u32[(((unsigned char)(a1) % ((unsigned char)(t_u8[(((long)(0) == (short)(0xffffU))) & 3]) | 1))) & 3] = (unsigned long)(((unsigned short)(((unsigned char)(t_s8[(v1) & 3]) > (unsigned long)(((unsigned char)(g_u32[1]) * (unsigned char)(t_u16[(2) & 3]))))) & (unsigned short)((~(unsigned short)(((unsigned long)(v0) + (unsigned long)(0xffffffffUL)))))));
        }
        t_s32[((~(unsigned short)(a0))) & 3] = (long)(((unsigned short)(((unsigned char)(((unsigned char)(a2) | (unsigned char)(0))) % ((unsigned char)(t_u8[(((unsigned short)(g_s16[3]) + (unsigned short)(t_u16[(((unsigned short)(0x7fffffffUL) % ((unsigned short)(t_u16[(((unsigned char)(t_u16[(((unsigned short)(a2) > (long)(g_s16[1]))) & 3]) << ((7) & 7))) & 3]) | 1))) & 3]))) & 3]) | 1))) >= (unsigned long)(((unsigned short)(v0)))));
    } else {
        t_u32[(((unsigned short)((*p_u32)) << ((a0) & 15))) & 3] = (unsigned long)(((v2) ? (((unsigned short)(((unsigned short)(t_s8[(((unsigned long)(t_u32[((*p_u8)) & 3]) - (unsigned long)(5))) & 3]) * (unsigned short)(v0))) % ((unsigned short)(g_u16[2]) | 1))) : (((unsigned short)(t_u32[(((unsigned long)((*p_u16)) + (unsigned long)(a2))) & 3])))));
        p_u8 = &t_u8[(a0) & 3];
    }
    return (short)(((signed char)(((unsigned short)(((signed char)(v0) == (signed char)((*p_u32)))) << ((g_u16[2]) & 15))) == (short)((*p_u16))));
}

static unsigned long f4(unsigned char a0, short a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)7;
    unsigned char i1, i2, i3, i4;
    p_u16 = &t_u16[(t_u32[(((t_u32[(((unsigned long)(a1) & (unsigned long)(t_s16[(((short)(3))) & 3]))) & 3]) || (t_s8[(32767) & 3]))) & 3]) & 3];
    p_u32 = &t_u32[(1) & 3];
    return (unsigned long)(0xffffU);
}

static short f5(unsigned char a0, short a1, signed char a2)
{
    signed char v0 = (signed char)32767;
    long v1 = (long)4660;
    unsigned long v2 = (unsigned long)32767;
    long v3 = (long)255;
    unsigned char i1, i2, i3, i4;
    g_s16[2] = (short)(((unsigned char)((-(unsigned char)(v2))) - (unsigned char)(((short)(((short)(t_s32[(f0(32767, g_u8[3], g_s16[1])) & 3]))) >= (unsigned short)((!(unsigned short)(0)))))));
    v1 = (long)((unsigned long)v1 | (unsigned long)(t_u16[(t_s32[(t_u8[(((unsigned char)(0x7fffffffUL) << ((v2) & 7))) & 3]) & 3]) & 3]));
    t_s8[(f1(g_s32[1], g_u8[0], a0)) & 3] = (signed char)((unsigned char)t_s8[(f1(g_s32[1], g_u8[0], a0)) & 3] - (unsigned char)(5));
    return (short)(((unsigned char)(256) & (unsigned char)(((unsigned char)(((unsigned char)(t_s16[(((a1) ? (0x7fffffffUL) : (v1))) & 3]) * (unsigned char)(g_u16[3]))) & (unsigned char)(((long)(1) < (long)(32767)))))));
}

static signed char f6(long a0, unsigned short a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)4660;
    unsigned long v1 = (unsigned long)127;
    unsigned char i1, i2, i3, i4;
    a2 = (unsigned long)((-(unsigned char)(((unsigned char)(((unsigned short)(g_s8[1]) ^ (unsigned short)(v1))) * (unsigned char)(((unsigned long)(127) << ((a2) & 31)))))));
    a2 &= (unsigned long)(0x7fffffffUL);
    a0 = (long)((unsigned long)a0 ^ (unsigned long)(((unsigned char)(((unsigned char)(127) * (unsigned char)(0))) | (unsigned char)(((unsigned long)(4660) ^ (unsigned long)(t_s8[(4660) & 3]))))));
    return (signed char)(128);
}

static short f7(short a0, unsigned long a1, long a2)
{
    unsigned long v0 = (unsigned long)127;
    long v1 = (long)3;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        a2 = (long)(((signed char)(((short)(((unsigned char)(g_u32[2]) / ((unsigned char)(g_u16[3]) | 1))) >> ((((unsigned long)(t_s8[(((short)(0) >> ((0) & 15))) & 3]) >> ((g_u8[3]) & 31))) & 15))) >> ((v1) & 7)));
        a2 = (long)((unsigned long)a2 ^ (unsigned long)(((unsigned short)(((2) || (g_s32[1]))) < (unsigned short)(256))));
    }
    a1 = (unsigned long)(f0(((unsigned char)(a0) % ((unsigned char)(((unsigned short)(g_s8[3]) == (unsigned char)(v1))) | 1)), ((g_s32[0]) ? (a2) : (((unsigned long)(g_u16[0]) - (unsigned long)(a0)))), (-(unsigned long)(((unsigned short)(t_u16[(((unsigned short)(g_u8[0]) << ((t_u16[(((unsigned short)(32767) != (unsigned long)(v0))) & 3]) & 15))) & 3]) & (unsigned short)(g_s16[1]))))));
    return (short)(a2);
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
    for (j = 0; j < 1; j++) {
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
        fz_res[j * 8 + 0] = (unsigned long)f0((short)fz_in[j][0], (long)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte(); if (j == 0) break;
        fz_res[j * 8 + 1] = (unsigned long)f1((short)fz_in[j][3], (short)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (signed char)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((long)fz_in[j][9], (unsigned short)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (short)fz_in[j][13], (unsigned long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned char)fz_in[j][15], (short)fz_in[j][16], (signed char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((long)fz_in[j][18], (unsigned short)fz_in[j][19], (unsigned long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((short)fz_in[j][21], (unsigned long)fz_in[j][22], (long)fz_in[j][23]);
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

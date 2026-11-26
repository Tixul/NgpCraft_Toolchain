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
    {0x9c6dUL, 0x7fffc583UL, 0x927dUL, 0x8980UL, 0x8bf8UL, 0xc42bUL, 0x6586UL, 0x81f9UL, 0x7d6fUL, 0x1fb25UL, 0x1699UL, 0xae89UL, 0xffff50a8UL, 0x89cbUL, 0x1ecaUL, 0xd354UL, 0x1eb5UL, 0xdeade702UL, 0x450fUL, 0xed4UL, 0x8ae0UL, 0xdeadf13eUL, 0x1c89UL, 0x3c02UL},
    {0xa448UL, 0xd3feUL, 0x12d6eUL, 0x845bUL, 0x19fbdUL, 0xf76bUL, 0x45b1UL, 0x187f4UL, 0xb2ecUL, 0xbc2UL, 0x4630UL, 0xfdc8UL, 0x7bd6UL, 0xb2c8UL, 0x5eaaUL, 0x177a8UL, 0x3dc7UL, 0x14209UL, 0x36aaUL, 0xdead051dUL, 0x1128UL, 0xad43UL, 0xf7b8UL, 0x1d976UL},
    {0x94b4UL, 0x1973aUL, 0x31f2UL, 0x5ea5UL, 0x5af7UL, 0x6773UL, 0x2bd9UL, 0xffff6046UL, 0xa99bUL, 0x6b77UL, 0x8925UL, 0xdeadec07UL, 0xb49fUL, 0x799eUL, 0x9e9cUL, 0x7fffff17UL, 0xdead58ffUL, 0xacf6UL, 0xea9dUL, 0xf0e7UL, 0x1a6bbUL, 0xa326UL, 0x4148UL, 0x7546UL},
    {0x825eUL, 0xa167UL, 0x29b6UL, 0x800009c4UL, 0x1ec04UL, 0xc703UL, 0x1554UL, 0x7fff4405UL, 0xdd53UL, 0x7186UL, 0x87efUL, 0x4b9UL, 0xdead63fdUL, 0x7b68UL, 0xf959UL, 0x7410UL, 0xffff5167UL, 0x7fff29c6UL, 0xb499UL, 0x13441UL, 0x588bUL, 0xdcdcUL, 0x9ed0UL, 0x516fUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xc7398cadUL, 0xedfcde78UL, 0x32afc5f5UL, 0xae61d13eUL, 0xb7759363UL, 0x1c4200cbUL, 0x871919d1UL, 0x3b2576ceUL, 0xb7277527UL, 0x3879e5d3UL, 0x9163a397UL, 0x760d880UL, 0x818cff8eUL, 0x28b95c3bUL, 0x732db41aUL, 0x98496d55UL, 0xac1dfcaaUL, 0x1c42a40dUL, 0xf825e16bUL, 0x284d384bUL, 0xb3a456ceUL, 0xbae9a3d3UL, 0xa3d27d6eUL, 0xe83f70a0UL, 0xcc22b59bUL, 0xbe593d5eUL, 0x48c34b2bUL, 0x7965f4d9UL, 0x25f6056eUL, 0x51d27c74UL, 0x18c70962UL, 0xa11f525aUL, 0x473c0be4UL, 0x31944b85UL, 0xcf3b2553UL, 0x6677cf97UL, 0x3cf1a16bUL, 0x8236c17cUL, 0x4006d423UL, 0xb1126c96UL, 0xf75ca00eUL, 0xe8a7e710UL, 0x1701a280UL, 0x4fba6d7fUL, 0xaa0bbedcUL, 0x2333435aUL, 0x36d6629dUL, 0xc0450963UL},
    {0xeffd1081UL, 0xa1261375UL, 0x2df27d64UL, 0xfea7269UL, 0x31f47eb4UL, 0xf6f68395UL, 0x38b5f1f2UL, 0x4bb3d4c3UL, 0xeba647e0UL, 0x14ebb86fUL, 0xaf4e141UL, 0xdec4a57dUL, 0x8f126110UL, 0x933e957UL, 0x23086a34UL, 0xe460d5aeUL, 0x7c0d63bfUL, 0x1ea22eb9UL, 0x2ac5f7b3UL, 0xef5e6ac2UL, 0xb4443f69UL, 0x21d6d969UL, 0xa56ea449UL, 0x2d811447UL, 0x5c92a9cUL, 0xe99843caUL, 0x5e01f6bfUL, 0xd0c300a4UL, 0xb87416f8UL, 0x12fbcef7UL, 0x989c47cbUL, 0x7721cbdbUL, 0xf30dfc5bUL, 0x7ebcf971UL, 0xbc44aba2UL, 0xb66f4e13UL, 0xe6c272f9UL, 0x7bd3ea28UL, 0xd1a02329UL, 0x8f146f1dUL, 0x90c39ff6UL, 0x57e57036UL, 0xa40a7aa1UL, 0x3b4ed618UL, 0xdb25dce6UL, 0x568bbcabUL, 0x658639a9UL, 0x3d456eb1UL},
    {0x2b95e4cfUL, 0x2f77d485UL, 0xa2d55074UL, 0xe6f4807dUL, 0x6502d10UL, 0x3af69ed8UL, 0x24a466f0UL, 0x2a785020UL, 0x365d8b47UL, 0x49c9effbUL, 0xd5f3d7f9UL, 0xa6bd5073UL, 0xb2ce56deUL, 0x3be6f663UL, 0x997f7121UL, 0x2a545a76UL, 0x445d618UL, 0xf504a304UL, 0xd9412abbUL, 0xfa6b29d3UL, 0xe442f96dUL, 0x984ced07UL, 0xa95dcd9aUL, 0x7f476c0dUL, 0xb09a4840UL, 0x8e71adbUL, 0x6050dc38UL, 0xf397dd49UL, 0x508ce581UL, 0xf6b04fb7UL, 0xa636d209UL, 0xb24391UL, 0x169f1d9UL, 0x6b2c9e66UL, 0x1003a515UL, 0xc7190c4dUL, 0x1c4cef09UL, 0xba5eb98cUL, 0xdd8c0217UL, 0x8174cba0UL, 0x3bce5fbeUL, 0xbb3a9c22UL, 0xc7aee529UL, 0x7ee34e1fUL, 0x259d677cUL, 0xe43a96c7UL, 0x763d88dfUL, 0x25a9c58fUL},
    {0x564b874UL, 0xb1d4c3b5UL, 0xcadac771UL, 0x2b6905d4UL, 0xf90c9b1eUL, 0xf57f1d63UL, 0x7d73b2c6UL, 0xd65da8a4UL, 0x1ab38823UL, 0x6d92b145UL, 0xa3a602e3UL, 0xff547335UL, 0xf3cf8b78UL, 0x82b1c2aaUL, 0xf0a8143cUL, 0xd6ef5ad2UL, 0x407b0678UL, 0x8e155745UL, 0x8d9e410bUL, 0x3a830dabUL, 0x84d15cc3UL, 0x9af54b07UL, 0x69a8e8f8UL, 0xed11b83aUL, 0xded68616UL, 0xf57dd5dfUL, 0x72d49e59UL, 0xc8569ec5UL, 0xe1b1dfb0UL, 0x850e4920UL, 0xdcbb3682UL, 0xb2bd377eUL, 0x659a646dUL, 0x16049491UL, 0x86260a64UL, 0xe9d0829bUL, 0xa3b27ea7UL, 0x6a578698UL, 0x4bf2e2b3UL, 0xa96913d4UL, 0xcb4a8c1bUL, 0xe25739fdUL, 0x593586a7UL, 0xd8a194c6UL, 0x3bf5e9e6UL, 0x23fb4439UL, 0x3057aa88UL, 0x7778e8fUL},
};

static long f0(unsigned char a0, long a1, unsigned long a2);
static unsigned short f1(short a0, unsigned long a1, signed char a2);
static short f2(signed char a0, unsigned char a1, unsigned char a2);
static short f3(short a0, signed char a1, unsigned short a2);
static unsigned char f4(unsigned long a0, long a1, long a2);
static short f5(signed char a0, unsigned char a1, unsigned short a2);
static unsigned short f6(unsigned short a0, long a1, short a2);
static long f7(signed char a0, short a1, signed char a2);

static long f0(unsigned char a0, long a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)255;
    unsigned char i1, i2, i3, i4;
    t_u32[(((unsigned short)(g_u8[3]) | (unsigned short)(v0))) & 3] = (unsigned long)(((unsigned short)(((long)(((long)(t_u8[(((unsigned short)(a2) & (unsigned short)(g_s8[1]))) & 3]) >> ((t_u8[(((g_s8[2]) ? (t_u16[(((unsigned short)(t_s32[((*p_u32)) & 3]) * (unsigned short)(a1))) & 3]) : (4660))) & 3]) & 31))) >> ((((signed char)(g_u32[2]) >> ((g_s16[2]) & 7))) & 31)))));
    for (i1 = 0; i1 < 5; i1++) {
        for (i2 = 0; i2 < 3; i2++) {
            t_u16[(((0xffffU) ? (v0) : (t_s16[(((unsigned char)(3))) & 3]))) & 3] = (unsigned short)((!(unsigned long)(((long)(t_u8[(0xdeadbeefUL) & 3])))));
            t_s8[((*p_u8)) & 3] = (signed char)(g_u16[1]);
            g_u32[0] = (unsigned long)(((long)(((unsigned char)(((signed char)(256))))) < (unsigned long)(((signed char)(((unsigned short)(a2) << ((a0) & 15))) != (unsigned char)(((unsigned char)((*p_u32)) * (unsigned char)(a0)))))));
        }
        (*p_u16) = (unsigned short)(g_u32[2]);
        if (0x8000U) {
            a1 = (long)(((((short)(((unsigned short)(t_u16[(g_s32[2]) & 3]) * (unsigned short)(g_s32[2]))) >> ((((unsigned short)(g_u8[3]) < (unsigned short)(255))) & 15))) ? (((unsigned long)(((unsigned short)(t_u16[(((unsigned short)(1) % ((unsigned short)(127) | 1))) & 3]) ^ (unsigned short)(t_s32[(((unsigned long)(t_s32[(((g_s8[0]) ? (g_u32[2]) : (t_u32[(((0x8000U) ? (t_u8[(127) & 3]) : (t_u32[(((unsigned short)(g_u16[3]) % ((unsigned short)(v0) | 1))) & 3]))) & 3]))) & 3]) | (unsigned long)((*p_u16)))) & 3]))) > (unsigned short)(t_s32[(a2) & 3]))) : (((a2) ? (((unsigned char)(t_u16[(a1) & 3]) >> ((a0) & 7))) : (((long)(t_s16[(((unsigned char)(1) * (unsigned char)(0))) & 3]) >> ((t_u8[(0xdeadbeefUL) & 3]) & 31)))))));
            (*p_u32) = (unsigned long)(v0);
        } else {
            t_u8[(((unsigned char)(1) / ((unsigned char)(a1) | 1))) & 3] = (unsigned char)(((unsigned short)(((v0) || (((unsigned long)((*p_u32)) & (unsigned long)(1))))) / ((unsigned short)(((unsigned long)(a2) & (unsigned long)(((unsigned char)(a1) ^ (unsigned char)(a1))))) | 1)));
            t_s32[(((t_s16[(((unsigned short)(g_s8[3]) << ((a0) & 15))) & 3]) ? (255) : (t_s32[(((unsigned long)(a2) + (unsigned long)(1))) & 3]))) & 3] = (long)(((short)(t_s32[(((unsigned char)(g_u8[2]) - (unsigned char)(255))) & 3])));
        }
    }
    (*p_u8) ^= (unsigned char)(g_u16[2]);
    a2 += (unsigned long)(((unsigned short)(((unsigned char)(a2) % ((unsigned char)(4660) | 1)))));
    return (long)(a2);
}

static unsigned short f1(short a0, unsigned long a1, signed char a2)
{
    unsigned short v0 = (unsigned short)7;
    unsigned char i1, i2, i3, i4;
    p_u16 = &t_u16[(g_u8[1]) & 3];
    t_u16[(((t_s16[(((signed char)(g_u8[0]))) & 3]) ? (0x80000000UL) : (7))) & 3] = (unsigned short)((!(unsigned char)(((long)(v0) >> ((((unsigned char)(2) != (short)(256))) & 31)))));
    t_u8[(((0x7fffffffUL) || ((*p_u8)))) & 3] = (unsigned char)(((unsigned char)(((unsigned short)((*p_u16)) + (unsigned short)(t_s16[(g_u32[1]) & 3]))) << ((f0(((unsigned short)((*p_u8)) << ((t_s32[(((unsigned long)((*p_u8)) ^ (unsigned long)(3))) & 3]) & 15)), t_s16[(g_s16[3]) & 3], ((unsigned char)(a2) & (unsigned char)(g_u16[3])))) & 7)));
    a0 = (short)((unsigned short)a0 ^ (unsigned short)(((unsigned char)(5) / ((unsigned char)(((unsigned char)(3))) | 1))));
    g_s32[3] = (long)(g_s32[0]);
    return (unsigned short)(((unsigned short)(0x10000UL) * (unsigned short)(((long)(((unsigned short)(256) & (unsigned short)(v0))) >> ((((unsigned long)(t_u8[(((unsigned short)(0x7fffffffUL) & (unsigned short)(a0))) & 3]) ^ (unsigned long)(g_s32[0]))) & 31)))));
}

static short f2(signed char a0, unsigned char a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)3;
    unsigned char i1, i2, i3, i4;
    t_s32[(((t_u32[(((unsigned char)((*p_u16)) ^ (unsigned char)(127))) & 3]) ? (a1) : (a1))) & 3] = (long)(g_s32[1]);
    g_s32[3] = (long)(((unsigned short)(((unsigned short)(((unsigned short)(v0) >= (signed char)(127))) / ((unsigned short)(((signed char)(g_u32[2]))) | 1))) >> ((((unsigned char)(((unsigned short)(g_s32[1]) | (unsigned short)(5))) * (unsigned char)(7))) & 15)));
    (*p_u16) += (unsigned short)(((unsigned short)(((unsigned char)((*p_u16)) * (unsigned char)(127))) % ((unsigned short)(g_u8[2]) | 1)));
    (*p_u16) = (unsigned short)((!(unsigned char)(((long)(((short)(a2))) > (unsigned long)(((long)(0xffffU)))))));
    return (short)(((short)(f0(((unsigned long)(255) & (unsigned long)(a2)), ((unsigned char)(t_u32[(((t_u16[(((short)(t_u16[(((0xffffffffUL) ? (g_u8[0]) : ((*p_u8)))) & 3]))) & 3]) || ((*p_u8)))) & 3]) >= (unsigned char)(t_u8[(a1) & 3])), (((*p_u8)) ? (a2) : (a2)))) >> ((f1(((unsigned long)(0xdeadbeefUL) << ((1) & 31)), ((unsigned short)(t_u8[(((t_u16[(((unsigned long)(v0) >= (long)((*p_u8)))) & 3]) ? (a2) : ((*p_u8)))) & 3]) + (unsigned short)(g_u16[1])), t_u8[(((unsigned char)(1) % ((unsigned char)(g_u8[1]) | 1))) & 3])) & 15)));
}

static short f3(short a0, signed char a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)1;
    unsigned char v1 = (unsigned char)0x7fffffffUL;
    unsigned long v2 = (unsigned long)2;
    unsigned long v3 = (unsigned long)3;
    unsigned char i1, i2, i3, i4;
    v3 = (unsigned long)(t_u32[(3) & 3]);
    return (short)(((v1) ? (v2) : ((*p_u8))));
}

static unsigned char f4(unsigned long a0, long a1, long a2)
{
    short v0 = (short)32767;
    long v1 = (long)255;
    unsigned char i1, i2, i3, i4;
    p_u16 = &t_u16[(((signed char)(t_u32[(((unsigned short)(t_s16[(t_s32[(((short)((*p_u8)) >> ((a2) & 15))) & 3]) & 3]))) & 3]) >> ((0x7fffffffUL) & 7))) & 3];
    t_u32[(((long)(0xdeadbeefUL))) & 3] = (unsigned long)(((unsigned char)(((unsigned char)(((unsigned short)(t_s16[(7) & 3]) & (unsigned short)((*p_u32)))) * (unsigned char)(((a0) && (g_u16[2]))))) >> ((((signed char)((*p_u32)) > (signed char)((*p_u8)))) & 7)));
    g_u32[3] = (unsigned long)(a2);
    p_u16 = &t_u16[(((long)(t_u8[(0x8000U) & 3]))) & 3];
    if (((signed char)((!(unsigned short)(t_s8[(32767) & 3]))) < (signed char)(((unsigned short)(0) - (unsigned short)(g_s32[0]))))) {
        g_u8[3] = (unsigned char)(g_u8[2]);
        g_s8[2] = (signed char)(((unsigned char)(((signed char)(((unsigned char)(0x10000UL) | (unsigned char)(0))) != (unsigned long)(((long)(g_s8[3]) >> ((a2) & 31)))))));
    } else {
        for (i2 = 0; i2 < 2; i2++) {
            t_u16[(((short)(0xffffffffUL))) & 3] = (unsigned short)((-(unsigned short)(((unsigned char)(f0(t_u32[(((short)(a0) <= (unsigned long)(g_u32[0]))) & 3], 0x10000UL, 127))))));
            g_u32[2] = (unsigned long)(((unsigned short)(((unsigned char)(((long)(7) != (signed char)(t_u16[(((signed char)(t_s32[(((unsigned char)(a0) & (unsigned char)(t_s8[(((unsigned char)(t_s8[(t_u8[((*p_u32)) & 3]) & 3]) >> ((0xffffU) & 7))) & 3]))) & 3]) <= (unsigned char)(g_u32[3]))) & 3]))) != (unsigned long)(f2(v0, g_s8[1], v0)))) / ((unsigned short)(((unsigned char)(a0) * (unsigned char)(((unsigned char)(a0) * (unsigned char)(t_u8[(f3(t_u16[(((g_s16[1]) && (t_u32[(((a2) ? (t_s32[(((unsigned char)(v1) % ((unsigned char)(v1) | 1))) & 3]) : (0xdeadbeefUL))) & 3]))) & 3], t_s32[(5) & 3], (*p_u32))) & 3]))))) | 1)));
        }
    }
    g_u8[1] += (unsigned char)(f1(((unsigned short)(g_u32[1]) * (unsigned short)(0xffffU)), ((unsigned long)(0x10000UL)), ((long)(g_u16[0]) >= (signed char)(a0))));
    p_u16 = &t_u16[(((unsigned char)(v0) | (unsigned char)(g_u16[2]))) & 3];
    return (unsigned char)(((((unsigned char)(a2) ^ (unsigned char)(((v1) && (a0))))) ? (2) : (v1)));
}

static short f5(signed char a0, unsigned char a1, unsigned short a2)
{
    short v0 = (short)3;
    unsigned long v1 = (unsigned long)0xffffffffUL;
    unsigned char v2 = (unsigned char)0x8000U;
    unsigned char i1, i2, i3, i4;
    if (((unsigned short)(((t_u32[(((unsigned short)(3) + (unsigned short)(a2))) & 3]) && (g_u32[0]))))) {
        t_s32[(((signed char)(g_u8[0]) >> ((g_s8[3]) & 7))) & 3] = (long)((unsigned long)t_s32[(((signed char)(g_u8[0]) >> ((g_s8[3]) & 7))) & 3] + (unsigned long)(((unsigned long)(((short)(a0) >> ((a0) & 15))) ^ (unsigned long)(a0))));
        g_s16[2] = (short)(0xdeadbeefUL);
    } else {
        for (i2 = 0; i2 < 1; i2++) {
            a2 = (unsigned short)(1);
        }
    }
    if (((unsigned long)(((unsigned short)(0) * (unsigned short)(v1))) >> ((((unsigned char)(a0) < (unsigned long)(t_s8[(((unsigned short)(v0) + (unsigned short)(g_u32[1]))) & 3]))) & 31))) {
        p_u8 = &t_u8[(((t_u16[(((unsigned long)(a0) | (unsigned long)(0x10000UL))) & 3]) ? (4660) : (1))) & 3];
        if (((unsigned long)(((t_s8[(((unsigned short)(0x12345UL) - (unsigned short)(t_s8[(32767) & 3]))) & 3]) ? (g_s8[0]) : (7))) < (unsigned long)(((unsigned char)(a1) >> ((g_u16[3]) & 7))))) {
            t_s16[(((v2) ? (g_u32[3]) : ((*p_u16)))) & 3] = (short)(((unsigned short)(((signed char)(((signed char)(g_s16[2]))) >> ((((unsigned char)(t_u8[(((unsigned short)(0) | (unsigned short)(t_s32[(((short)(0xffffffffUL) <= (short)(v2))) & 3]))) & 3]) + (unsigned char)(g_s8[0]))) & 7))) << ((((short)(((unsigned short)(t_s32[(a0) & 3]) + (unsigned short)(g_u8[1]))))) & 15)));
            a1 = (unsigned char)(((short)(((unsigned long)(((unsigned char)(t_u32[(t_s8[(((unsigned char)(a2) / ((unsigned char)(5) | 1))) & 3]) & 3]) ^ (unsigned char)(t_s32[(((unsigned short)(0xffffffffUL) * (unsigned short)(a1))) & 3]))) ^ (unsigned long)(g_u8[2]))) >> ((((unsigned char)(((unsigned char)(v2))) / ((unsigned char)(32767) | 1))) & 15)));
            a1 = (unsigned char)((-(unsigned short)(((unsigned long)(7) - (unsigned long)(((0x80000000UL) ? (a1) : (1)))))));
        } else {
            g_s32[1] = (long)(((unsigned long)(t_s16[(((short)(0x7fffffffUL))) & 3])));
            g_u32[3] = (unsigned long)(((short)(v2) >> (((~(unsigned short)(t_s8[(((unsigned long)(a1) ^ (unsigned long)(g_s16[3]))) & 3]))) & 15)));
        }
    } else {
        for (i2 = 0; i2 < 1; i2++) {
            t_s32[(((unsigned long)(a1) << ((a2) & 31))) & 3] = (long)(((unsigned short)(((unsigned short)(((g_s16[3]) ? (t_s16[(((unsigned char)(v2) >= (unsigned short)(t_u8[(a1) & 3]))) & 3]) : (g_u32[3]))) + (unsigned short)(((short)(g_u8[1]))))) | (unsigned short)(((unsigned char)(((unsigned short)(a1) != (signed char)(a1))) - (unsigned char)(((short)(t_s8[(((unsigned long)(32767) > (unsigned short)(1))) & 3]) != (short)(t_s8[(v2) & 3])))))));
            (*p_u32) = (unsigned long)(((unsigned long)(((f3(0, (*p_u32), t_s8[(t_s32[(4660) & 3]) & 3])) || (t_s8[((!(unsigned short)(v2))) & 3]))) >> ((7) & 31)));
        }
    }
    (*p_u8) = (unsigned char)(((unsigned short)(((unsigned short)(((signed char)(t_s8[(((unsigned long)(0x10000UL) == (short)(v0))) & 3]))) < (unsigned char)(((unsigned char)(a1) / ((unsigned char)(g_s16[2]) | 1))))) - (unsigned short)(((long)(g_s8[2]) >= (short)(127)))));
    v0 = (short)((((*p_u16)) ? (((unsigned short)(g_s16[3]))) : (((unsigned char)(((long)(t_s8[(((unsigned char)(t_u32[(((unsigned short)(255) >> ((128) & 15))) & 3]) % ((unsigned char)(g_u32[1]) | 1))) & 3]) == (signed char)(128)))))));
    return (short)(((unsigned long)(((signed char)(((unsigned short)(5) / ((unsigned short)((*p_u8)) | 1))) >> ((((signed char)(g_s16[2]))) & 7))) - (unsigned long)(a0)));
}

static unsigned short f6(unsigned short a0, long a1, short a2)
{
    unsigned short v0 = (unsigned short)0x10000UL;
    unsigned short v1 = (unsigned short)32767;
    unsigned char i1, i2, i3, i4;
    if (((unsigned char)(((unsigned short)(2) - (unsigned short)(0xdeadbeefUL))) ^ (unsigned char)(v1))) {
        if (g_u16[0]) {
            (*p_u8) = (unsigned char)(((((((short)(v1))) && (((unsigned long)(t_s16[(((signed char)(g_s32[2]) >> ((1) & 7))) & 3]) > (unsigned char)(a2))))) ? (((unsigned long)(((unsigned short)(t_u32[(((long)(1) >= (unsigned short)(a0))) & 3]) & (unsigned short)((*p_u8)))) & (unsigned long)(((unsigned short)((*p_u32)) * (unsigned short)(t_s16[(f3(t_s8[(v1) & 3], 255, g_u16[2])) & 3]))))) : (((short)(((unsigned char)(t_s32[(((signed char)(g_s16[1]))) & 3]) >> ((a2) & 7)))))));
        } else {
            g_s32[2] = (long)(4660);
            g_u8[0] = (unsigned char)(f5((!(unsigned long)(0)), (*p_u8), ((long)(((unsigned long)(t_u32[(((0xffffffffUL) || (g_u8[0]))) & 3]) >> ((0x7fffffffUL) & 31))) >> ((a0) & 31))));
        }
    } else {
        v0 = (unsigned short)((!(unsigned long)(((unsigned char)(((unsigned char)(5) * (unsigned char)(0x7fffffffUL))) >> ((((signed char)(t_s16[(((unsigned char)(t_s16[(((signed char)(a0) >> ((g_u8[2]) & 7))) & 3]) << ((a0) & 7))) & 3]) <= (unsigned short)(g_u8[2]))) & 7)))));
        a2 = (short)(((unsigned char)(((signed char)((*p_u32))))));
    }
    g_s16[0] = (short)(((((unsigned char)(a0) << ((((unsigned long)(7))) & 7))) && (g_u16[0])));
    p_u8 = &t_u8[((*p_u8)) & 3];
    a2 = (short)((~(unsigned short)(t_u8[(v0) & 3])));
    if (((unsigned short)((-(unsigned short)(v0))) | (unsigned short)(((unsigned char)(t_s16[(((unsigned short)((*p_u8)) >> ((t_u32[(f0(1, t_u8[(((unsigned long)(255))) & 3], t_u16[(((unsigned char)(v0) / ((unsigned char)(g_u8[1]) | 1))) & 3])) & 3]) & 15))) & 3]) ^ (unsigned char)(4660))))) {
        p_u32 = &t_u32[(((unsigned char)(v1) < (short)(7))) & 3];
        t_u32[(((unsigned char)(t_u32[(((unsigned short)(a2) % ((unsigned short)(7) | 1))) & 3]) << ((32767) & 7))) & 3] = (unsigned long)(v1);
        (void)f0(((unsigned long)(32767) & (unsigned long)(a1)), ((unsigned short)(g_s16[0])), (*p_u8));
    } else {
        g_u32[2] |= (unsigned long)(a0);
    }
    return (unsigned short)(((short)(((long)(((long)(0))) >> ((((short)(g_s32[0]))) & 31))) >> ((((unsigned short)(a2) * (unsigned short)(256))) & 15)));
}

static long f7(signed char a0, short a1, signed char a2)
{
    short v0 = (short)1;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = (unsigned long)(((unsigned long)(a0) << ((((g_u16[3]) || (f4(v0, a2, v0)))) & 31)));
    for (i1 = 0; i1 < 1; i1++) {
        p_u16 = &t_u16[(((127) ? (t_u16[(t_s32[(((unsigned long)(g_u16[2]))) & 3]) & 3]) : (a2))) & 3];
        for (i2 = 0; i2 < 2; i2++) {
            t_s32[(((signed char)(2) >> ((a2) & 7))) & 3] = (long)((-(unsigned long)(((unsigned char)((*p_u32)) | (unsigned char)(((unsigned short)(g_s32[0]) % ((unsigned short)((*p_u8)) | 1)))))));
            t_s16[(t_u16[(((g_s16[1]) ? (0x8000U) : (255))) & 3]) & 3] = (short)(((unsigned char)(((unsigned char)(((unsigned char)(5) | (unsigned char)(g_u8[3]))) * (unsigned char)(((unsigned short)(t_u32[(((long)(0x8000U))) & 3])))))));
            (*p_u16) = (unsigned short)(((unsigned short)(a1) % ((unsigned short)(t_u16[(g_u32[2]) & 3]) | 1)));
        }
        g_u16[1] = (unsigned short)(((unsigned char)(((signed char)(((unsigned short)(a1) & (unsigned short)(g_u16[2]))) == (unsigned long)(((long)(t_s16[(0x80000000UL) & 3]) >> ((t_s32[(f2((*p_u32), (*p_u8), a2)) & 3]) & 31))))) ^ (unsigned char)(((unsigned short)(((g_s32[2]) || (a1))) + (unsigned short)(((unsigned short)(g_s32[0]) < (unsigned long)(a2)))))));
    }
    return (long)(((unsigned long)(t_s8[(((short)(a1))) & 3]) != (short)(((unsigned char)((!(unsigned long)(g_u16[0]))) >> ((((unsigned short)(255) + (unsigned short)(4660))) & 7)))));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (long)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((short)fz_in[j][3], (unsigned long)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (unsigned char)fz_in[j][7], (unsigned char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (signed char)fz_in[j][10], (unsigned short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (long)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (unsigned char)fz_in[j][16], (unsigned short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (long)fz_in[j][19], (short)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((signed char)fz_in[j][21], (short)fz_in[j][22], (signed char)fz_in[j][23]);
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

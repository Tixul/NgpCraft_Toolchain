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
    {0x7fff368aUL, 0x1fd4aUL, 0xa3e4UL, 0x9548UL, 0x2947UL, 0x7ef6UL, 0x1842UL, 0xf91fUL, 0x8000dbfaUL, 0x12c0aUL, 0xa5d9UL, 0x5f33UL, 0x3537UL, 0xe9dfUL, 0x1165UL, 0xe2a7UL, 0xbb8fUL, 0x8641UL, 0x109a6UL, 0xafe2UL, 0xdeadf841UL, 0xde52UL, 0x80005d7fUL, 0x116a9UL},
    {0x307bUL, 0x6cfaUL, 0x373dUL, 0x482UL, 0x7fffaa17UL, 0x8000871cUL, 0x195feUL, 0x87d5UL, 0x80001334UL, 0x8e48UL, 0x85f7UL, 0x77c7UL, 0xdeada1c2UL, 0xe40UL, 0xcd1UL, 0x119UL, 0x7fff0e83UL, 0xcfbeUL, 0x8571UL, 0x884bUL, 0x7ee5UL, 0x8000ce4fUL, 0x3b96UL, 0x412eUL},
    {0x8a59UL, 0x1975cUL, 0xd108UL, 0x1e23UL, 0x3d5bUL, 0xdcceUL, 0x8f3UL, 0x4894UL, 0x16c91UL, 0xad34UL, 0xe424UL, 0xdacUL, 0xdead7d28UL, 0x8000e94bUL, 0xf860UL, 0x5b1eUL, 0x9b6bUL, 0x13bcfUL, 0x8000384aUL, 0x7267UL, 0x6d1cUL, 0x4712UL, 0x2e17UL, 0x9e9eUL},
    {0x134fcUL, 0x8216UL, 0xdeadd4cbUL, 0x3350UL, 0xfe0fUL, 0x5040UL, 0x8710UL, 0x360aUL, 0xffffdf90UL, 0x2464UL, 0x388UL, 0x149f0UL, 0x5070UL, 0x14141UL, 0x7c44UL, 0x41abUL, 0xdeadbd60UL, 0xece1UL, 0x1906aUL, 0x3635UL, 0x14014UL, 0x764cUL, 0xeefUL, 0x208dUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xbc9bcc05UL, 0xe907474fUL, 0x9025536cUL, 0x887de16bUL, 0x47244773UL, 0x56a17e44UL, 0xecfe691bUL, 0xb579bb96UL, 0x5bad90a2UL, 0x56b78fe8UL, 0xf711190fUL, 0x728a6342UL, 0xaa33f0a1UL, 0x6e5b8fb4UL, 0x599ae479UL, 0x10a69d31UL, 0x3123fbd8UL, 0x1035ef66UL, 0x3dcdabe6UL, 0xb77c1c9cUL, 0x1c533b4fUL, 0xe1911b36UL, 0x87dd3148UL, 0x423c7bc7UL, 0x6e5f86d4UL, 0xee3f98beUL, 0x4f138b2aUL, 0xecf67752UL, 0x4d4141b8UL, 0xb9b51d3cUL, 0xe5a5cbe5UL, 0xf426e5f8UL, 0xcabafd3fUL, 0xd161180aUL, 0x7c56f5e3UL, 0x882f917UL, 0x3eeeec77UL, 0xd8d45d93UL, 0xebac23f2UL, 0xb7b4996UL, 0xe36c06a0UL, 0xdad6e721UL, 0x7692118dUL, 0x9706116cUL, 0xa450fe1dUL, 0x54e46d1bUL, 0xac5279d3UL, 0x174db37fUL},
    {0x42a400f4UL, 0xa35e0bb5UL, 0x79f28c71UL, 0x7a248c46UL, 0xcf49d406UL, 0xbdefb43aUL, 0xf7172175UL, 0xa3ff3dfUL, 0x215d9999UL, 0xee8bf4e5UL, 0x1a25551eUL, 0xb3edca30UL, 0xd4e10c65UL, 0xebedb9ccUL, 0xc2c13276UL, 0xdcad92afUL, 0x427ca3eaUL, 0x73d5a1fbUL, 0x1dc19a1bUL, 0x7fb51bf1UL, 0x3e6c5180UL, 0xa4f7cdd3UL, 0x151b1cd9UL, 0x9f843e6fUL, 0x2ad18815UL, 0xd33c0045UL, 0x91660a38UL, 0x2da8c03cUL, 0x29e63000UL, 0x6dc8ab30UL, 0x4e8b8da5UL, 0x5cd84d14UL, 0x121161aaUL, 0xf399ffbeUL, 0x2e18ea16UL, 0xd28c517fUL, 0xe0028decUL, 0x70c1868bUL, 0xbc40f986UL, 0x66132b74UL, 0xcc375818UL, 0x18aae5d3UL, 0xbf259b67UL, 0xb9ce799fUL, 0xfce90f34UL, 0xeb18d07aUL, 0x9cd9defeUL, 0x5b30a01aUL},
    {0x5c0b619eUL, 0x56c268b1UL, 0xf525160cUL, 0x8e0e3938UL, 0xb433451fUL, 0x8a5382a5UL, 0x21b0368aUL, 0x9d51f456UL, 0x71aa0c2bUL, 0x9cdbe067UL, 0x11df5c46UL, 0x9b1adff9UL, 0x9f4a2a5eUL, 0xcf73d329UL, 0x530b5e45UL, 0xaee71286UL, 0x662a50cfUL, 0x83cde665UL, 0xdd24ae1UL, 0x8ec2b6bdUL, 0xda01a184UL, 0x99c1dac5UL, 0xc27fb1d4UL, 0xcb225df4UL, 0x315daeb5UL, 0xeba7f960UL, 0xbe41d5b7UL, 0x729871b3UL, 0x37a85f53UL, 0x674a737aUL, 0x227e8c5bUL, 0x3fae814fUL, 0x29db1e36UL, 0x3b900e79UL, 0x6672a6e2UL, 0xf54bac17UL, 0x85f31376UL, 0xed2d080fUL, 0xe762153aUL, 0x43d6a386UL, 0xf7cc7f5fUL, 0xdeb77f96UL, 0xcff78fb0UL, 0x829b98e7UL, 0xb2e17b65UL, 0xed6dc7ecUL, 0x917e29c5UL, 0x416a64e5UL},
    {0x2ca822deUL, 0xdf9aa50bUL, 0xaf612d41UL, 0x9fd458e8UL, 0xc6113fccUL, 0x5c7b027UL, 0x8bdbbfe7UL, 0x2fb3aa54UL, 0x953af799UL, 0x736311d2UL, 0x35479902UL, 0x7afe79afUL, 0xe8539cd5UL, 0xbb766b96UL, 0x22a00206UL, 0x5d568045UL, 0x4127762cUL, 0xc990a5c3UL, 0x19cfc8f0UL, 0x441cb9a5UL, 0x5ab7272aUL, 0x4c72bb4eUL, 0xdb45de8eUL, 0xe86080cfUL, 0xdd6edd35UL, 0x5678ae8UL, 0x9146a90eUL, 0x3666e1e9UL, 0x576a766eUL, 0x79fecd7eUL, 0x7125f088UL, 0xbf9afe9aUL, 0xdee7ed25UL, 0x5b34d5cfUL, 0x4cb0b514UL, 0xe3a1ced3UL, 0x459253d3UL, 0xf6405ee8UL, 0xd878ecdcUL, 0x34e5da1aUL, 0x8e3d8deaUL, 0x58635c84UL, 0x95a02a2UL, 0x50afef75UL, 0xa98e425fUL, 0xbdfb2000UL, 0x4011511cUL, 0xb5dbe7b0UL},
};

static signed char f0(short a0, signed char a1, unsigned long a2);
static long f1(unsigned char a0, unsigned short a1, unsigned long a2);
static unsigned char f2(unsigned short a0, unsigned short a1, long a2);
static long f3(short a0, signed char a1, unsigned short a2);
static unsigned char f4(unsigned char a0, short a1, unsigned long a2);
static signed char f5(short a0, long a1, unsigned short a2);
static long f6(unsigned long a0, signed char a1, unsigned long a2);
static unsigned char f7(long a0, unsigned long a1, unsigned long a2);

static signed char f0(short a0, signed char a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)0xdeadbeefUL;
    long v1 = (long)0x7fffffffUL;
    unsigned char v2 = (unsigned char)0x80000000UL;
    unsigned short v3 = (unsigned short)3;
    unsigned char i1, i2, i3, i4;
    if (((unsigned char)(((unsigned char)(g_s16[3]) ^ (unsigned char)((*p_u32)))))) {
        if (((unsigned long)(((short)(t_u8[((-(unsigned char)(a2))) & 3]) >> ((t_u16[(t_s16[(((unsigned short)(0x8000U) | (unsigned short)(256))) & 3]) & 3]) & 15))))) {
            t_u8[((-(unsigned short)(t_s8[(((unsigned short)(7) + (unsigned short)(1))) & 3]))) & 3] = (unsigned char)(256);
            v0 = (unsigned char)(((((((unsigned short)(0x8000U) ^ (unsigned short)(a2))) || (((unsigned long)(0x8000U) | (unsigned long)(0xdeadbeefUL))))) || (0xdeadbeefUL)));
        } else {
            g_s32[3] = (long)(((signed char)(((short)(v3) >> (((*p_u8)) & 15))) >> ((v1) & 7)));
        }
        g_u32[0] = (unsigned long)(((unsigned short)(((long)(((short)((*p_u32)) >> ((g_u32[2]) & 15))) >> ((((unsigned long)(0x80000000UL) + (unsigned long)(t_u32[(((unsigned char)(7) >> ((g_u8[3]) & 7))) & 3]))) & 31))) + (unsigned short)((*p_u16))));
        v1 = (long)((unsigned long)v1 ^ (unsigned long)(a2));
    } else {
        if (((unsigned long)(((unsigned char)(v3) >> (((*p_u16)) & 7))) << ((v1) & 31))) {
            a1 = (signed char)(((unsigned long)(t_u32[(t_s32[(((a1) && ((*p_u32)))) & 3]) & 3]) - (unsigned long)((*p_u16))));
        } else {
            g_u16[3] = (unsigned short)(((unsigned char)(((((unsigned long)((*p_u32)))) ? (((unsigned long)(0xffffffffUL) ^ (unsigned long)(a1))) : (((unsigned long)(v2))))) | (unsigned char)(((unsigned short)(((unsigned long)(256) ^ (unsigned long)(g_s16[1]))) >> ((((unsigned char)(7) % ((unsigned char)(32767) | 1))) & 15)))));
        }
    }
    if (256) {
        t_u16[(0x12345UL) & 3] = (unsigned short)(v0);
        (*p_u32) = (unsigned long)(((unsigned short)((*p_u32)) >> ((((unsigned long)(((unsigned char)((*p_u16)))))) & 15)));
        if (((unsigned long)(((unsigned char)(v2) * (unsigned char)(a2))) - (unsigned long)(((short)(v2) != (unsigned short)(g_u32[0]))))) {
            v1 = (long)((*p_u32));
            g_s32[2] = (long)(g_s16[3]);
        } else {
            t_s8[((-(unsigned short)(v2))) & 3] = (signed char)(((unsigned short)(((short)(((unsigned long)(g_s16[3]))) >> ((((short)(t_s16[(g_u16[2]) & 3]) < (long)(t_s32[(((unsigned short)(t_s32[(((unsigned short)(128))) & 3]) / ((unsigned short)(0x7fffffffUL) | 1))) & 3]))) & 15))) & (unsigned short)(((((unsigned short)(g_u32[2]) - (unsigned short)(255))) || (((short)(g_u16[2]) != (short)(t_u8[(((unsigned short)(v3) & (unsigned short)(g_s32[0]))) & 3])))))));
        }
    } else {
        g_s16[1] = (short)(((unsigned char)(((unsigned char)(((short)((*p_u16))))))));
    }
    if (((unsigned char)(a0))) {
        if (((((signed char)(g_s16[3]) < (long)(v2))) ? (((unsigned long)(255) & (unsigned long)(3))) : (0))) {
            (*p_u32) = (unsigned long)(((long)(((signed char)(((unsigned char)(5) ^ (unsigned char)((*p_u16)))))) < (unsigned long)(((signed char)(g_u8[3])))));
        } else {
            g_u8[0] = (unsigned char)(v2);
        }
        a2 = (unsigned long)(((unsigned char)(g_u8[1]) ^ (unsigned char)(((unsigned short)(t_u16[(1) & 3]) << (((((*p_u32)) ? (g_s32[0]) : (g_s8[1]))) & 15)))));
        if (t_s16[(((unsigned char)(0x8000U) << ((g_s16[3]) & 7))) & 3]) {
            a1 = (signed char)(1);
            g_s16[0] = (short)(v2);
        } else {
            a0 = (short)(v3);
            t_u8[(g_u32[1]) & 3] = (unsigned char)(((unsigned char)(((unsigned char)(((signed char)(0x80000000UL))) + (unsigned char)(g_s8[3]))) * (unsigned char)(((short)(((signed char)(0x10000UL) >> (((*p_u32)) & 7))) < (unsigned short)(((unsigned short)(a1) & (unsigned short)((*p_u32))))))));
        }
    } else {
        g_s32[2] = (long)(((((((unsigned short)(128) % ((unsigned short)(v2) | 1))) && (((t_u8[(((unsigned char)(7) * (unsigned char)(255))) & 3]) && (32767))))) ? (((long)(((0xffffffffUL) || (t_u32[((-(unsigned long)(127))) & 3]))) != (unsigned short)(((unsigned char)(a1) & (unsigned char)((*p_u32)))))) : (((short)(t_u8[(((unsigned long)(0x7fffffffUL))) & 3]) >> ((((unsigned char)(g_s32[1]) == (short)(g_s32[2]))) & 15)))));
    }
    t_u16[(((long)(32767))) & 3] = (unsigned short)(5);
    (*p_u8) -= (unsigned char)(((unsigned short)(((v3) && (t_s8[(((unsigned char)(g_u32[3]) | (unsigned char)(t_u16[(((unsigned char)(0))) & 3]))) & 3]))) > (unsigned char)(g_s32[3])));
    return (signed char)(((unsigned short)(g_s32[2])));
}

static long f1(unsigned char a0, unsigned short a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)0x12345UL;
    unsigned short v1 = (unsigned short)2;
    signed char v2 = (signed char)7;
    unsigned char i1, i2, i3, i4;
    g_u32[2] &= (unsigned long)((*p_u8));
    p_u16 = &t_u16[(t_s8[(((g_s32[3]) ? (v2) : ((*p_u8)))) & 3]) & 3];
    if (((unsigned char)(v1) ^ (unsigned char)(g_u16[2]))) {
        a1 = (unsigned short)(((unsigned short)(((unsigned short)(((unsigned long)(0xffffU) << ((g_s16[0]) & 31))) << ((((unsigned long)(v2) | (unsigned long)(t_u16[((-(unsigned short)(g_u8[1]))) & 3]))) & 15)))));
    } else {
        v2 = (signed char)(((((((unsigned char)(v0) | (unsigned char)(t_u16[(((unsigned long)(t_u8[((((*p_u32)) ? (0) : (t_u8[(3) & 3]))) & 3]) - (unsigned long)(0xdeadbeefUL))) & 3]))) ? (((unsigned short)(a0) << ((t_s8[(((signed char)(g_s8[0]))) & 3]) & 15))) : (t_u16[(((unsigned long)(t_s8[(((0) ? (0xdeadbeefUL) : (g_s16[0]))) & 3]) & (unsigned long)((*p_u8)))) & 3]))) || (((unsigned short)(v0) * (unsigned short)((-(unsigned short)(g_u32[0])))))));
        if (((short)(((unsigned long)(g_u8[2]) | (unsigned long)(128))) >> ((((unsigned long)(0x80000000UL) ^ (unsigned long)(g_u32[2]))) & 15))) {
            v0 = (unsigned char)(((unsigned long)(((((long)((*p_u16)) >> ((127) & 31))) ? (((unsigned char)(t_u16[(((signed char)(t_u32[(((unsigned long)(32767) & (unsigned long)(t_u16[(((unsigned short)(128))) & 3]))) & 3]) >= (unsigned char)(0x80000000UL))) & 3]) << (((*p_u32)) & 7))) : (0x8000U))) + (unsigned long)(v0)));
            t_u8[(((long)(v1))) & 3] = (unsigned char)(t_s8[(((unsigned long)((*p_u16)) << ((t_s32[(((unsigned char)((*p_u16)) + (unsigned char)(a0))) & 3]) & 31))) & 3]);
            g_u32[2] = (unsigned long)(g_s32[0]);
        } else {
            a0 = (unsigned char)((((!(unsigned char)(((unsigned short)(t_u16[(((unsigned char)((*p_u16)) ^ (unsigned char)(1))) & 3]) * (unsigned short)(t_s8[(v1) & 3]))))) || (((signed char)(((unsigned short)(t_u32[(4660) & 3]) + (unsigned short)(4660))) >> ((((t_s16[(t_s16[(((long)(v2) >> ((a2) & 31))) & 3]) & 3]) || (v1))) & 7)))));
            g_u8[0] = (unsigned char)(((unsigned char)(((unsigned char)(((unsigned char)(g_u16[0]))) << ((0xffffU) & 7))) | (unsigned char)(((signed char)(((long)(t_u8[(a0) & 3]) >> ((t_s8[(((unsigned long)(t_s32[(((unsigned char)(g_s32[0]) + (unsigned char)(32767))) & 3]) & (unsigned long)(a0))) & 3]) & 31)))))));
        }
    }
    return (long)(((unsigned char)(((((unsigned short)((*p_u16)) * (unsigned short)(g_u16[0]))) || ((*p_u16)))) == (unsigned char)(((unsigned char)(((unsigned char)(t_s8[(((unsigned short)(t_s32[(a2) & 3]) % ((unsigned short)(v2) | 1))) & 3]) * (unsigned char)(t_s16[(((unsigned short)(t_s16[(f0(g_s32[1], (*p_u16), 4660)) & 3]) | (unsigned short)(v1))) & 3]))) & (unsigned char)(g_u8[0])))));
}

static unsigned char f2(unsigned short a0, unsigned short a1, long a2)
{
    unsigned char v0 = (unsigned char)0x8000U;
    unsigned short v1 = (unsigned short)1;
    unsigned long v2 = (unsigned long)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    if ((!(unsigned char)(127))) {
        (*p_u32) = (unsigned long)(t_s32[(((unsigned char)((*p_u8)) >= (signed char)(g_u8[0]))) & 3]);
    } else {
        if (((signed char)(((unsigned short)(v2) * (unsigned short)(t_u16[(((long)(t_u32[(((long)(v1) > (short)(g_u32[2]))) & 3]) != (long)(a0))) & 3]))) <= (unsigned char)(((unsigned long)(t_s8[(g_s32[0]) & 3]) >> ((t_s16[(g_s8[2]) & 3]) & 31))))) {
            a0 = (unsigned short)(((unsigned short)(((unsigned char)(((unsigned short)(t_s8[(((unsigned short)(t_u16[(((long)(0x10000UL))) & 3]))) & 3]) << ((a0) & 15))) << ((v0) & 7))) - (unsigned short)(((unsigned long)((((*p_u32)) ? (g_s8[1]) : (g_s16[3]))) | (unsigned long)((!(unsigned char)((*p_u8))))))));
        } else {
            g_s32[0] = (long)(((unsigned char)(a2) ^ (unsigned char)(((unsigned long)(((unsigned long)(v1) | (unsigned long)(v1)))))));
        }
    }
    t_s8[(g_u32[2]) & 3] = (signed char)(g_s32[3]);
    return (unsigned char)(((unsigned long)(((short)(((unsigned short)(t_s8[(((v1) ? (v1) : (t_u16[(((unsigned char)(5))) & 3]))) & 3]) & (unsigned short)(a2))) < (unsigned long)(((unsigned short)(0x7fffffffUL) >> ((g_s16[0]) & 15))))) | (unsigned long)(f0(((unsigned short)(1) | (unsigned short)(v0)), 7, ((long)(v0) > (unsigned long)(v2))))));
}

static long f3(short a0, signed char a1, unsigned short a2)
{
    signed char v0 = (signed char)0xffffU;
    unsigned char i1, i2, i3, i4;
    g_s16[0] = (short)((unsigned short)g_s16[0] | (unsigned short)(((((long)(0xffffU))) ? (((unsigned char)(a0) / ((unsigned char)((*p_u16)) | 1))) : (((unsigned short)(0x12345UL) / ((unsigned short)((*p_u8)) | 1))))));
    t_s16[(((unsigned char)(g_u32[2]) & (unsigned char)(3))) & 3] = (short)(t_u32[(g_s32[1]) & 3]);
    for (i1 = 0; i1 < 3; i1++) {
        if (((long)(f0(0xffffffffUL, (*p_u16), (*p_u32))) >> ((((unsigned char)(0x12345UL) > (signed char)(a1))) & 31))) {
            a0 = (short)(((long)(g_u32[1])));
            (*p_u32) = (unsigned long)(127);
        } else {
            a2 = (unsigned short)(((((unsigned short)(((unsigned long)(a0) ^ (unsigned long)(t_u8[(((unsigned long)(g_u8[2]) >> ((v0) & 31))) & 3]))) << ((((unsigned short)(t_u32[(((unsigned char)(5) >> ((t_s8[(((unsigned char)(t_u32[(((unsigned char)(t_s8[(((unsigned long)(g_s32[2]))) & 3]) | (unsigned char)(g_s32[2]))) & 3]) | (unsigned char)(a1))) & 3]) & 7))) & 3]) - (unsigned short)(0x10000UL))) & 15))) || (a2)));
        }
        t_u16[(((short)(a0) > (short)(g_u32[3]))) & 3] = (unsigned short)(v0);
        p_u32 = &t_u32[(((g_s16[0]) || (t_s16[(f1((*p_u16), g_s32[0], a0)) & 3]))) & 3];
    }
    v0 = (signed char)(((unsigned char)(((unsigned char)(((unsigned long)(v0) + (unsigned long)(0x8000U))) * (unsigned char)(((a1) ? (g_u8[1]) : (127))))) * (unsigned char)(255)));
    g_u8[2] = (unsigned char)(v0);
    t_s16[(((unsigned char)(a1) + (unsigned char)((*p_u32)))) & 3] = (short)(t_u32[(((v0) || (g_s16[2]))) & 3]);
    return (long)(((unsigned long)(((((2) ? (g_u32[2]) : (a0))) ? (((unsigned char)(5) % ((unsigned char)(127) | 1))) : (((unsigned char)(g_s32[0]) | (unsigned char)(7))))) >> ((0xffffffffUL) & 31)));
}

static unsigned char f4(unsigned char a0, short a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)3;
    unsigned char v1 = (unsigned char)127;
    unsigned long v2 = (unsigned long)255;
    unsigned long v3 = (unsigned long)4660;
    unsigned char i1, i2, i3, i4;
    g_s16[2] = (short)((*p_u16));
    return (unsigned char)(((short)(a0)));
}

static signed char f5(short a0, long a1, unsigned short a2)
{
    signed char v0 = (signed char)256;
    unsigned char v1 = (unsigned char)0x8000U;
    long v2 = (long)2;
    unsigned char v3 = (unsigned char)255;
    unsigned char i1, i2, i3, i4;
    if ((-(unsigned short)(f1(g_u32[1], g_s32[1], 0x8000U)))) {
        v0 = (signed char)(((unsigned short)((-(unsigned short)(f1(0xffffffffUL, t_u16[(((unsigned long)(5) & (unsigned long)(v1))) & 3], 1)))) - (unsigned short)(((unsigned char)(((unsigned long)(t_u8[(v0) & 3]) + (unsigned long)(v1)))))));
    } else {
        v1 = (unsigned char)(127);
        if (((unsigned short)(t_s8[(((unsigned long)(t_u16[(g_u8[2]) & 3]) ^ (unsigned long)(v0))) & 3]) + (unsigned short)(((unsigned short)(g_s8[1]) % ((unsigned short)(g_s16[1]) | 1))))) {
            t_u8[(((unsigned short)(t_u32[(((unsigned char)(t_s8[(((unsigned short)(256) >> ((4660) & 15))) & 3]) % ((unsigned char)(g_s8[2]) | 1))) & 3]) + (unsigned short)(t_s32[(((signed char)(v2))) & 3]))) & 3] = (unsigned char)(((unsigned short)(((unsigned long)(((unsigned char)(g_s8[3]) >= (short)(g_s16[1]))) >> (((*p_u8)) & 31))) | (unsigned short)(((t_s32[((!(unsigned long)(a0))) & 3]) && (f4(t_s32[((~(unsigned short)(g_s32[2]))) & 3], a2, (*p_u8)))))));
            v2 = (long)(((unsigned char)(f2(((unsigned char)((*p_u16)) ^ (unsigned char)(v2)), ((unsigned char)(7) % ((unsigned char)(g_u8[3]) | 1)), ((unsigned short)(a2) * (unsigned short)(v0))))));
            g_s8[2] = (signed char)(((unsigned long)(((long)(f3(t_u16[(((t_s16[(((long)(g_u32[3]) >> ((g_s8[1]) & 31))) & 3]) ? (g_u8[0]) : (v2))) & 3], a2, 256)))) >> (((~(unsigned char)(a1))) & 31)));
        } else {
            v0 = (signed char)(((unsigned short)(((t_s16[((~(unsigned long)(t_u16[(255) & 3]))) & 3]) ? (t_s8[(((128) ? (g_u32[3]) : (v0))) & 3]) : (((unsigned short)(a2) & (unsigned short)(1))))) >> ((f1(v2, f0(a2, 0, t_u16[(((unsigned char)(v0) * (unsigned char)(t_u8[(((unsigned char)((*p_u8)) / ((unsigned char)(t_u32[(((unsigned short)(g_s8[3]) + (unsigned short)(255))) & 3]) | 1))) & 3]))) & 3]), ((unsigned short)(256) + (unsigned short)(0xffffffffUL)))) & 15)));
        }
    }
    a1 = (long)(((unsigned long)(((short)(0xdeadbeefUL) == (signed char)(v0)))));
    return (signed char)((*p_u8));
}

static long f6(unsigned long a0, signed char a1, unsigned long a2)
{
    unsigned short v0 = (unsigned short)255;
    unsigned char i1, i2, i3, i4;
    if (((unsigned long)(t_u16[(g_u32[3]) & 3]) & (unsigned long)(((short)(a0) >> ((g_s32[3]) & 15))))) {
        (void)f2(((unsigned short)(g_s16[1]) >= (unsigned char)(g_s8[0])), ((unsigned short)((*p_u32)) + (unsigned short)((*p_u16))), ((signed char)((*p_u32)) >> ((v0) & 7)));
        for (i2 = 0; i2 < 1; i2++) {
            (*p_u16) = (unsigned short)(((unsigned short)(((unsigned long)(((unsigned char)(t_u32[(((unsigned long)(5) > (long)(v0))) & 3]) | (unsigned char)(v0))) | (unsigned long)(((unsigned char)((*p_u32)) + (unsigned char)(0xdeadbeefUL))))) | (unsigned short)(g_s8[1])));
            v0 = (unsigned short)(1);
        }
        for (i2 = 0; i2 < 1; i2++) {
            a1 = (signed char)(((unsigned char)(((signed char)(((signed char)((*p_u16)) >= (unsigned long)(v0))))) < (signed char)(((unsigned short)(((unsigned long)(0x10000UL))) / ((unsigned short)(((unsigned short)(a2) * (unsigned short)(0x10000UL))) | 1)))));
            t_u8[(((unsigned short)(g_u32[3]) & (unsigned short)(t_s32[(((long)((*p_u8)) >> ((t_u32[(((short)((*p_u32)))) & 3]) & 31))) & 3]))) & 3] = (unsigned char)(((unsigned long)(((unsigned char)(127) * (unsigned char)(((unsigned long)(t_u8[(((signed char)(2) >> ((0x12345UL) & 7))) & 3]) + (unsigned long)((*p_u8)))))) | (unsigned long)(((unsigned short)(((long)((*p_u32)) > (signed char)(0))) * (unsigned short)(((unsigned long)(g_s32[2]) - (unsigned long)((*p_u16))))))));
            t_u32[(((unsigned long)(v0) < (long)(g_s32[2]))) & 3] = (unsigned long)(a0);
        }
    } else {
        t_s8[(((unsigned long)(g_u8[1]) > (signed char)(t_s16[((~(unsigned long)(0x7fffffffUL))) & 3]))) & 3] = (signed char)(((short)(t_s8[(((unsigned char)(t_s32[(g_s8[1]) & 3]) * (unsigned char)(t_u8[(((unsigned char)(0x12345UL) % ((unsigned char)(t_u32[(((unsigned char)(a2) * (unsigned char)(4660))) & 3]) | 1))) & 3]))) & 3]) >= (signed char)(((unsigned char)(g_s16[1])))));
    }
    p_u32 = &t_u32[(v0) & 3];
    v0 += (unsigned short)(((short)(((long)((*p_u8)))) >> ((v0) & 15)));
    for (i1 = 0; i1 < 3; i1++) {
        a1 = (signed char)(((long)(((unsigned char)(((unsigned long)(g_u8[1]) | (unsigned long)(a1))) != (short)((*p_u32))))));
        p_u16 = &t_u16[(((short)(g_u8[2]))) & 3];
    }
    (*p_u8) = (unsigned char)(((unsigned long)(((unsigned char)(((unsigned long)(g_u16[2]) - (unsigned long)(t_s8[(((unsigned char)(v0) ^ (unsigned char)(a1))) & 3]))) % ((unsigned char)(a0) | 1))) & (unsigned long)(v0)));
    t_s8[(((unsigned short)(t_u32[(((unsigned long)((*p_u8)) == (short)(0xffffU))) & 3]) * (unsigned short)(t_s8[(t_s8[(((unsigned long)(0x7fffffffUL))) & 3]) & 3]))) & 3] = (signed char)(g_s8[3]);
    v0 -= (unsigned short)(((unsigned long)(((unsigned char)((*p_u8)) / ((unsigned char)(g_u16[0]) | 1))) - (unsigned long)(f5(g_s16[0], g_u32[3], 5))));
    return (long)(((unsigned char)(((unsigned short)(f3(32767, 0x80000000UL, a1)) + (unsigned short)(((unsigned char)(g_s8[3]) + (unsigned char)(t_u32[(f1(0, 0xffffffffUL, 1)) & 3]))))) * (unsigned char)(((unsigned short)(((t_u8[(0x12345UL) & 3]) ? (g_u16[1]) : (g_s8[0]))) >> ((f5(v0, g_s16[2], 0x12345UL)) & 15)))));
}

static unsigned char f7(long a0, unsigned long a1, unsigned long a2)
{
    short v0 = (short)0x7fffffffUL;
    short v1 = (short)0xffffffffUL;
    long v2 = (long)0xffffffffUL;
    short v3 = (short)3;
    unsigned char i1, i2, i3, i4;
    a2 = (unsigned long)(f6((~(unsigned char)(((a1) || (t_u16[(3) & 3])))), ((unsigned char)(((long)(t_s32[(((unsigned short)(0xffffffffUL) >> ((v2) & 15))) & 3]) > (unsigned long)(t_u8[((*p_u8)) & 3]))) | (unsigned char)((-(unsigned long)(t_s32[((*p_u32)) & 3])))), ((unsigned long)(((unsigned long)(3) & (unsigned long)(g_s8[2]))))));
    if (((unsigned long)(((unsigned long)(0x80000000UL) == (signed char)(a1))) <= (long)(((unsigned char)(g_u16[0]) != (short)(7))))) {
        t_s32[(((a0) || (v1))) & 3] = (long)(((unsigned char)(((long)(t_u16[(t_s8[(f0(v1, (*p_u8), (*p_u8))) & 3]) & 3]))) ^ (unsigned char)(((unsigned long)(((unsigned char)(t_u8[(((long)(t_u8[(((unsigned short)(t_s32[(t_s32[(3) & 3]) & 3]) / ((unsigned short)(a1) | 1))) & 3]) >> ((t_s16[(g_u8[0]) & 3]) & 31))) & 3]) * (unsigned char)(0x7fffffffUL))) >> ((((long)(0xffffffffUL) >> ((t_s16[(((unsigned short)(v1) / ((unsigned short)(127) | 1))) & 3]) & 31))) & 31)))));
        (void)f0(t_u16[(t_u16[(((signed char)(g_u16[2]) >> ((0) & 7))) & 3]) & 3], ((unsigned short)(g_s16[0]) < (signed char)(g_s32[1])), v1);
        (void)f6(((short)(t_s8[(((t_u16[(((unsigned long)(128) & (unsigned long)(g_u32[1]))) & 3]) ? (v3) : ((*p_u16)))) & 3]) >> ((a1) & 15)), (*p_u8), ((unsigned long)(0x10000UL) & (unsigned long)(256)));
    } else {
        if (((long)(v1))) {
            g_s8[3] = (signed char)(((short)(((t_s16[(((unsigned char)(t_s8[(g_s16[2]) & 3]))) & 3]) ? (0x10000UL) : (((unsigned char)(32767) << ((0x7fffffffUL) & 7)))))));
        } else {
            t_u16[(((unsigned char)(v0))) & 3] = (unsigned short)(((unsigned short)(((short)(((unsigned char)(g_u32[3]) | (unsigned char)(v0))))) >= (long)(((long)(((a2) ? (v2) : (0x8000U))) <= (unsigned long)(((unsigned short)(t_u16[(((long)(0) < (long)(g_s16[1]))) & 3])))))));
        }
    }
    g_s16[0] = (short)(((unsigned short)(((t_s8[(((unsigned long)(0xffffU) | (unsigned long)(a0))) & 3]) ? (((t_u8[(((short)(g_s16[2]) >> ((t_s32[(0x80000000UL) & 3]) & 15))) & 3]) ? (a1) : (v1))) : (((unsigned short)(t_u32[(((unsigned long)(g_u32[0]) >> ((g_u8[0]) & 31))) & 3]) / ((unsigned short)(0x10000UL) | 1))))) - (unsigned short)(((unsigned long)(g_u32[1]) - (unsigned long)((!(unsigned char)(v0)))))));
    (*p_u16) = (unsigned short)((*p_u8));
    return (unsigned char)((!(unsigned short)(g_s8[0])));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((short)fz_in[j][0], (signed char)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte(); if (j == 0) break;
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned char)fz_in[j][3], (unsigned short)fz_in[j][4], (unsigned long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (unsigned short)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (signed char)fz_in[j][10], (unsigned short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (short)fz_in[j][13], (unsigned long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((short)fz_in[j][15], (long)fz_in[j][16], (unsigned short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned long)fz_in[j][18], (signed char)fz_in[j][19], (unsigned long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((long)fz_in[j][21], (unsigned long)fz_in[j][22], (unsigned long)fz_in[j][23]);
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

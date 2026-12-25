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
    {0x9b53UL, 0xffff056dUL, 0x7867UL, 0x1e5cbUL, 0xffff582cUL, 0xfda8UL, 0x9da0UL, 0xb8fUL, 0xf765UL, 0xfde7UL, 0xa25UL, 0x1482UL, 0xa3f8UL, 0x7b63UL, 0xc568UL, 0x6207UL, 0xdead611fUL, 0x6064UL, 0x7c06UL, 0x80006811UL, 0x96b0UL, 0x8baUL, 0x61f6UL, 0x4c27UL, 0x782aUL, 0xc36aUL, 0x10967UL, 0xffff4f96UL, 0xffff0d59UL, 0x6df3UL},
    {0x2dfaUL, 0xc2eUL, 0x8000d8e6UL, 0x1ac9aUL, 0x56a2UL, 0xdead2a1aUL, 0x16316UL, 0xcfaUL, 0x47d6UL, 0x42adUL, 0x5c6aUL, 0x1bed6UL, 0x4512UL, 0xf4bbUL, 0xefd8UL, 0xa04bUL, 0xbe7cUL, 0x1d7fUL, 0xf1daUL, 0x684bUL, 0x7fffa7f0UL, 0xae52UL, 0xf086UL, 0xfee9UL, 0x8da7UL, 0x759cUL, 0x791UL, 0x1be3dUL, 0x1d521UL, 0x761eUL},
    {0x10d4fUL, 0x1cd01UL, 0xc9c2UL, 0x2bd7UL, 0x14502UL, 0xd10aUL, 0x188dUL, 0x5ea5UL, 0x8e3fUL, 0x1474aUL, 0xcd2eUL, 0x8000ca13UL, 0xd65UL, 0xcbf1UL, 0x9286UL, 0x7fff1507UL, 0x9928UL, 0x57c8UL, 0x7fff172eUL, 0x7fff570bUL, 0x97eeUL, 0x8d6UL, 0x71eUL, 0x55e8UL, 0xb9a0UL, 0x7fff76ebUL, 0x6137UL, 0xffff3602UL, 0xd4d7UL, 0xb367UL},
    {0xe777UL, 0x1ab51UL, 0xd34eUL, 0x3c3fUL, 0xd508UL, 0xdeadf222UL, 0x7ae5UL, 0xf4d5UL, 0x9e5aUL, 0x7fff8adfUL, 0x6d73UL, 0xb874UL, 0x34ffUL, 0xb626UL, 0x11039UL, 0x1009UL, 0x3644UL, 0x864aUL, 0xd41cUL, 0x1e5cbUL, 0x1831UL, 0xb036UL, 0x968UL, 0x8956UL, 0x800051d7UL, 0x348cUL, 0x2b74UL, 0xdd4fUL, 0x3ee3UL, 0xb995UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x53b7e276UL, 0x1fbee5e2UL, 0x7246361UL, 0x9fe938bdUL, 0x27e06ba7UL, 0xf97dea4eUL, 0xd0be94b7UL, 0x4cd21b7bUL, 0x146ab4fcUL, 0xff69c219UL, 0x20f8155bUL, 0x98793602UL, 0xc48e6b24UL, 0xdaf5acb4UL, 0x2327a91aUL, 0x28a98ef0UL, 0x89474c71UL, 0x4d3102eUL, 0x6b10e875UL, 0x3a7dd5cdUL, 0xebe6b7c8UL, 0x8126d567UL, 0x34e72fb5UL, 0xe06bd6aUL, 0xb20856edUL, 0x8a1966a0UL, 0x126c1ff1UL, 0xc5c1b846UL, 0xbbe7dc12UL, 0xe5ae95cUL, 0xcd993134UL, 0x22f81091UL, 0xe3b2d44eUL, 0x52131f71UL, 0x2b8448beUL, 0x2a6ab525UL, 0x5179fca1UL, 0xcda08090UL, 0xcda81fa6UL, 0x43e82a5eUL, 0x3cf5674eUL, 0x1a65b3d4UL, 0xd9c56c58UL, 0x105cd019UL, 0x15d4c1fcUL, 0x5711b730UL, 0xa330a302UL, 0x3dbfc8a5UL},
    {0xf1991978UL, 0xaffa7ed1UL, 0x3759845eUL, 0x2ec534d1UL, 0x2a16948dUL, 0x6f76fa61UL, 0x99a5ff04UL, 0x657f7b60UL, 0x61f2186aUL, 0xfe388eabUL, 0x686ada38UL, 0x968442d9UL, 0x6ae0ae73UL, 0x3334b33bUL, 0x975bf89UL, 0xfd7825a9UL, 0x8679ccceUL, 0x5c314883UL, 0x8fe22703UL, 0x3c1b6dbaUL, 0xb0213ce9UL, 0x2a48c712UL, 0x84698d10UL, 0x835f57caUL, 0xb9e0fb4bUL, 0x16c8b688UL, 0x1f46cf1aUL, 0xb72039e0UL, 0xcec6d86cUL, 0x90b92f19UL, 0x2658b102UL, 0xce6c7465UL, 0xd1f519f2UL, 0x56b152e7UL, 0x8f5f9263UL, 0xb9fc11b2UL, 0x657fa485UL, 0x8d9c8512UL, 0x489b305eUL, 0x6cbee62cUL, 0x1cf106a4UL, 0x5aaca36aUL, 0x21fe61a8UL, 0xac9729b0UL, 0x710b7798UL, 0x72e6355aUL, 0x1c2d56afUL, 0xe0a815fdUL},
    {0x5214d7b3UL, 0x2540dae7UL, 0x821f3bd6UL, 0x1cea4d4UL, 0xf012b32cUL, 0x3caacfe6UL, 0xb17c2eebUL, 0xd729cc73UL, 0xfc4754c9UL, 0x8097de03UL, 0xc72b5b7eUL, 0x553348bfUL, 0x328ca118UL, 0xd68477e9UL, 0xc8d076a4UL, 0xf9126466UL, 0xe005bdecUL, 0x5636476cUL, 0x8e5c95f7UL, 0x2061a753UL, 0x288a52b6UL, 0x587e8ad6UL, 0x5867d25fUL, 0xe04e662cUL, 0xe01f8363UL, 0x7da77660UL, 0xb3b174c8UL, 0x36b02d50UL, 0xac0f71bfUL, 0xc00f907fUL, 0x169469f7UL, 0x24091802UL, 0x943aa8aaUL, 0x5b61e13eUL, 0xc52113e0UL, 0xa999d150UL, 0x24792ee3UL, 0xacbddeb7UL, 0xcc1d9609UL, 0x799f0044UL, 0xcbfcff7bUL, 0xbdb27f1fUL, 0x33c41d20UL, 0x15d554fdUL, 0x96135e2dUL, 0xe83a096cUL, 0x850a5f22UL, 0x4fc6c856UL},
    {0xbf451703UL, 0xa438c5eaUL, 0x8f1a3be0UL, 0x58c18faaUL, 0x7ae525ffUL, 0x96d6200cUL, 0x3d8bc909UL, 0x5e07661aUL, 0x462138UL, 0x9c1d742cUL, 0xd93104eaUL, 0xcc427c74UL, 0x84f96d9cUL, 0x765db706UL, 0xdadb0120UL, 0x3a7e67bfUL, 0x67c1fc45UL, 0xaf1f5fc7UL, 0x3e43414fUL, 0xfd70e16fUL, 0x41c2fc89UL, 0x72ebba3cUL, 0x2f01610eUL, 0x8f927746UL, 0x3bddbd7bUL, 0xca0bfa0eUL, 0x78888275UL, 0x69246926UL, 0xed8a30efUL, 0x6d90a902UL, 0xa859b14aUL, 0x61281b3UL, 0x47949b90UL, 0xc13921aeUL, 0x2124d7acUL, 0x366bcdd0UL, 0x4968f020UL, 0xd2326e1eUL, 0x34e87729UL, 0x21f129a4UL, 0xa71dec23UL, 0xefe1cc7fUL, 0x1e65a828UL, 0x5c09649aUL, 0x3e4a16b0UL, 0xa0dec4UL, 0x8762293dUL, 0x82b9cd72UL},
};

static signed char f0(unsigned long a0, unsigned long a1, unsigned long a2);
static long f1(short a0, long a1, signed char a2);
static unsigned short f2(unsigned short a0, unsigned char a1, signed char a2);
static unsigned long f3(short a0, signed char a1, unsigned char a2);
static unsigned short f4(unsigned short a0, unsigned short a1, unsigned short a2);
static unsigned short f5(unsigned char a0, unsigned long a1, short a2);
static unsigned short f6(unsigned long a0, signed char a1, unsigned long a2);
static unsigned short f7(unsigned short a0, short a1, unsigned char a2);
static unsigned char f8(long a0, unsigned short a1, short a2);
static unsigned char f9(unsigned char a0, signed char a1, signed char a2);

static signed char f0(unsigned long a0, unsigned long a1, unsigned long a2)
{
    long v0 = (long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    g_u16[3] = (unsigned short)(((long)(a1) < (unsigned char)(((unsigned char)(g_s8[3]) << ((a1) & 7)))));
    if ((~(unsigned short)(0x12345UL))) {
        (*p_u16) = (unsigned short)(((long)(((short)(7))) >> ((((unsigned short)(0x12345UL) % ((unsigned short)(a1) | 1))) & 31)));
    }
    return (signed char)(((unsigned long)(a2) & (unsigned long)(g_u32[0])));
}

static long f1(short a0, long a1, signed char a2)
{
    unsigned long v0 = (unsigned long)127;
    unsigned char i1, i2, i3, i4;
    t_s32[(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)((*p_u32)) & (unsigned long)(g_u16[2]))) >> 2) & 15) << 8) + (((unsigned short)(t_s8[(((long)(0) >> ((g_u16[3]) & 31))) & 3]) >> 2) & 255)]) & 3]) & 3] = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(g_s32[0]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(0x8000U) * (unsigned short)(t_s32[(((unsigned short)(v0) % ((unsigned short)(v0) | 1))) & 3]))) >> 2) & 255)]);
    return (long)(((unsigned char)(t_u8[(((unsigned long)(g_u8[3]) | (unsigned long)((*p_u32)))) & 3]) << ((0) & 7)));
}

static unsigned short f2(unsigned short a0, unsigned char a1, signed char a2)
{
    unsigned long v0 = (unsigned long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    a1 = (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(3) | (unsigned short)(0x12345UL))) >> 2) & 15) << 8) + (((unsigned short)(t_u16[(((signed char)(32767) != (short)(1))) & 3]) >> 2) & 255)]);
    g_s8[3] = (signed char)(((unsigned char)(((unsigned short)(g_u16[2]) ^ (unsigned short)(a1))) << ((v0) & 7)));
    return (unsigned short)(((signed char)(t_s16[(5) & 3]) == (long)(a2)));
}

static unsigned long f3(short a0, signed char a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)7;
    unsigned char i1, i2, i3, i4;
    if (((unsigned short)((*p_u32)) & (unsigned short)(0xffffU))) {
        a1 = (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a1) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_u8[(((signed char)(0xffffU))) & 3]) ^ (unsigned short)(g_s16[1]))) >> 2) & 255)]);
    }
    return (unsigned long)(g_u32[1]);
}

static unsigned short f4(unsigned short a0, unsigned short a1, unsigned short a2)
{
    long v0 = (long)2;
    unsigned char i1, i2, i3, i4;
    g_u16[3] = (unsigned short)(((((short)(v0))) && (((unsigned long)(t_u32[(a1) & 3]) >> ((g_u32[2]) & 31)))));
    if ((!(unsigned short)(a1))) {
        t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0xffffffffUL) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(0x80000000UL) << ((3) & 31))) >> 2) & 255)]) & 3] = (signed char)(((unsigned long)(v0) ^ (unsigned long)((~(unsigned char)((*p_u32))))));
    }
    return (unsigned short)(((unsigned short)(0x8000U)));
}

static unsigned short f5(unsigned char a0, unsigned long a1, short a2)
{
    short v0 = (short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    g_u32[1] = (unsigned long)(((0x10000UL) || (((unsigned long)(a1) >> ((g_u16[1]) & 31)))));
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(t_u16[(g_s8[1]) & 3]) << ((t_s8[(((signed char)(0xffffU))) & 3]) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_u8[(g_u16[2]) & 3]) % ((unsigned char)((*p_u8)) | 1))) >> 2) & 255)]) {
        g_s8[1] = (signed char)((*p_u16));
    }
    return (unsigned short)(((unsigned char)((*p_u32)) / ((unsigned char)(a1) | 1)));
}

static unsigned short f6(unsigned long a0, signed char a1, unsigned long a2)
{
    short v0 = (short)1;
    unsigned char i1, i2, i3, i4;
    if (a1 == 1) return a1;
    return (unsigned short)(((unsigned short)(v0) * (unsigned short)(a1)));
}

static unsigned short f7(unsigned short a0, short a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)128;
    unsigned long v1 = (unsigned long)3;
    long v2 = (long)255;
    unsigned char i1, i2, i3, i4;
    g_s8[1] = (signed char)(((unsigned short)(((unsigned char)((*p_u32)) + (unsigned char)((*p_u32)))) ^ (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((!(unsigned long)(g_s16[1]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(3) % ((unsigned char)(a0) | 1))) >> 2) & 255)])));
    return (unsigned short)(((signed char)(g_s32[0]) >> ((g_s32[1]) & 7)));
}

static unsigned char f8(long a0, unsigned short a1, short a2)
{
    signed char v0 = (signed char)5;
    signed char v1 = (signed char)0x7fffffffUL;
    unsigned long v2 = (unsigned long)0xffffU;
    unsigned char i1, i2, i3, i4;
    v0 = (signed char)(((signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((g_s8[1]) ? ((*p_u8)) : (t_u8[((~(unsigned char)(t_s16[(((unsigned long)(v2) | (unsigned long)((*p_u16)))) & 3]))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((long)(a1) >> ((v0) & 31))) >> 2) & 255)]) < (long)(f4(((short)(0xffffffffUL) == (unsigned short)(255)), g_u16[0], ((unsigned short)((*p_u32)) >> ((g_u32[3]) & 15))))));
    t_s16[(g_u16[0]) & 3] = (short)((unsigned short)t_s16[(g_u16[0]) & 3] - (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((-(unsigned char)(g_u16[3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(2) / ((unsigned char)((*p_u8)) | 1))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((g_s16[1]) || (g_u16[0]))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((g_s32[3]) ? (3) : (t_s16[(0x12345UL) & 3]))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)((*p_u16)) < (unsigned char)(g_u16[2]))) >> 2) & 255)]));
    if (((unsigned short)(((unsigned char)(t_s16[(((unsigned long)(g_u8[0]) | (unsigned long)((*p_u32)))) & 3]) | (unsigned char)(255))) < (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0x12345UL) >> 2) & 15) << 8) + (((unsigned short)(t_s8[(((a1) ? (a2) : ((*p_u16)))) & 3]) >> 2) & 255)]))) {
        a1 = (unsigned short)(((long)(((3) && (a0))) >> ((f3(g_s8[3], 3, 0x10000UL)) & 31)));
        g_u8[2] = (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(0x12345UL) + (unsigned char)(t_s8[(v1) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(g_s16[2]) ^ (unsigned long)(t_s8[((*p_u16)) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u8[3]) >> 2) & 15) << 8) + (((unsigned short)((((*p_u8)) ? (g_u32[2]) : (g_u8[1]))) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 255)]);
    } else {
        p_u32 = &t_u32[(((unsigned char)(t_u8[(((unsigned char)(256) * (unsigned char)(g_u16[1]))) & 3]) | (unsigned char)(g_u32[1]))) & 3];
        p_u32 = &t_u32[(f3(0x80000000UL, 0, ((unsigned char)(g_u16[0]) / ((unsigned char)(g_u32[0]) | 1)))) & 3];
    }
    v0 = (signed char)(((unsigned char)(((unsigned char)(v0) * (unsigned char)(t_s16[(((unsigned short)(v2) << ((t_s16[(((unsigned long)(g_s8[1]) ^ (unsigned long)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(t_s32[(g_u32[3]) & 3]) > (signed char)(v1))) >> 2) & 15) << 8) + (((unsigned short)(t_s8[(((short)(t_u32[(((unsigned short)(v0) ^ (unsigned short)(t_u8[(((unsigned char)(0xdeadbeefUL) % ((unsigned char)(t_u16[(((unsigned short)(g_u16[2]) / ((unsigned short)(a1) | 1))) & 3]) | 1))) & 3]))) & 3]) >> (((*p_u32)) & 15))) & 3]) >> 2) & 255)]) & 3]))) & 3]) & 15))) & 3]))) << ((f6(((unsigned long)(a1)), ((v0) ? (t_s8[(((short)(g_s16[1]) >= (unsigned long)(v1))) & 3]) : (7)), 2)) & 7)));
    return (unsigned char)(((short)(((unsigned short)(t_u16[(f0(g_s32[0], 0x8000U, g_s8[2])) & 3])))));
}

static unsigned char f9(unsigned char a0, signed char a1, signed char a2)
{
    unsigned short v0 = (unsigned short)4660;
    unsigned short v1 = (unsigned short)0x10000UL;
    signed char v2 = (signed char)0;
    unsigned char i1, i2, i3, i4;
    t_u16[(((unsigned char)(g_u16[2]) - (unsigned char)(a0))) & 3] = (unsigned short)(((unsigned char)(f6((~(unsigned short)(7)), ((unsigned short)(v2) >> ((t_s8[(((unsigned char)(3) + (unsigned char)(g_s16[3]))) & 3]) & 15)), ((unsigned short)(0xdeadbeefUL) * (unsigned short)((*p_u8))))) ^ (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(g_s8[3]) >> ((v2) & 31))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a2))) >> 2) & 255)])));
    v0 = (unsigned short)(f3(f3(200, ((unsigned char)(v1) - (unsigned char)(g_s8[3])), 0), ((a1) && (a0)), f3(((signed char)(7) > (unsigned long)(v2)), ((unsigned short)(1) == (signed char)(0xffffffffUL)), ((signed char)(v0) >> ((g_s8[1]) & 7)))));
    return (unsigned char)(((unsigned char)(((g_s8[0]) || (t_u32[(((unsigned short)(127) ^ (unsigned short)(g_s32[3]))) & 3]))) << ((((unsigned short)(g_u32[3]) - (unsigned short)(a0))) & 7)));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (unsigned long)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((short)fz_in[j][3], (long)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (unsigned char)fz_in[j][7], (signed char)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((short)fz_in[j][9], (signed char)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned short)fz_in[j][12], (unsigned short)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((unsigned char)fz_in[j][15], (unsigned long)fz_in[j][16], (short)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((unsigned long)fz_in[j][18], (signed char)fz_in[j][19], (unsigned long)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((unsigned short)fz_in[j][21], (short)fz_in[j][22], (unsigned char)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((long)fz_in[j][24], (unsigned short)fz_in[j][25], (short)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((unsigned char)fz_in[j][27], (signed char)fz_in[j][28], (signed char)fz_in[j][29]);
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

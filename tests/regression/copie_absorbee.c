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
    {0xffff3b99UL, 0xa00cUL, 0x92a7UL, 0x49b2UL, 0x8444UL, 0xaa11UL, 0x11bdeUL, 0xdead5214UL, 0x85bbUL, 0x289UL, 0xf1abUL, 0x9d96UL, 0x6609UL, 0xdeada717UL, 0x7fff586eUL, 0x1724UL, 0xfffffdedUL, 0x8306UL, 0xee41UL, 0x1ab8aUL, 0x80003c79UL, 0x1fafUL, 0xaf8fUL, 0x571cUL, 0x2baUL, 0x7ffffe20UL, 0xa7a9UL, 0x9508UL, 0x7ffff3a6UL, 0x9f2UL},
    {0x8000d66eUL, 0x1b32UL, 0x8dadUL, 0x41b2UL, 0x7fffacf6UL, 0x5512UL, 0x18302UL, 0x572bUL, 0xffff40e9UL, 0xdd50UL, 0x80006945UL, 0xe649UL, 0x21f4UL, 0x3a45UL, 0xd9abUL, 0xff7dUL, 0x7fff37efUL, 0x1b6b1UL, 0x1d8cUL, 0xe2b2UL, 0x1750cUL, 0x1f715UL, 0x6a34UL, 0x7fffecc9UL, 0xaa7dUL, 0xcbeUL, 0x114c4UL, 0x47e6UL, 0x1b5d8UL, 0xffff605eUL},
    {0xc60bUL, 0x7fff9f32UL, 0x1058bUL, 0x49dcUL, 0x6254UL, 0x29b2UL, 0x61c8UL, 0xcb47UL, 0x50daUL, 0xc168UL, 0xf9cdUL, 0x456dUL, 0x625fUL, 0x8a44UL, 0xac4fUL, 0xb57cUL, 0x6906UL, 0x2a6bUL, 0x232cUL, 0x8c12UL, 0xfe76UL, 0x1d237UL, 0xa90eUL, 0xffff96d1UL, 0x1e42UL, 0xb72fUL, 0x928fUL, 0x8000feaeUL, 0xee78UL, 0x7fff390eUL},
    {0xc9fbUL, 0x71f5UL, 0xffff57d7UL, 0x52e7UL, 0x13f31UL, 0xdead3933UL, 0xaa05UL, 0xffff94bfUL, 0x58baUL, 0xafe6UL, 0x4259UL, 0x13f55UL, 0x43feUL, 0x7f55UL, 0x7fffc438UL, 0xdead1295UL, 0xffcdUL, 0x11168UL, 0x807UL, 0xdf2dUL, 0x9e42UL, 0xcb6UL, 0xbb03UL, 0xcce1UL, 0xb7e1UL, 0xdeadc133UL, 0x38c6UL, 0x51bdUL, 0x1e337UL, 0xdead5326UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x99a113d2UL, 0xc9fe251bUL, 0xc9671d95UL, 0x5fafb043UL, 0xefb3d3afUL, 0x375c1e1eUL, 0x81f0b2a4UL, 0x670fe959UL, 0xf48ada00UL, 0xba2c632cUL, 0x36524235UL, 0xc6455e48UL, 0xc92f5a47UL, 0x68f1ba50UL, 0x4c847787UL, 0x10208555UL, 0x91d5bc69UL, 0x14e3a9faUL, 0x55865947UL, 0xbca633edUL, 0x16ef4d81UL, 0x6d593927UL, 0xcf9fefddUL, 0x29974e5fUL, 0x143f8ffaUL, 0xf08212ccUL, 0x267df4c4UL, 0x1f0ca301UL, 0xa87baed1UL, 0xa37efb59UL, 0x914da4c1UL, 0x92d474fcUL, 0xe851e45dUL, 0x14f27b9fUL, 0xd0bdd618UL, 0x1f9dba19UL, 0x4759fb44UL, 0x2456c15cUL, 0x99cefebfUL, 0x9397c3d3UL, 0x5d492a6fUL, 0x494566beUL, 0x35627f23UL, 0x8b715a84UL, 0xf9db815aUL, 0x99b92639UL, 0x195dd0aeUL, 0x4f2b5b3bUL},
    {0xed14dd1UL, 0xe9514862UL, 0x18eb1f5aUL, 0x24c9392cUL, 0x21667ea9UL, 0xd01d22c7UL, 0x8dd3a8d0UL, 0x47da922dUL, 0xc1dd284dUL, 0x346ab603UL, 0x7dd4f6afUL, 0x30711604UL, 0x1aaaf74aUL, 0x5289b71cUL, 0x1bb3a10dUL, 0x6c2acd3cUL, 0x10cb2aa4UL, 0x22c049ebUL, 0xd758ca67UL, 0xe91343d8UL, 0x79732e4UL, 0xf49d01feUL, 0x6bccf206UL, 0x941dbb1eUL, 0x3bea8789UL, 0xb47816b9UL, 0x95eb5b44UL, 0x3a1e0ac7UL, 0x3ae7166eUL, 0xc9df57b6UL, 0x6400245fUL, 0xdfd9bcc3UL, 0x36ce6694UL, 0x9ebffe2dUL, 0xf44d28c5UL, 0xe2112eb7UL, 0xdbb8913dUL, 0x5d247caaUL, 0xf4765c4UL, 0x8e0dfe6aUL, 0x5ab9e0cbUL, 0x77437ee1UL, 0xc8a6bc30UL, 0x7b9355c2UL, 0x7fedc3c9UL, 0x827a5232UL, 0xb311d1afUL, 0xa1463873UL},
    {0xa46d5cc4UL, 0x297448e7UL, 0x83c2889UL, 0xdb6eda53UL, 0xd6bc8184UL, 0x33865031UL, 0x380c605dUL, 0x23e8adb7UL, 0xc71ff42eUL, 0x6bb8b560UL, 0xc194d14dUL, 0xf34fb38fUL, 0xdfa5e6f4UL, 0xb9179883UL, 0x336c494dUL, 0x6bfa4fcbUL, 0xdbefa628UL, 0x49618f7bUL, 0xeea1ae85UL, 0x83195966UL, 0xe106214UL, 0x228425ffUL, 0xaa3ea653UL, 0xa8862933UL, 0xf6a5d53dUL, 0x9ee21923UL, 0x364e002cUL, 0xdeaed0a9UL, 0xbd9f691dUL, 0x157feaa6UL, 0x6996ddb7UL, 0xa2736ab9UL, 0x96420b5aUL, 0xff9319e9UL, 0xfc4fe921UL, 0x428f740bUL, 0x5dfec919UL, 0xecf0fc85UL, 0x6e87439aUL, 0xd2def3edUL, 0x4f3fd768UL, 0x4a8e6b2fUL, 0x840d97bdUL, 0x552a0907UL, 0x9fb02964UL, 0x9e315613UL, 0x719141b2UL, 0xd991ded5UL},
    {0xec3cd61cUL, 0xc35b1655UL, 0x805e595UL, 0xa155a8ebUL, 0x716d9a9UL, 0xdb8db50aUL, 0x92767b59UL, 0x2480a9a6UL, 0x5f52864bUL, 0x20bb69a4UL, 0xf6ec9e09UL, 0xe733ad9UL, 0x949a214aUL, 0xfb02f49aUL, 0x6522293fUL, 0x1f6945abUL, 0xc5dafc8cUL, 0xbf2d1124UL, 0x966f6ea9UL, 0x838b146fUL, 0xd2b59c65UL, 0x957f9970UL, 0x845a9471UL, 0xe789e71dUL, 0x40cbd234UL, 0x8df2cc75UL, 0x7696863bUL, 0x826297a9UL, 0xdca30e67UL, 0xe493a908UL, 0xd08a3c54UL, 0x7e93f323UL, 0x579a56ddUL, 0x7c044d3fUL, 0xb9b68517UL, 0xfe923975UL, 0xf9c5d27cUL, 0x58218129UL, 0x34a0808cUL, 0x86179ba6UL, 0x5eab509dUL, 0xfe16a6fUL, 0x126729dfUL, 0xe382d89UL, 0xb4b6414UL, 0xb43ebea0UL, 0xf2c7caa1UL, 0x7721aaf3UL},
};

static signed char f0(long a0, long a1, unsigned char a2);
static unsigned char f1(long a0, long a1, short a2);
static unsigned long f2(short a0, short a1, unsigned short a2);
static long f3(signed char a0, unsigned short a1, long a2);
static unsigned short f4(signed char a0, unsigned short a1, unsigned long a2);
static long f5(long a0, long a1, unsigned short a2);
static unsigned short f6(short a0, unsigned char a1, long a2);
static unsigned char f7(unsigned char a0, signed char a1, unsigned char a2);
static unsigned char f8(unsigned short a0, short a1, short a2);
static long f9(unsigned char a0, short a1, unsigned char a2);

static signed char f0(long a0, long a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)256;
    unsigned char i1, i2, i3, i4;
    return (signed char)(((unsigned short)(a2) >> ((2) & 15)));
}

static unsigned char f1(long a0, long a1, short a2)
{
    long v0 = (long)2;
    unsigned char i1, i2, i3, i4;
    g_u8[2] = (unsigned char)(a1);
    if (a1) {
        a0 = (long)(g_s8[3]);
    }
    return (unsigned char)(((unsigned char)(0) % ((unsigned char)(t_u16[(((unsigned char)((*p_u8)) % ((unsigned char)(v0) | 1))) & 3]) | 1)));
}

static unsigned long f2(short a0, short a1, unsigned short a2)
{
    signed char v0 = (signed char)128;
    unsigned char i1, i2, i3, i4;
    g_s32[2] = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((t_u8[(32767) & 3]) ? (g_s16[2]) : (a0))) >> 2) & 15) << 8) + (((unsigned short)((!(unsigned short)(t_u32[(0x7fffffffUL) & 3]))) >> 2) & 255)]);
    return (unsigned long)(((signed char)(0x12345UL)));
}

static long f3(signed char a0, unsigned short a1, long a2)
{
    unsigned char v0 = (unsigned char)1;
    unsigned char i1, i2, i3, i4;
    if (a0 == 1) return v0;
    g_u16[2] = (unsigned short)(((((unsigned short)(v0) ^ (unsigned short)(32767))) ? (g_u32[0]) : (((long)(a2) >> ((a0) & 31)))));
    if (((signed char)((*p_u16)) >> ((0xffffU) & 7))) {
        g_u16[1] = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)((*p_u8)) % ((unsigned short)(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(127) >> 2) & 15) << 8) + (((unsigned short)(5) >> 2) & 255)]) & 3]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(0xffffffffUL) ^ (unsigned short)((*p_u32)))) >> 2) & 15) << 8) + (((unsigned short)(((v0) ? (g_s32[1]) : (a0))) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(1) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(0x8000U) | (unsigned long)(0x7fffffffUL))) >> 2) & 255)]);
    } else {
        t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(a0) == (unsigned short)(0x7fffffffUL))) >> 2) & 15) << 8) + (((unsigned short)(t_s16[(a0) & 3]) >> 2) & 255)]) & 3] = (unsigned long)((*p_u32));
    }
    return (long)(4660);
}

static unsigned short f4(signed char a0, unsigned short a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if (a0 == 2) return a0;
    t_u8[((*p_u16)) & 3] = (unsigned char)(((((signed char)((*p_u8)))) || (((unsigned char)(g_u32[3]) != (short)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_u16[3]) % ((unsigned char)((*p_u8)) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(256) << ((g_u8[0]) & 31))) >> 2) & 255)]) & 3])))));
    return (unsigned short)(((signed char)(7) >> ((0) & 7)));
}

static long f5(long a0, long a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)1;
    unsigned char i1, i2, i3, i4;
    if (a2 == 0) return 128;
    if (0x10000UL) {
        v0 = (unsigned long)(g_u8[3]);
    }
    return (long)(((unsigned long)(a2)));
}

static unsigned short f6(short a0, unsigned char a1, long a2)
{
    unsigned short v0 = (unsigned short)2;
    unsigned char i1, i2, i3, i4;
    g_u32[1] = (unsigned long)(((unsigned long)(((unsigned long)(a2) + (unsigned long)(4660))) + (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(g_s32[2]) >> ((t_u16[(((unsigned char)(g_u16[3]) * (unsigned char)(7))) & 3]) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a0) >> 2) & 15) << 8) + (((unsigned short)(a0) >> 2) & 255)]) >> 2) & 255)])));
    (*p_u8) = (unsigned char)(((((unsigned long)(a1) << ((3) & 31))) ? (((signed char)((*p_u8)))) : (0x8000U)));
    if (t_s32[(((short)(t_s32[(((unsigned long)(t_s16[(((unsigned short)(5))) & 3]) | (unsigned long)((*p_u16)))) & 3]) != (long)(32767))) & 3]) {
        t_u8[(((long)(32767) >= (signed char)(v0))) & 3] = (unsigned char)(t_u8[(a1) & 3]);
    } else {
        v0 = (unsigned short)(t_s32[(((unsigned char)(g_u8[3]) >> ((a2) & 7))) & 3]);
    }
    return (unsigned short)(((unsigned char)(1) ^ (unsigned char)(32767)));
}

static unsigned char f7(unsigned char a0, signed char a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)0x12345UL;
    signed char v1 = (signed char)0;
    unsigned char v2 = (unsigned char)127;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        if (((unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(t_s32[(((unsigned short)(t_u16[(g_s16[1]) & 3]) + (unsigned short)(127))) & 3]) % ((unsigned short)(a1) | 1))) >> 2) & 15) << 8) + (((unsigned short)(3) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((2) ? (a1) : (v2))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(v2))) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(t_u16[(((unsigned char)(128))) & 3]) ^ (unsigned long)(g_u16[0]))) >> 2) & 255)]) >> ((((long)(v0))) & 31))) {
            (*p_u16) = (unsigned short)(((signed char)(((short)(t_s8[(((unsigned long)(v0) & (unsigned long)(v1))) & 3]))) >= (unsigned short)(f5(((unsigned long)(a0)), 3, 200))));
            a0 = (unsigned char)(((long)((!(unsigned short)(0xffffU)))));
            (*p_u32) = (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((3) || (t_s16[(t_u16[(v0) & 3]) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a2) ^ (unsigned char)(v1))) >> 2) & 255)]);
        } else {
            t_s8[(f1(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(a1) | (unsigned long)(g_u8[1]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)((*p_u16)) & (unsigned long)((*p_u32)))) >> 2) & 255)]) & 3], 32768, 100)) & 3] = (signed char)(f4(((unsigned char)(g_u16[3]) | (unsigned char)((*p_u32))), 3, ((unsigned char)(t_s32[(((unsigned short)(g_s32[0]) | (unsigned short)(a0))) & 3]) / ((unsigned char)(v2) | 1))));
        }
        if (((unsigned short)(f1(((unsigned long)((*p_u8)) | (unsigned long)(g_u8[2])), 0x80000000UL, g_u8[2])) * (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s32[(((unsigned long)(128) - (unsigned long)(g_u16[0]))) & 3]) >> 2) & 15) << 8) + (((unsigned short)((*p_u32)) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(a1) >> 2) & 255)]))) {
            v1 = (signed char)(((unsigned short)((*p_u8)) / ((unsigned short)(f5(v2, 300, ((unsigned long)(g_s8[0]) - (unsigned long)(t_u32[(((t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(0xdeadbeefUL) >> ((2) & 7))) >> 2) & 15) << 8) + (((unsigned short)(7) >> 2) & 255)]) & 3]) ? (0xdeadbeefUL) : (0x8000U))) & 3])))) | 1)));
        } else {
            g_s32[2] = (long)(f0(((unsigned char)((*p_u8))), 32768, ((unsigned short)(0x80000000UL) * (unsigned short)(g_u32[1]))));
        }
    }
    a1 = (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_s8[3]) == (long)((*p_u8)))) >> 2) & 15) << 8) + (((unsigned short)(t_s16[(((unsigned long)(7) != (signed char)(255))) & 3]) >> 2) & 255)]);
    for (i1 = 0; i1 < 3; i1++) {
        if (((unsigned char)(((long)(0x12345UL))))) {
            v1 = (signed char)(((unsigned char)((-(unsigned long)((*p_u32)))) | (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u16[(((unsigned char)(v2) + (unsigned char)(32767))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a2) % ((unsigned char)(0x80000000UL) | 1))) >> 2) & 255)])));
        } else {
            v0 = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s32[3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(v1) & (unsigned char)(v2))) >> 2) & 255)]);
        }
        t_u16[(f2(g_s8[2], (*p_u16), (*p_u16))) & 3] = (unsigned short)(f6(1, ((unsigned char)((*p_u16)) * (unsigned char)(t_s16[(((long)(g_u16[2]) >> ((7) & 31))) & 3])), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(v1) >> 2) & 15) << 8) + (((unsigned short)(((short)(t_s32[((((*p_u16)) ? (a0) : ((*p_u16)))) & 3]))) >> 2) & 255)]) & 3]) >> ((g_s32[2]) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(v1) | (unsigned char)(0xffffffffUL))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a0))) >> 2) & 255)]));
    }
    v2 = (unsigned char)(v1);
    return (unsigned char)(f6(32768, 1, 2));
}

static unsigned char f8(unsigned short a0, short a1, short a2)
{
    long v0 = (long)127;
    unsigned char v1 = (unsigned char)127;
    unsigned long v2 = (unsigned long)5;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        if ((!(unsigned char)(((long)(127) >> ((a2) & 31))))) {
            v1 = (unsigned char)(((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(v2))) >> 2) & 15) << 8) + (((unsigned short)(((a2) || (256))) >> 2) & 255)])));
        } else {
            g_s32[3] = (long)(((((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(v1))) >> 2) & 15) << 8) + (((unsigned short)(0x80000000UL) >> 2) & 255)]) ? (((long)(0))) : (((unsigned char)(7) < (long)(t_u32[(((unsigned char)((*p_u8)) << ((t_u16[(f4(v2, (*p_u8), g_s16[2])) & 3]) & 7))) & 3])))));
            g_u32[0] = (unsigned long)(((unsigned short)(((unsigned short)(v0) << ((g_u8[1]) & 15))) % ((unsigned short)(f1(32768, ((short)(5) >> ((g_s16[1]) & 15)), 32768)) | 1)));
        }
        (void)f6(f0(127, ((unsigned long)(g_s8[1])), 100), f5(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(t_s32[((-(unsigned long)(a0))) & 3]) == (unsigned char)((*p_u8)))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_u32[1]) ^ (unsigned char)(v1))) >> 2) & 255)], g_s32[3], 0xffffffffUL), t_s8[(((unsigned char)(0xdeadbeefUL))) & 3]);
    }
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((a0) ? (t_s32[(((signed char)(127) >> (((*p_u32)) & 7))) & 3]) : (5))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(32767) * (unsigned char)(t_u32[(((long)(v2) >> ((g_s16[1]) & 31))) & 3]))) >> 2) & 255)]) {
        for (i2 = 0; i2 < 3; i2++) {
            g_u16[3] = (unsigned short)(((unsigned short)(((unsigned short)(3) + (unsigned short)((*p_u16)))) - (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(a1) >= (signed char)(4660))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(0xdeadbeefUL) << ((128) & 31))) >> 2) & 255)])));
        }
    } else {
        (*p_u8) = (unsigned char)(f2(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(t_u16[(t_s32[(((long)(a2))) & 3]) & 3]) >> ((g_s16[0]) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(127) % ((unsigned char)(t_s8[(((unsigned long)(a0) != (long)(g_s16[3]))) & 3]) | 1))) >> 2) & 255)], f4(2, 0xffffU, ((signed char)(g_s8[0]) == (unsigned long)(0xffffffffUL))), f4(((unsigned short)(v0) - (unsigned short)(a0)), 300, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(2) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(0x12345UL) % ((unsigned char)(g_u16[0]) | 1))) >> 2) & 255)])));
    }
    (*p_u8) = (unsigned char)(g_u32[3]);
    return (unsigned char)(((unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((-(unsigned char)((*p_u32)))) >> 2) & 15) << 8) + (((unsigned short)(v2) >> 2) & 255)]) % ((unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)((*p_u16)) ^ (unsigned long)(0xdeadbeefUL))) >> 2) & 15) << 8) + (((unsigned short)(a1) >> 2) & 255)]) | 1)));
}

static long f9(unsigned char a0, short a1, unsigned char a2)
{
    short v0 = (short)5;
    signed char v1 = (signed char)7;
    long v2 = (long)0x12345UL;
    unsigned char i1, i2, i3, i4;
    g_u8[2] = (unsigned char)(f3(100, 32768, ((unsigned long)((*p_u16)) > (unsigned char)(g_u8[0]))));
    p_u32 = &t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_u8[0]) - (unsigned short)(g_s16[3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_s8[(((unsigned short)(t_u16[(((unsigned char)(t_s8[(a0) & 3]) >> ((t_s32[(((unsigned short)(a0) & (unsigned short)(v0))) & 3]) & 7))) & 3]) << ((0xdeadbeefUL) & 15))) & 3]) % ((unsigned short)(v0) | 1))) >> 2) & 255)]) & 3];
    a1 = (short)(v1);
    v1 = (signed char)((unsigned char)v1 & (unsigned char)(f1(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(v2))) >> 2) & 15) << 8) + (((unsigned short)(((long)(127) >> ((g_s8[0]) & 31))) >> 2) & 255)], f0(300, ((t_u8[(g_u16[1]) & 3]) ? (g_u32[2]) : ((*p_u16))), (*p_u32)), ((unsigned long)(g_s32[1]) + (unsigned long)(v1)))));
    a1 = (short)(f0(0, ((unsigned short)(t_s16[(a2) & 3]) ^ (unsigned short)(v2)), ((unsigned long)(g_s16[3]) >> ((g_s16[3]) & 31))));
    if (f2(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)((*p_u8)) | (unsigned char)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((0x80000000UL) ? (t_u16[(((unsigned long)(t_u32[(((unsigned long)(0xffffU) & (unsigned long)(g_s8[0]))) & 3]) | (unsigned long)(t_s8[(((unsigned short)(a1) & (unsigned short)(t_s32[(0x7fffffffUL) & 3]))) & 3]))) & 3]) : (g_u32[1]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(v0) | (unsigned short)(t_s8[((*p_u16)) & 3]))) >> 2) & 255)]) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(128) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)((*p_u32)) < (long)(v0))) >> 2) & 255)]) >> 2) & 255)]) & 3], ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(t_u32[(((unsigned char)(v0) / ((unsigned char)(a1) | 1))) & 3]) % ((unsigned short)(t_s32[(((unsigned short)(g_u32[1]) >> ((t_s32[(((short)(v2) > (unsigned long)(g_u16[3]))) & 3]) & 15))) & 3]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a1) == (unsigned long)(g_s8[3]))) >> 2) & 255)], 32768)) {
        p_u32 = &t_u32[(f4(300, ((unsigned long)(0x10000UL) << ((7) & 31)), 3)) & 3];
    } else {
        p_u16 = &t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((((*p_u8)) || (t_u16[(((unsigned short)(t_u8[(((short)(v2) >> ((g_s8[0]) & 15))) & 3]) / ((unsigned short)(v0) | 1))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_u16[(v2) & 3]) & (unsigned char)((*p_u16)))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)((-(unsigned long)(t_u8[(((unsigned char)(0xffffU) * (unsigned char)(t_u16[(3) & 3]))) & 3]))) >> 2) & 255)]) & 3];
    }
    return (long)(f1(((unsigned char)(32767) % ((unsigned char)(v1) | 1)), ((long)(a1)), f5((((*p_u8)) && (3)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((a2) ? (127) : ((*p_u8)))) >> 2) & 15) << 8) + (((unsigned short)(t_u8[(((unsigned short)(g_u8[2]) + (unsigned short)(128))) & 3]) >> 2) & 255)], 300)));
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

static void fz_table(void)
{
    unsigned short k;
    for (k = 0; k < 4096; k++) ((unsigned char *)0x00A000)[k] = (unsigned char)(k * 7 + (k >> 8) * 13);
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
        fz_res[j * 10 + 0] = (unsigned long)f0((long)fz_in[j][0], (long)fz_in[j][1], (unsigned char)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((long)fz_in[j][3], (long)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((short)fz_in[j][6], (short)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned short)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((signed char)fz_in[j][12], (unsigned short)fz_in[j][13], (unsigned long)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((long)fz_in[j][15], (long)fz_in[j][16], (unsigned short)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((short)fz_in[j][18], (unsigned char)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (signed char)fz_in[j][22], (unsigned char)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((unsigned short)fz_in[j][24], (short)fz_in[j][25], (short)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((unsigned char)fz_in[j][27], (short)fz_in[j][28], (unsigned char)fz_in[j][29]);
        fz_emp[j * 10 + 9] = fz_empreinte();
    }
    fz_fait = 0x5A;
}

void ngc_game_init(void)
{
    fz_fait = 0;
    fz_table();
    fz_run();
}

void ngc_game_tick(void)
{
}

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
    {0xeffaUL, 0xffff0a13UL, 0xffff9675UL, 0xb5fcUL, 0x66dUL, 0x1d270UL, 0x1f490UL, 0x4a42UL, 0xfc4bUL, 0x5e86UL, 0xea9cUL, 0xceb4UL, 0x93c8UL, 0xb8c3UL, 0x1acb8UL, 0x778fUL, 0x1dc1UL, 0x160UL, 0xffd2UL, 0x9446UL, 0xe386UL, 0xf8aUL, 0x4f44UL, 0x12b1UL, 0x7fff899bUL, 0x4c5eUL, 0x14c86UL, 0x18a8fUL, 0x7eebUL, 0x2784UL},
    {0x2cbfUL, 0x24aUL, 0xdead65bfUL, 0x4c74UL, 0x27d4UL, 0x1b79UL, 0xb9a8UL, 0xe1caUL, 0x10543UL, 0x1ce80UL, 0xdeadfdf3UL, 0xb081UL, 0x15beUL, 0x2f88UL, 0x4cdbUL, 0xffff7c6eUL, 0xd720UL, 0xffff0d5fUL, 0x7fff731dUL, 0xc119UL, 0x9e79UL, 0xffffec6fUL, 0xa702UL, 0xf382UL, 0x78cdUL, 0x7fff5fd1UL, 0xa10UL, 0xfa76UL, 0x8120UL, 0xecc0UL},
    {0xdead9e27UL, 0xba20UL, 0x816UL, 0xdeadb789UL, 0x7631UL, 0xffff6844UL, 0x1656UL, 0xa46fUL, 0x13f38UL, 0xc17eUL, 0x35UL, 0xf58UL, 0xf501UL, 0x217fUL, 0xb48cUL, 0x6ee8UL, 0xc487UL, 0x461aUL, 0xdeadfd1fUL, 0xdeadc3eaUL, 0xd07bUL, 0xd021UL, 0x3b6bUL, 0x800022a2UL, 0x1e952UL, 0x5bdUL, 0x6c5fUL, 0xffff61d6UL, 0xdead6608UL, 0x7fffa559UL},
    {0x17707UL, 0x1fb97UL, 0xffffeaeeUL, 0x80004501UL, 0xc66cUL, 0x4e16UL, 0x1e3fUL, 0x12cf6UL, 0x4eeeUL, 0x709eUL, 0xb50aUL, 0x1ad86UL, 0xf391UL, 0x9bc2UL, 0xffff56a8UL, 0x8000d3a9UL, 0x8ed9UL, 0x7fff1097UL, 0x9cbcUL, 0x80002f4dUL, 0x3426UL, 0xe5b6UL, 0xd842UL, 0xc72fUL, 0x45b0UL, 0xa445UL, 0xffffb866UL, 0xf643UL, 0x7fff1e90UL, 0x5b30UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x59604fbdUL, 0x75380c41UL, 0x1e2d87aeUL, 0x6e7c3deaUL, 0x12bb9d40UL, 0x5b32d211UL, 0x33ddf966UL, 0x1ec36f50UL, 0x4d5bb786UL, 0x33cd8e22UL, 0x39a5d921UL, 0xfce5a206UL, 0x828c9c19UL, 0x24d347d2UL, 0x287c3cUL, 0x288c9dfaUL, 0x971b404eUL, 0xd09cf2e5UL, 0xdd055a21UL, 0x996e90ffUL, 0x7d882219UL, 0x665a8d97UL, 0x76f60476UL, 0xb53094b0UL, 0xd95c0f05UL, 0xa0a7292UL, 0xca4a1714UL, 0xfb0a832aUL, 0x7b547262UL, 0x6cbc8f5bUL, 0xa742e3f2UL, 0x26cdd78dUL, 0xbd3f34aeUL, 0x9aa7e141UL, 0xafa976adUL, 0x5fc544f8UL, 0xe37baf2cUL, 0xfa770cfaUL, 0x4bc56217UL, 0xafbecca9UL, 0x251dd125UL, 0x80f849ceUL, 0xda6fd076UL, 0x7cd85678UL, 0x6df8c07UL, 0x6fa65e26UL, 0x1810f31aUL, 0x6b059c1bUL},
    {0x151a6a92UL, 0x20d19199UL, 0x3d8770a7UL, 0x38ddd91bUL, 0x18cca1caUL, 0xab303bf0UL, 0xa8d728c0UL, 0xc145aff3UL, 0xcb47dc7cUL, 0x9ccdec31UL, 0xa284dbd0UL, 0xc77a8e09UL, 0x862a19e9UL, 0xc41cf2f7UL, 0x4901eb0aUL, 0xd8b67615UL, 0x91059575UL, 0xf7eec0fdUL, 0xfe8e8614UL, 0xa3c910baUL, 0xf2aec451UL, 0x15015a48UL, 0x9457b85cUL, 0xe3d779acUL, 0xbe0fabd5UL, 0x3cdc44e2UL, 0x7874d9fbUL, 0xd402abcUL, 0x2ce0e372UL, 0xcf09d01bUL, 0x1945ce4dUL, 0x26336dbeUL, 0xdbd75aefUL, 0x1075cd58UL, 0x6c433cbdUL, 0xda0a4d57UL, 0xa08375c2UL, 0xb1ef788aUL, 0xfde4fbf5UL, 0x6614e32fUL, 0x66384121UL, 0x9d64e2b4UL, 0x5ab5a625UL, 0xe32f9c9cUL, 0xe124337UL, 0x81eeb889UL, 0xedcd5354UL, 0x33a97803UL},
    {0xdda01822UL, 0x59a30654UL, 0xb1cf5214UL, 0x67a43f90UL, 0xd6c4ed42UL, 0xb96dd058UL, 0x94343db5UL, 0x3c562da2UL, 0xf1077d73UL, 0x1a26c314UL, 0x81a2ab2aUL, 0x778c8978UL, 0xdd8e79c8UL, 0x6491728aUL, 0xf34cc079UL, 0x6b91a8fUL, 0x2dfa660cUL, 0xcd79c40bUL, 0xeacdfc32UL, 0x26a12a06UL, 0x8d9a9e6fUL, 0x87c98ad6UL, 0xc4bbfab6UL, 0x8db96ee0UL, 0x9664db8bUL, 0xb00c63a7UL, 0x60cfd6aUL, 0xd7e7e3aUL, 0x400972a7UL, 0x208eebf7UL, 0xc6b8fd46UL, 0x7e2e4a6aUL, 0xf4054da3UL, 0x8e084373UL, 0xf34709d2UL, 0x6f34f935UL, 0xa06e059aUL, 0x6111bd6bUL, 0xcbb42a03UL, 0x7a300bc3UL, 0x5e0c5323UL, 0x5b1e877dUL, 0xb220902UL, 0xb28f8e1aUL, 0xcf541f60UL, 0x4a2c5326UL, 0x9e76a119UL, 0x707a7a7fUL},
    {0xdd169828UL, 0x4cb9944aUL, 0xfccba952UL, 0xe8ad600UL, 0xc9eb0adaUL, 0xd28a2ab7UL, 0xf00c24fbUL, 0xb720f77bUL, 0x6a6d25b8UL, 0x21c48bddUL, 0x4f403384UL, 0x4e81a25bUL, 0x14cb4ca3UL, 0xfa2fbc57UL, 0x4e215ddaUL, 0x856b1a3aUL, 0x15c73f20UL, 0xda314efbUL, 0xefa2422UL, 0x345ff7f9UL, 0xf3b76488UL, 0xe1879ee8UL, 0x89e35623UL, 0x211693edUL, 0xa577b8f6UL, 0x2333616cUL, 0x36a80c35UL, 0xfc44e023UL, 0x1edb23c4UL, 0xe4668775UL, 0x8904ca1aUL, 0xb2b0d3a5UL, 0x40803ef2UL, 0xbebbd718UL, 0xf368093aUL, 0x5819538UL, 0x4b7be844UL, 0x63ad2d54UL, 0x2b98a337UL, 0xac1348dfUL, 0xa8169576UL, 0x3bbfab6fUL, 0xffe3c10cUL, 0x172294c9UL, 0xcc2525aeUL, 0x49637ee5UL, 0xc83f96cbUL, 0xfa2e296fUL},
};

static signed char f0(short a0, short a1, unsigned char a2);
static unsigned short f1(long a0, long a1, short a2);
static long f2(unsigned long a0, short a1, unsigned char a2);
static unsigned long f3(unsigned short a0, short a1, long a2);
static unsigned long f4(long a0, unsigned short a1, short a2);
static unsigned long f5(long a0, unsigned char a1, signed char a2);
static unsigned long f6(long a0, long a1, short a2);
static long f7(short a0, unsigned long a1, unsigned short a2);
static unsigned long f8(unsigned short a0, signed char a1, unsigned long a2);
static unsigned long f9(short a0, unsigned long a1, unsigned short a2);

static signed char f0(short a0, short a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)7;
    unsigned char i1, i2, i3, i4;
    a0 = (short)(((unsigned char)(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(127) != (unsigned char)(g_u16[1]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)((*p_u16)) <= (unsigned char)(g_u32[2]))) >> 2) & 255)]) & 3]) == (unsigned long)(((long)(g_s16[3]) >> ((a0) & 31)))));
    return (signed char)(v0);
}

static unsigned short f1(long a0, long a1, short a2)
{
    unsigned short v0 = (unsigned short)3;
    unsigned char i1, i2, i3, i4;
    a1 = (long)(((unsigned char)(((unsigned char)(t_u32[(((signed char)(g_s16[0]) == (short)(t_u16[(g_s16[0]) & 3]))) & 3]) << ((t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(v0))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u16[1]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a2) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_u8[1]) % ((unsigned short)(t_s32[((-(unsigned long)(a0))) & 3]) | 1))) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 255)]) & 3]) & 7)))));
    (*p_u32) = (unsigned long)(a0);
    if (((signed char)(g_u16[3]))) {
        a2 = (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(t_s8[(((unsigned long)(t_u32[(((short)(t_u16[(((unsigned char)(t_s8[(((unsigned char)(a1) > (unsigned char)(t_s16[(((unsigned char)(g_s8[1]) - (unsigned char)(32767))) & 3]))) & 3]) > (unsigned char)(0x7fffffffUL))) & 3]) == (unsigned char)(a2))) & 3]) & (unsigned long)(a0))) & 3]) ^ (unsigned short)(255))) >> 2) & 15) << 8) + (((unsigned short)(127) >> 2) & 255)]);
    } else {
        a2 = (short)(v0);
    }
    return (unsigned short)(((unsigned char)(a2) >> ((g_s32[1]) & 7)));
}

static long f2(unsigned long a0, short a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)256;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = (unsigned long)(((unsigned char)(((unsigned long)(g_u8[0]) >> ((2) & 31))) | (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(0x12345UL) % ((unsigned short)(v0) | 1))) >> 2) & 15) << 8) + (((unsigned short)(a0) >> 2) & 255)])));
    if (0xdeadbeefUL) {
        g_u16[0] = (unsigned short)(((unsigned short)(t_s32[((((*p_u32)) || (2))) & 3]) >> ((v0) & 15)));
    }
    return (long)(t_s16[(((unsigned char)(t_s32[(((unsigned short)((*p_u32)) + (unsigned short)(g_u16[1]))) & 3]) ^ (unsigned char)(a2))) & 3]);
}

static unsigned long f3(unsigned short a0, short a1, long a2)
{
    long v0 = (long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    if (a2 == 1) return 255;
    g_u16[3] = (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u8[(((unsigned long)(256) >> ((g_s16[2]) & 31))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((g_u8[3]) ? (0xffffffffUL) : (t_u32[(g_s32[1]) & 3]))) >> 2) & 255)]);
    if (((unsigned short)(t_u16[(t_s32[(a0) & 3]) & 3]) >> ((32767) & 15))) {
        g_s8[2] = (signed char)(((signed char)(((unsigned long)(0))) >> ((a1) & 7)));
    } else {
        a0 = (unsigned short)(((unsigned short)(((0xdeadbeefUL) ? (t_u32[(((signed char)(a2) > (short)(4660))) & 3]) : (t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(v0) + (unsigned long)(0x10000UL))) >> 2) & 255)]) & 3]))) >> ((v0) & 15)));
    }
    return (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u16[(((unsigned long)(a1) - (unsigned long)(g_u32[1]))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((7) && (t_u16[(g_u16[1]) & 3]))) >> 2) & 255)]);
}

static unsigned long f4(long a0, unsigned short a1, short a2)
{
    unsigned short v0 = (unsigned short)0x8000U;
    unsigned char i1, i2, i3, i4;
    a2 = (short)(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(0x12345UL) & (unsigned char)(v0))) >> 2) & 15) << 8) + (((unsigned short)(g_s32[3]) >> 2) & 255)]) & 3]);
    g_u8[2] = (unsigned char)(((((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(127))) >> 2) & 15) << 8) + (((unsigned short)(0xdeadbeefUL) >> 2) & 255)]) ? (((unsigned short)(0x12345UL) % ((unsigned short)(a0) | 1))) : (((signed char)((*p_u8))))));
    return (unsigned long)(((unsigned short)((*p_u16)) == (unsigned char)((*p_u32))));
}

static unsigned long f5(long a0, unsigned char a1, signed char a2)
{
    unsigned short v0 = (unsigned short)128;
    unsigned char i1, i2, i3, i4;
    if (a0 == 1) return a2;
    return (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((v0) || (t_s16[(((unsigned char)(g_u32[0]) + (unsigned char)(a0))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(t_s32[(((unsigned char)(t_s8[(g_u8[0]) & 3]) % ((unsigned char)(g_u32[3]) | 1))) & 3]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)((*p_u16)))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((v0) || (g_u16[3]))) >> 2) & 255)]);
}

static unsigned long f6(long a0, long a1, short a2)
{
    unsigned long v0 = (unsigned long)4660;
    unsigned char i1, i2, i3, i4;
    g_u32[1] = (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a2) + (unsigned char)(g_u32[3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_s32[3]) >> ((127) & 15))) >> 2) & 255)]);
    if (t_s16[(((unsigned char)(3) * (unsigned char)(v0))) & 3]) {
        (*p_u32) = (unsigned long)(((long)(((long)(127))) > (unsigned char)(((unsigned long)(3)))));
    }
    return (unsigned long)(t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s16[(((unsigned short)(t_u16[(((signed char)(4660) >> ((a0) & 7))) & 3]) | (unsigned short)(256))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_u8[3]) & (unsigned char)(a0))) >> 2) & 255)]) & 3]);
}

static long f7(short a0, unsigned long a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)32767;
    unsigned short v1 = (unsigned short)1;
    short v2 = (short)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    p_u8 = &t_u8[(((signed char)(g_u16[2]))) & 3];
    return (long)(((unsigned short)(((unsigned long)(0) >> ((0xffffffffUL) & 31))) % ((unsigned short)(((unsigned long)((*p_u32)) - (unsigned long)(g_u32[0]))) | 1)));
}

static unsigned long f8(unsigned short a0, signed char a1, unsigned long a2)
{
    long v0 = (long)0x10000UL;
    signed char v1 = (signed char)5;
    long v2 = (long)3;
    unsigned char i1, i2, i3, i4;
    a2 = (unsigned long)(t_s8[(t_u16[(((unsigned char)(a2) | (unsigned char)(g_s8[3]))) & 3]) & 3]);
    for (i1 = 0; i1 < 2; i1++) {
        t_u32[(((unsigned long)(g_s8[2]) & (unsigned long)(t_s8[((~(unsigned long)(g_u8[1]))) & 3]))) & 3] = (unsigned long)(((short)(f2(((unsigned char)(128) / ((unsigned char)(v0) | 1)), (!(unsigned short)(a1)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_s16[0]) * (unsigned short)(v0))) >> 2) & 15) << 8) + (((unsigned short)(a2) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(g_u16[2]) >> 2) & 255)]) & 3]) > (unsigned long)((*p_u8)))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_u16[(((unsigned long)(32767) & (unsigned long)(t_s16[(((unsigned long)((*p_u32)) - (unsigned long)(a0))) & 3]))) & 3]) % ((unsigned char)(t_u8[(((unsigned short)(v1) << ((v2) & 15))) & 3]) | 1))) >> 2) & 255)]))));
        if (((((short)((*p_u32)) == (unsigned long)(t_s32[(((0x12345UL) ? (t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s8[3]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u16[(((unsigned long)(32767) + (unsigned long)(t_u16[(((unsigned char)(0) / ((unsigned char)(t_u16[((~(unsigned char)((*p_u16)))) & 3]) | 1))) & 3]))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(256) >> 2) & 255)]) >> 2) & 255)]) & 3]) : (t_s16[(0x12345UL) & 3]))) & 3]))) || (((unsigned long)((*p_u16)) + (unsigned long)(v0))))) {
            a1 = (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(g_u32[3]))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(t_u32[(((unsigned char)(128) ^ (unsigned char)(v2))) & 3]))) >> 2) & 255)]);
            v1 = (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_s16[0]) / ((unsigned short)(t_u16[(((long)(0x8000U) <= (unsigned long)(v0))) & 3]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a0) != (unsigned char)(g_s16[0]))) >> 2) & 255)]);
            g_s32[0] = (long)(f0(((unsigned char)(0xdeadbeefUL) >> ((t_u8[(((unsigned long)(g_u32[3]) <= (unsigned char)(g_u16[2]))) & 3]) & 7)), 300, 7));
        } else {
            a1 = (signed char)(f2(f5(((t_s8[(((long)(g_s8[3]))) & 3]) || (0x80000000UL)), ((unsigned char)(g_u8[0]) | (unsigned char)(v1)), 3), v2, ((unsigned short)(0x7fffffffUL) % ((unsigned short)(t_u32[(((unsigned long)(g_u32[1]) + (unsigned long)(g_u32[1]))) & 3]) | 1))));
            t_s16[(((long)(g_s8[0]) > (unsigned char)(a2))) & 3] = (short)(((unsigned char)((~(unsigned short)(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(0xffffffffUL) >> ((t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((2) ? (32767) : (g_u16[1]))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)((*p_u16)))) >> 2) & 255)]) & 3]) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((v0) ? (g_u16[1]) : (a1))) >> 2) & 255)]) & 3]))) / ((unsigned char)(((unsigned long)(a1))) | 1)));
        }
    }
    v2 = (long)(f3(255, v1, 300));
    return (unsigned long)(f4(((unsigned char)((*p_u32))), 7, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(3) >> ((0x12345UL) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((0x10000UL) && (t_u32[(((unsigned long)(g_s32[0]) | (unsigned long)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(g_s8[3]) + (unsigned long)(t_u32[(((unsigned char)(t_s8[(t_u8[(t_u32[(((unsigned short)(a2) / ((unsigned short)(5) | 1))) & 3]) & 3]) & 3]) + (unsigned char)(0xdeadbeefUL))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(32767))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(g_u32[3]) >> 2) & 255)]) & 3]))) & 3]))) >> 2) & 255)]));
}

static unsigned long f9(short a0, unsigned long a1, unsigned short a2)
{
    signed char v0 = (signed char)0xffffffffUL;
    unsigned char v1 = (unsigned char)2;
    unsigned long v2 = (unsigned long)0;
    unsigned char i1, i2, i3, i4;
    g_u8[1] = (unsigned char)(((unsigned char)(((unsigned char)(0x80000000UL) | (unsigned char)((*p_u8)))) != (unsigned long)(((unsigned char)(g_s8[0]) & (unsigned char)(3)))));
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(a1) ^ (unsigned long)(a0))) >> 2) & 255)]) {
        t_u32[(((unsigned long)(v1) - (unsigned long)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(g_u8[2]) != (signed char)((*p_u8)))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a1) % ((unsigned char)(g_u32[2]) | 1))) >> 2) & 255)]) & 3]))) & 3] |= (unsigned long)(f4(((unsigned short)(v2) == (signed char)(256)), 32768, ((unsigned short)(g_u32[0]) >> ((v0) & 15))));
    } else {
        g_s32[2] = (long)((unsigned long)g_s32[2] & (unsigned long)((~(unsigned long)(((unsigned char)(v1) / ((unsigned char)((*p_u32)) | 1))))));
        v1 = (unsigned char)(f1(100, ((unsigned long)(v0) + (unsigned long)(g_s8[3])), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u8[(((unsigned long)((*p_u8)) << ((a0) & 31))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(g_u32[2]) << ((t_u8[(t_s8[(((long)(g_s32[2]) == (signed char)(0x8000U))) & 3]) & 3]) & 31))) >> 2) & 255)]));
    }
    for (i1 = 0; i1 < 1; i1++) {
        (void)f2(f2(((unsigned short)(t_s16[(a1) & 3]) / ((unsigned short)(a2) | 1)), 100, 32768), f2(t_u16[(f2(((unsigned short)(a0) | (unsigned short)((*p_u32))), 1, ((unsigned char)(g_u8[3]) - (unsigned char)(4660)))) & 3], (*p_u16), g_u16[3]), ((unsigned short)((*p_u16)) << ((g_s8[0]) & 15)));
        p_u8 = &t_u8[(((unsigned char)(g_u32[1]) - (unsigned char)(0x12345UL))) & 3];
    }
    g_u8[3] &= (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_s16[2]) << ((g_s8[1]) & 7))) >> 2) & 15) << 8) + (((unsigned short)(t_s8[(((signed char)(t_u32[(((unsigned long)(t_u16[(((unsigned short)(t_u16[(v0) & 3]) / ((unsigned short)(0x8000U) | 1))) & 3]) >> ((v2) & 31))) & 3]))) & 3]) >> 2) & 255)]);
    return (unsigned long)(f1(((unsigned short)(a2) / ((unsigned short)(t_s16[(((unsigned short)(a0) / ((unsigned short)(g_u16[2]) | 1))) & 3]) | 1)), ((unsigned long)(t_s8[(((signed char)(0x8000U) >> ((0x8000U) & 7))) & 3]) + (unsigned long)((*p_u8))), ((unsigned char)(g_u16[2]) >= (signed char)(t_u32[(a2) & 3]))));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((short)fz_in[j][0], (short)fz_in[j][1], (unsigned char)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((long)fz_in[j][3], (long)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (short)fz_in[j][7], (unsigned char)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((unsigned short)fz_in[j][9], (short)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((long)fz_in[j][12], (unsigned short)fz_in[j][13], (short)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((long)fz_in[j][15], (unsigned char)fz_in[j][16], (signed char)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((long)fz_in[j][18], (long)fz_in[j][19], (short)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((short)fz_in[j][21], (unsigned long)fz_in[j][22], (unsigned short)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((unsigned short)fz_in[j][24], (signed char)fz_in[j][25], (unsigned long)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((short)fz_in[j][27], (unsigned long)fz_in[j][28], (unsigned short)fz_in[j][29]);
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

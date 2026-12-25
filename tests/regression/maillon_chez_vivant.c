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
    {0x47dcUL, 0x2702UL, 0x52f5UL, 0x9e8dUL, 0x272fUL, 0xab73UL, 0xbe62UL, 0x3525UL, 0x7924UL, 0xa459UL, 0xffffe1b7UL, 0xdcf1UL, 0xdfa3UL, 0xffffb549UL, 0x7fff95f5UL, 0xc5a7UL, 0xf0cUL, 0x1a462UL, 0xfffff0faUL, 0xfffff22fUL, 0xcc22UL, 0x3ceUL, 0x183eUL, 0x50aeUL, 0x7fff2bd1UL, 0x17d6UL, 0x7efcUL, 0x7fff528cUL, 0x43ffUL, 0x7fff2247UL},
    {0xd971UL, 0x7fff0d09UL, 0x6cd6UL, 0xb2cbUL, 0x9ae5UL, 0x9543UL, 0xf5c6UL, 0x7425UL, 0x59bfUL, 0x1388aUL, 0x1598UL, 0x6077UL, 0x7643UL, 0x2b21UL, 0xe7a6UL, 0xae5fUL, 0x7811UL, 0x7fffd301UL, 0x13c0cUL, 0xdeadff17UL, 0x6cf8UL, 0x76deUL, 0x30cdUL, 0x822dUL, 0xda18UL, 0x9449UL, 0xdead344aUL, 0x873dUL, 0xf128UL, 0xf9cdUL},
    {0x4535UL, 0x7fff915aUL, 0x8bc6UL, 0xe5fUL, 0x6675UL, 0x1138UL, 0xbb53UL, 0xa69bUL, 0x5d5aUL, 0xbeb3UL, 0x575cUL, 0x694aUL, 0x40d0UL, 0x65fUL, 0x3f94UL, 0x7fff4369UL, 0x1c245UL, 0xffff53a1UL, 0x2008UL, 0xc829UL, 0xa142UL, 0xf18UL, 0xf185UL, 0x14c0UL, 0x61fbUL, 0x86e4UL, 0xbac0UL, 0xdead006bUL, 0xf286UL, 0x15c8UL},
    {0x7547UL, 0x3a4bUL, 0xfUL, 0x567cUL, 0xcac2UL, 0x35acUL, 0x8534UL, 0x1b8fdUL, 0x708dUL, 0xdbfaUL, 0x2779UL, 0x3885UL, 0xf696UL, 0xffff1b53UL, 0x52aaUL, 0x5b5UL, 0x870cUL, 0xf742UL, 0x3b18UL, 0x57eaUL, 0x26UL, 0x1196UL, 0x42b9UL, 0x8961UL, 0xe649UL, 0x6b64UL, 0x17fe9UL, 0xdb43UL, 0x645aUL, 0x5dbeUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xe6f841a9UL, 0x2e8fc8d0UL, 0x81e8a072UL, 0x83f388f4UL, 0x64a11347UL, 0x52ea0ff3UL, 0xd011117aUL, 0xdeaddd0dUL, 0x75a4f351UL, 0x6118d7f8UL, 0x9712224cUL, 0x66f379a1UL, 0x71648705UL, 0xeed8afadUL, 0x27f5d19aUL, 0xd75bdb78UL, 0x39903167UL, 0xf6814e26UL, 0x16a035a4UL, 0xb6f63e1dUL, 0x1dca59b0UL, 0xc241aad4UL, 0xd6e1d0e6UL, 0xebb4a8afUL, 0xa2d3d991UL, 0x5826cf3cUL, 0x2df4a765UL, 0xd813dd4UL, 0xd8b7a83aUL, 0x6de9d55bUL, 0xe6387298UL, 0xf4e0f794UL, 0x1d9d0f06UL, 0x465e172dUL, 0x8b25f68fUL, 0x29e27dafUL, 0xd1aa69f4UL, 0xc6027781UL, 0x27ba5b62UL, 0xe92b8da5UL, 0xea7785d9UL, 0x9f4f20e4UL, 0x37ad2e86UL, 0xfd451d26UL, 0x1a684ecaUL, 0xe0f9c3ccUL, 0x4207b5f4UL, 0xb116fe8eUL},
    {0x1baae958UL, 0x9b5c141fUL, 0xf842a24aUL, 0xf381c7caUL, 0xeb17f32eUL, 0x7a26a3e7UL, 0xce988b32UL, 0xe7d89c50UL, 0xce6ee493UL, 0xa6772166UL, 0x269f8ee5UL, 0x154652e7UL, 0x9048bb53UL, 0x85cff5d8UL, 0x3130985fUL, 0xe5dce3d3UL, 0x73ebfc47UL, 0x62347bb6UL, 0xc7af388cUL, 0xae16dd8aUL, 0x1110f774UL, 0x3ae3ca18UL, 0xd7730bcUL, 0xa2795fd2UL, 0x9d07bdfaUL, 0x442a639UL, 0x63bd980aUL, 0xfded97aaUL, 0xfe489b32UL, 0xf167fa00UL, 0x90bf2108UL, 0x59a5b7UL, 0x44a08203UL, 0xc58ebe18UL, 0xe93b317cUL, 0x41128311UL, 0x1dfc5ba8UL, 0x25640e5eUL, 0x9719f3a1UL, 0x304abbe3UL, 0x17cd6451UL, 0x94c9601cUL, 0xec3f9d98UL, 0xfc7e7a49UL, 0xe7dcd407UL, 0x36feb967UL, 0xe21d89ecUL, 0x467cccaeUL},
    {0x81910923UL, 0xd37e33b4UL, 0x98a475b4UL, 0x32c236edUL, 0x592f6e22UL, 0x1abcef7bUL, 0xecded4f2UL, 0xb80293cfUL, 0x81b57769UL, 0x1cb803a2UL, 0x56beeaa1UL, 0x9e98dc5dUL, 0xe127c480UL, 0xd2911f45UL, 0x61652a3aUL, 0x97d5eeabUL, 0x41a125dcUL, 0xf9e11b37UL, 0xac643e44UL, 0x78345b76UL, 0xcb3a85a4UL, 0x6f954fb4UL, 0xf8e6dceUL, 0xcb3c067bUL, 0xc230286dUL, 0xadd23953UL, 0x4257dd52UL, 0xce4669e7UL, 0x345f2211UL, 0x7568a060UL, 0x49d7383fUL, 0xb7d344a6UL, 0xedeb6f16UL, 0xda8633f3UL, 0x8cf03e88UL, 0x3a3719d8UL, 0x8874004eUL, 0x758a0b1aUL, 0xbee09a9fUL, 0xef5986bUL, 0x4bd35ebaUL, 0xc29af7cdUL, 0xdd5fd771UL, 0xb8f3c92cUL, 0xbb99124UL, 0xefbab96bUL, 0xb1e66865UL, 0x4ec31645UL},
    {0x55505d0fUL, 0xdb57a772UL, 0x11e9188dUL, 0xe89bd769UL, 0x16217513UL, 0x86383710UL, 0xb021876dUL, 0xefe069b9UL, 0x36d04235UL, 0x2efe2d92UL, 0x7338ec7dUL, 0x9a989ed5UL, 0x396dec90UL, 0x3a95800aUL, 0x8b298365UL, 0xf0bc9e9eUL, 0xd031684aUL, 0x260d204aUL, 0x842f5f54UL, 0xaf6ab45fUL, 0x28a0770aUL, 0x906d6f01UL, 0x6182ef5UL, 0x9d05b35cUL, 0x25a0876aUL, 0x7b35266dUL, 0x99b04718UL, 0x8c488d14UL, 0xb0945c8dUL, 0xb2235e2aUL, 0xf45f51a8UL, 0xd81e5587UL, 0x19509b68UL, 0x6383ee48UL, 0x2d559c90UL, 0xf8f1cf42UL, 0xf3f93e55UL, 0xeb559f73UL, 0x367eef86UL, 0x7adaf88fUL, 0xf3547ca1UL, 0x60d0d47cUL, 0xd2ddeef8UL, 0x8961a86aUL, 0xc213062eUL, 0xa9b9e4aUL, 0x663a6016UL, 0xb9472a3aUL},
};

static signed char f0(long a0, unsigned short a1, short a2);
static unsigned char f1(signed char a0, unsigned char a1, long a2);
static signed char f2(long a0, signed char a1, unsigned char a2);
static unsigned short f3(short a0, long a1, unsigned long a2);
static unsigned short f4(unsigned char a0, short a1, long a2);
static unsigned long f5(long a0, short a1, unsigned char a2);
static unsigned long f6(long a0, short a1, unsigned long a2);
static short f7(long a0, unsigned short a1, signed char a2);
static unsigned long f8(unsigned long a0, signed char a1, unsigned short a2);
static short f9(unsigned short a0, unsigned short a1, unsigned short a2);

static signed char f0(long a0, unsigned short a1, short a2)
{
    long v0 = (long)0x8000U;
    unsigned char i1, i2, i3, i4;
    a1 = (unsigned short)(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(t_u8[(((unsigned short)(g_s8[1]) / ((unsigned short)(5) | 1))) & 3]) << ((g_s8[3]) & 15))) >> 2) & 15) << 8) + (((unsigned short)(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u8[((((*p_u32)) ? (3) : (g_s32[1]))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(v0) % ((unsigned short)(0x10000UL) | 1))) >> 2) & 255)]) & 3]) >> 2) & 255)]) & 3]);
    if (a1) {
        g_s16[2] = (short)(((a1) ? (((unsigned short)(256) == (unsigned char)(a0))) : (v0)));
    }
    return (signed char)(((unsigned short)(a2) != (signed char)(g_s16[2])));
}

static unsigned char f1(signed char a0, unsigned char a1, long a2)
{
    unsigned char i1, i2, i3, i4;
    return (unsigned char)(((unsigned long)(128) + (unsigned long)((*p_u32))));
}

static signed char f2(long a0, signed char a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)0;
    unsigned char i1, i2, i3, i4;
    g_s8[0] = (signed char)(((unsigned char)(((unsigned char)(t_u16[(((unsigned char)(t_u8[(((short)(t_u8[(((0xdeadbeefUL) ? (256) : (0xffffffffUL))) & 3]))) & 3]) + (unsigned char)(0x12345UL))) & 3]) & (unsigned char)(0xffffffffUL))) == (long)(((long)((*p_u8))))));
    t_s32[(((signed char)(7) >> ((t_u8[(g_u8[1]) & 3]) & 7))) & 3] = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(v0) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(t_s8[(a1) & 3]) - (unsigned long)(0))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(0x7fffffffUL) >> ((a0) & 7))) >> 2) & 255)]);
    return (signed char)(((unsigned short)(127) - (unsigned short)(g_s16[1])));
}

static unsigned short f3(short a0, long a1, unsigned long a2)
{
    unsigned char i1, i2, i3, i4;
    return (unsigned short)(((unsigned short)((*p_u32)) << ((t_s16[(((unsigned long)(t_u16[(((signed char)(a0))) & 3]))) & 3]) & 15)));
}

static unsigned short f4(unsigned char a0, short a1, long a2)
{
    unsigned char i1, i2, i3, i4;
    return (unsigned short)(g_s32[2]);
}

static unsigned long f5(long a0, short a1, unsigned char a2)
{
    short v0 = (short)128;
    unsigned char i1, i2, i3, i4;
    a0 = (long)(((unsigned short)(a1) >= (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(a2) % ((unsigned short)(g_u8[1]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0xffffffffUL) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_u32[3]) == (short)(t_u8[(((unsigned long)((*p_u32)) >> ((t_s8[(a0) & 3]) & 31))) & 3]))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(v0) >> ((4660) & 7))) >> 2) & 255)]) >> 2) & 255)]) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(v0) - (unsigned long)(5))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(g_s32[1]) >> 2) & 255)])));
    v0 = (short)(((unsigned long)(((unsigned short)(a0) << ((t_s8[(((0x12345UL) ? (3) : (g_s32[1]))) & 3]) & 15))) >> ((0xdeadbeefUL) & 31)));
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(0xffffU) >> ((g_s16[2]) & 31))) >> 2) & 15) << 8) + (((unsigned short)(((long)(0x12345UL) > (unsigned char)(t_u16[(v0) & 3]))) >> 2) & 255)]) {
        a1 = (short)(0x12345UL);
    } else {
        a1 = (short)(((unsigned char)(0x8000U) + (unsigned char)(a2)));
    }
    return (unsigned long)(((unsigned short)(a1) + (unsigned short)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(v0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(1))) >> 2) & 255)]) & 3])));
}

static unsigned long f6(long a0, short a1, unsigned long a2)
{
    short v0 = (short)4660;
    unsigned char i1, i2, i3, i4;
    a1 = (short)(((((unsigned char)((*p_u8)))) ? (((unsigned char)(v0) != (long)(0x80000000UL))) : (((unsigned char)((*p_u32)) + (unsigned char)(0xdeadbeefUL)))));
    (*p_u16) = (unsigned short)(((unsigned char)(t_s32[(((unsigned short)(t_s8[(((a1) || (a0))) & 3]) & (unsigned short)(0x7fffffffUL))) & 3]) / ((unsigned char)(((unsigned short)(t_s8[(t_u16[(((unsigned short)(0) + (unsigned short)(g_u32[0]))) & 3]) & 3]))) | 1)));
    return (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u32[3]) >> 2) & 15) << 8) + (((unsigned short)(a0) >> 2) & 255)]);
}

static short f7(long a0, unsigned short a1, signed char a2)
{
    unsigned short v0 = (unsigned short)255;
    long v1 = (long)256;
    unsigned char v2 = (unsigned char)2;
    unsigned char i1, i2, i3, i4;
    t_u16[(f3(((signed char)(g_s8[3]) >> ((t_u16[((*p_u8)) & 3]) & 7)), 2, (*p_u32))) & 3] = (unsigned short)(f4(((unsigned short)(a2)), 32768, 200));
    v1 = (long)((unsigned long)v1 | (unsigned long)(((unsigned char)(((unsigned short)(g_s8[1]))) * (unsigned char)(((unsigned short)(v1))))));
    g_s16[2] = (short)((unsigned short)g_s16[2] | (unsigned short)(((short)(((unsigned long)(v2) >> ((g_u8[1]) & 31))) >> ((0xdeadbeefUL) & 15))));
    a0 = (long)(((unsigned long)(((unsigned short)(t_u8[(f1(g_s8[0], t_s8[(((unsigned short)((*p_u16)) * (unsigned short)(0x7fffffffUL))) & 3], ((g_s16[0]) || (a2)))) & 3]) << ((t_s8[(((long)(0x10000UL) >= (short)(255))) & 3]) & 15))) >> ((((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s8[2]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)((*p_u8)) ^ (unsigned long)(g_u16[0]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_u16[(((unsigned long)((*p_u8)) ^ (unsigned long)(a1))) & 3]) - (unsigned short)(a2))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u16)) >> 2) & 15) << 8) + (((unsigned short)((*p_u32)) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 255)]) & 31)));
    return (short)(((f3(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(t_s32[(((unsigned char)(a0) - (unsigned char)(t_u8[(((unsigned char)(g_s16[1]) + (unsigned char)(v1))) & 3]))) & 3]) / ((unsigned char)(0x8000U) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(v0))) >> 2) & 255)], 3, 300)) ? (((unsigned char)(0) + (unsigned char)(a0))) : (g_u8[3])));
}

static unsigned long f8(unsigned long a0, signed char a1, unsigned short a2)
{
    short v0 = (short)255;
    unsigned short v1 = (unsigned short)255;
    short v2 = (short)3;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        p_u32 = &t_u32[(((unsigned short)(v2))) & 3];
        a2 ^= (unsigned short)(((f5(300, 100, 3)) ? (((unsigned short)(g_u8[3]) << ((a2) & 15))) : (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((~(unsigned char)(127))) >> 2) & 15) << 8) + (((unsigned short)((*p_u8)) >> 2) & 255)])));
        a0 = (unsigned long)(((unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u32)) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u8[2]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(128) ^ (unsigned short)(g_s16[2]))) >> 2) & 255)]) >> 2) & 255)]) | (unsigned long)(((long)(0x8000U) >> ((0x10000UL) & 31)))));
    }
    p_u32 = &t_u32[(f0((*p_u8), g_u16[2], v2)) & 3];
    if (f6(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(g_s16[1]) | (unsigned long)(256))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_s8[3]) & (unsigned short)(0xffffffffUL))) >> 2) & 255)], ((signed char)(g_u32[1]) >> ((5) & 7)), 7)) {
        g_u8[0] = (unsigned char)(((long)(((signed char)(a0) <= (long)(v1)))));
        t_s8[(((unsigned short)((*p_u8)) % ((unsigned short)(g_s16[1]) | 1))) & 3] = (signed char)(((signed char)(((unsigned long)(t_s32[(t_s32[(f3((!(unsigned char)(g_s32[3])), ((unsigned long)(0x7fffffffUL)), g_s32[3])) & 3]) & 3]) + (unsigned long)(t_u32[(f0(2, ((long)(0) >> ((g_u16[2]) & 31)), 256)) & 3]))) < (unsigned short)(f1(1, 200, 3))));
        if (((((unsigned short)(v2))) ? (7) : (((unsigned long)(t_s8[((-(unsigned short)(a0))) & 3]) ^ (unsigned long)(t_s16[(((0x8000U) || (g_u8[3]))) & 3]))))) {
            a2 = (unsigned short)(((unsigned char)(((unsigned char)(g_u16[0]) % ((unsigned char)(v0) | 1))) & (unsigned char)(f0(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(0x12345UL) / ((unsigned short)(a1) | 1))) >> 2) & 15) << 8) + (((unsigned short)(3) >> 2) & 255)], 200, ((unsigned char)(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((127) ? (g_s16[1]) : (t_u32[(((unsigned short)(v1))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(t_u8[(((unsigned short)(a0) << ((t_u32[(((long)(g_u8[2]) >> ((4660) & 31))) & 3]) & 15))) & 3]) <= (short)(t_u16[(t_u8[(((unsigned char)((*p_u8)))) & 3]) & 3]))) >> 2) & 255)]) & 3]) | (unsigned char)((*p_u8)))))));
        } else {
            g_u16[1] = (unsigned short)(a2);
        }
    } else {
        if (((unsigned char)(f1(((unsigned char)(t_u8[(g_s32[0]) & 3]) | (unsigned char)(t_s16[(((unsigned long)((*p_u16)) >> ((g_u32[0]) & 31))) & 3])), 0, ((unsigned char)(3) ^ (unsigned char)(g_u16[0])))) * (unsigned char)(((long)(g_s8[0]))))) {
            v2 = (short)(((unsigned short)(f4(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(1) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(t_u32[(((unsigned short)(g_s32[2]) & (unsigned short)(v1))) & 3]) | (unsigned long)(g_u16[0]))) >> 2) & 255)], 100, ((unsigned char)(0x80000000UL) * (unsigned char)(g_s16[3])))) <= (long)(((unsigned short)(0xffffffffUL) & (unsigned short)(7)))));
        } else {
            g_s16[1] = (short)(((f0(t_s16[(((unsigned char)(0x7fffffffUL) | (unsigned char)(a1))) & 3], ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(v0) >> 2) & 15) << 8) + (((unsigned short)((*p_u8)) >> 2) & 255)], (*p_u16))) ? (((v0) ? (0xffffU) : (127))) : (((unsigned short)(g_u16[2]) * (unsigned short)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)((*p_u32)))) >> 2) & 15) << 8) + (((unsigned short)(t_u32[(((long)(128) >> (((*p_u16)) & 31))) & 3]) >> 2) & 255)]) & 3])))));
            v2 = (short)(((long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(v1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(v0) / ((unsigned short)(2) | 1))) >> 2) & 255)]) >> ((f4(((unsigned long)((*p_u16)) ^ (unsigned long)(t_u32[(g_u32[0]) & 3])), 7, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)((*p_u16)) >= (unsigned long)(127))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_s32[(((unsigned char)(5) + (unsigned char)(128))) & 3]) & (unsigned char)(0x8000U))) >> 2) & 255)])) & 31)));
        }
    }
    (void)f1(f0(200, 100, ((unsigned short)(7) * (unsigned short)(5))), ((signed char)(t_s16[(((unsigned char)(1) / ((unsigned char)(v1) | 1))) & 3]) >> ((v0) & 7)), g_s32[0]);
    a2 = (unsigned short)(((unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(v1) - (unsigned char)(g_s16[1]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)((*p_u8)) >> ((0x7fffffffUL) & 15))) >> 2) & 255)]) ^ (unsigned char)(f6(300, 7, 300))));
    return (unsigned long)((-(unsigned char)(((signed char)(t_s8[(t_u16[(0) & 3]) & 3])))));
}

static short f9(unsigned short a0, unsigned short a1, unsigned short a2)
{
    short v0 = (short)0xdeadbeefUL;
    unsigned short v1 = (unsigned short)128;
    unsigned char v2 = (unsigned char)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    v2 = (unsigned char)(f6(3, 100, 7));
    p_u8 = &t_u8[(t_s8[(((unsigned long)(t_s8[(1) & 3]) << ((t_s8[(((g_u32[1]) ? (a2) : (g_s16[3]))) & 3]) & 31))) & 3]) & 3];
    return (short)(f5((!(unsigned long)(v1)), 100, 100));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((long)fz_in[j][0], (unsigned short)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (unsigned char)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((long)fz_in[j][6], (signed char)fz_in[j][7], (unsigned char)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((short)fz_in[j][9], (long)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (short)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((long)fz_in[j][15], (short)fz_in[j][16], (unsigned char)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((long)fz_in[j][18], (short)fz_in[j][19], (unsigned long)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((long)fz_in[j][21], (unsigned short)fz_in[j][22], (signed char)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((unsigned long)fz_in[j][24], (signed char)fz_in[j][25], (unsigned short)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((unsigned short)fz_in[j][27], (unsigned short)fz_in[j][28], (unsigned short)fz_in[j][29]);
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

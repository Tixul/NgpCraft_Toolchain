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
    {0x55abUL, 0x15b6eUL, 0xad78UL, 0x2efaUL, 0x6f67UL, 0x500bUL, 0x6139UL, 0xdeadeec6UL, 0x80005dbbUL, 0xf22aUL, 0x9f69UL, 0x107d2UL, 0xe6d4UL, 0xdeadea1bUL, 0x6931UL, 0xffff75dbUL, 0x8f84UL, 0x11898UL, 0x5944UL, 0x2160UL, 0x8000e0ebUL, 0x24d7UL, 0xc52fUL, 0x1ffd2UL, 0xffff8e89UL, 0x1d1acUL, 0xc2b6UL, 0x61ecUL, 0xdead75a0UL, 0xa03aUL},
    {0x6ee8UL, 0xc19bUL, 0xd802UL, 0xd94dUL, 0x7fffed1fUL, 0x8000a0c4UL, 0x1f1aaUL, 0x9766UL, 0xfffffbccUL, 0xea44UL, 0xa030UL, 0xb55eUL, 0x7fff46f8UL, 0x3eb3UL, 0x2854UL, 0x8e1aUL, 0xe8d2UL, 0x1de13UL, 0x91c7UL, 0x1daccUL, 0x7df0UL, 0x5e95UL, 0xaf2dUL, 0x14a95UL, 0x9788UL, 0x7fff45dcUL, 0xe31UL, 0xffffaecbUL, 0xaa87UL, 0x6659UL},
    {0xe809UL, 0x947dUL, 0xa08dUL, 0x6bd3UL, 0x3eeeUL, 0xdbf0UL, 0xffff30e2UL, 0x8f37UL, 0x8000963fUL, 0xcaaUL, 0xa6a6UL, 0x18f05UL, 0xcec1UL, 0x9fd6UL, 0x8000bd95UL, 0x3aaaUL, 0xdeadab83UL, 0x5776UL, 0x82f0UL, 0x779UL, 0xc4efUL, 0xdead97b2UL, 0x80004d8cUL, 0x68fUL, 0x6deUL, 0xa2fUL, 0x2c5cUL, 0x4aa4UL, 0x5d2aUL, 0x7fff6a2dUL},
    {0xd0e9UL, 0x21fbUL, 0x1d23fUL, 0xffffc2beUL, 0x58cfUL, 0x715fUL, 0x7d80UL, 0x24f6UL, 0x13381UL, 0x11bd3UL, 0x5735UL, 0x7505UL, 0xc586UL, 0x83caUL, 0xdead4953UL, 0xa814UL, 0xbfd3UL, 0x6a38UL, 0xfd0bUL, 0x7041UL, 0xaaa3UL, 0xd080UL, 0xcabUL, 0x8e3aUL, 0x42e5UL, 0x96e0UL, 0xd7f9UL, 0xe08bUL, 0x1850fUL, 0xd026UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x90b45243UL, 0xf2d5eb09UL, 0x29e02698UL, 0xca23eddaUL, 0x3166d397UL, 0xffb60e20UL, 0xeec46c87UL, 0xc904d506UL, 0xf353c410UL, 0x98a1956eUL, 0x7497c4fbUL, 0xebea9403UL, 0x81e2e3cbUL, 0x49e01473UL, 0x5efa3373UL, 0x264471fcUL, 0x7a841ccaUL, 0x3a3b37cfUL, 0x6460097eUL, 0xd437f5eeUL, 0xa54fb228UL, 0x2cbfcedUL, 0xa68444edUL, 0x17741582UL, 0x17cfd1b4UL, 0x1e151d4cUL, 0xb63862aUL, 0x99e336b7UL, 0x72eeb02dUL, 0x79cf56cdUL, 0xa4c7a22eUL, 0x1ad5d93cUL, 0x135c7f6UL, 0xeeddf06fUL, 0xca538bf1UL, 0x373b52f6UL, 0x7a78218eUL, 0x39e378adUL, 0x3d5262acUL, 0x1f05900cUL, 0x5e7f3132UL, 0xc33c24c4UL, 0x4866a13fUL, 0x7b8f39a2UL, 0x25d47eb9UL, 0x32bb9c7cUL, 0x9e8b0038UL, 0xe2e712c0UL},
    {0x4fe0b67UL, 0x5f3d71feUL, 0x74706228UL, 0xbe34f8cbUL, 0x7f93b689UL, 0xeefa2e27UL, 0x3061d2aaUL, 0xfed78a6aUL, 0x3c1fce49UL, 0x655190dbUL, 0xe5b257ddUL, 0x8c85d571UL, 0xda09fd0dUL, 0x8fb70109UL, 0xf14d30abUL, 0xd4c6f758UL, 0xe06ae6cdUL, 0x13be7196UL, 0x1ccd0f01UL, 0x87a1ffc0UL, 0x519c5c33UL, 0x937ba434UL, 0xa1ed4895UL, 0xd04b460eUL, 0x6481046UL, 0x92beaa08UL, 0xe3656577UL, 0xa430107UL, 0x67683c38UL, 0x6a2cd388UL, 0x7847ecefUL, 0x217bf84UL, 0x52aac3f1UL, 0xef027b7eUL, 0x3bbcc71aUL, 0x34473fadUL, 0x891061UL, 0x6182f574UL, 0x53b0c68eUL, 0xa0c1b1fdUL, 0x5443aa88UL, 0x8cae555dUL, 0xea6f08c9UL, 0x4bb91c26UL, 0xc1a4feb3UL, 0x9797492dUL, 0xac6dec33UL, 0x2efaa4dcUL},
    {0x7df1fe72UL, 0xba76f95cUL, 0xb400320eUL, 0x6944755eUL, 0x8eb6ed87UL, 0x5e241390UL, 0x9f915633UL, 0x8a94593fUL, 0xd41abc60UL, 0x5fbb777fUL, 0x8d51f6ffUL, 0x9b6aa89eUL, 0x122157dfUL, 0x97d55e82UL, 0xdaaa5558UL, 0xb6bc9b41UL, 0x163c6d9UL, 0x181d23deUL, 0x3c647d47UL, 0x49841f84UL, 0xecda8f58UL, 0xfc33afdeUL, 0xa8f55a57UL, 0xff25f968UL, 0xab2ddcbcUL, 0x8c581c0fUL, 0xa19e518dUL, 0x7ffe5c89UL, 0xaf75ea5cUL, 0x8545b513UL, 0xc659b09eUL, 0x2ab2830eUL, 0x39e0838fUL, 0x1fe3ec0UL, 0x2068614eUL, 0xdeb4e249UL, 0x760a7d01UL, 0x451e482eUL, 0xcf68447cUL, 0x39b8e0d6UL, 0x9aa3430cUL, 0x98981e74UL, 0xa4b26385UL, 0x66dae279UL, 0x7b6c55bbUL, 0x7fc8a081UL, 0x8c0db38cUL, 0xe4e3d7f9UL},
    {0xf822f2f4UL, 0xbcdc4590UL, 0x35adc550UL, 0xc94d3659UL, 0x89751dabUL, 0xdc6f4c7fUL, 0x33694babUL, 0x3e1bf758UL, 0x302fc83dUL, 0xa7eb3d24UL, 0x7585e36aUL, 0x5d95d0b0UL, 0x29c53e99UL, 0x68373940UL, 0x794e34bUL, 0xa97aa75UL, 0x76b136d0UL, 0xbe34783bUL, 0x12436d9fUL, 0x78ad99ecUL, 0x176441fdUL, 0xae9a1092UL, 0x3ebeb429UL, 0x13a035f1UL, 0x6d600324UL, 0x6fd4d379UL, 0xb1ed6bdUL, 0xdcea56e5UL, 0x8bbd6397UL, 0xb9f4b88fUL, 0xad9581aeUL, 0x214a4d1fUL, 0xb9fff2a0UL, 0xd80333aaUL, 0xa4a83e0cUL, 0x89b2bf84UL, 0xe1eaafb7UL, 0x10ced9b3UL, 0xbc5a37d7UL, 0x96e0ded3UL, 0xe18ef45UL, 0x97061e93UL, 0x20e694edUL, 0x3119c90fUL, 0xcfff5dddUL, 0x1218c473UL, 0x948653ecUL, 0xee02a1faUL},
};

static unsigned long f0(signed char a0, unsigned long a1, unsigned char a2);
static unsigned long f1(signed char a0, unsigned char a1, unsigned char a2);
static signed char f2(unsigned short a0, long a1, short a2);
static unsigned char f3(long a0, signed char a1, short a2);
static unsigned short f4(unsigned short a0, signed char a1, short a2);
static unsigned long f5(long a0, signed char a1, long a2);
static unsigned char f6(unsigned char a0, signed char a1, long a2);
static long f7(unsigned short a0, unsigned char a1, short a2);
static unsigned long f8(unsigned char a0, unsigned char a1, unsigned short a2);
static short f9(short a0, unsigned short a1, unsigned char a2);

static unsigned long f0(signed char a0, unsigned long a1, unsigned char a2)
{
    short v0 = (short)32767;
    unsigned char i1, i2, i3, i4;
    return (unsigned long)((~(unsigned long)(7)));
}

static unsigned long f1(signed char a0, unsigned char a1, unsigned char a2)
{
    long v0 = (long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    a1 = (unsigned char)(g_s8[3]);
    return (unsigned long)(((unsigned char)(0x8000U) / ((unsigned char)(t_u32[(((unsigned long)(0xffffU))) & 3]) | 1)));
}

static signed char f2(unsigned short a0, long a1, short a2)
{
    long v0 = (long)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    if (a0 == 2) return 128;
    t_u16[(a1) & 3] = (unsigned short)(((g_u32[0]) ? (((unsigned long)(v0) - (unsigned long)((*p_u32)))) : (((unsigned long)(v0) - (unsigned long)(0xffffU)))));
    a1 = (long)(((unsigned char)(((short)(a0) >> ((0xdeadbeefUL) & 15))) % ((unsigned char)(g_s16[2]) | 1)));
    if (((unsigned short)(g_s16[0]) % ((unsigned short)(3) | 1))) {
        a1 = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u16)) >> 2) & 15) << 8) + (((unsigned short)(a0) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((t_s8[(((unsigned long)(a0) | (unsigned long)(t_s16[(((unsigned char)(0x8000U) % ((unsigned char)(t_s16[(((unsigned char)(0xffffffffUL) * (unsigned char)(g_s32[1]))) & 3]) | 1))) & 3]))) & 3]) && (a2))) >> 2) & 255)]);
    } else {
        a0 = (unsigned short)(((unsigned short)(((unsigned short)(a0) | (unsigned short)((*p_u8)))) / ((unsigned short)(a1) | 1)));
    }
    return (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(t_s8[(((signed char)(t_u32[(t_s32[(a1) & 3]) & 3]) <= (unsigned char)(g_u32[1]))) & 3]) != (unsigned long)(a0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(a2) << ((3) & 31))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(t_u32[(((unsigned char)(a1) | (unsigned char)(a1))) & 3]) >> 2) & 255)]);
}

static unsigned char f3(long a0, signed char a1, short a2)
{
    unsigned long v0 = (unsigned long)5;
    unsigned char i1, i2, i3, i4;
    if (a1 == 1) return t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u8)) >> 2) & 15) << 8) + (((unsigned short)(((long)(0xdeadbeefUL))) >> 2) & 255)]) & 3];
    (*p_u16) = (unsigned short)(((unsigned short)(((g_s16[3]) && (0xffffU))) / ((unsigned short)(((a0) ? (t_s16[(((unsigned long)(t_u16[(a1) & 3]) <= (unsigned long)(g_s16[0]))) & 3]) : (t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(7) & (unsigned short)(t_s8[(((unsigned long)(a2) >> ((a1) & 31))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(127) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a2) + (unsigned char)(3))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(g_s32[0]))) >> 2) & 15) << 8) + (((unsigned short)(a1) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(0x8000U) >> ((g_s16[3]) & 15))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((0x80000000UL) ? (g_s32[0]) : (t_s32[(((a0) ? (7) : (4660))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(g_s16[2]) << ((t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a2) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a0) >= (long)(a0))) >> 2) & 255)]) & 3]) & 31))) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 255)]) & 3]))) | 1)));
    (*p_u8) = (unsigned char)(((unsigned char)(g_s32[3]) - (unsigned char)(t_s16[(((unsigned short)(t_u16[(((unsigned long)(7) << ((0x7fffffffUL) & 31))) & 3]) >> ((2) & 15))) & 3])));
    if ((*p_u16)) {
        g_u32[0] = (unsigned long)(t_s32[(((unsigned short)(t_u32[(((unsigned short)(a0) << ((0xffffffffUL) & 15))) & 3]) & (unsigned short)(a2))) & 3]);
    }
    return (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(v0) != (unsigned long)(5))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)((*p_u8)) >> ((a1) & 15))) >> 2) & 255)]);
}

static unsigned short f4(unsigned short a0, signed char a1, short a2)
{
    long v0 = (long)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if (a1 == 1) return 0x7fffffffUL;
    (*p_u32) = (unsigned long)(0x10000UL);
    return (unsigned short)(((unsigned short)(a0)));
}

static unsigned long f5(long a0, signed char a1, long a2)
{
    signed char v0 = (signed char)7;
    unsigned char i1, i2, i3, i4;
    a1 = (signed char)(((((0x80000000UL) ? (3) : (t_u8[(((unsigned char)(t_u8[((-(unsigned long)(t_u16[(((t_u32[(((unsigned long)(t_s16[(a0) & 3]) >= (unsigned long)(a2))) & 3]) && (a2))) & 3]))) & 3]) << ((t_s8[(a2) & 3]) & 7))) & 3]))) || (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(a2) >> ((t_u8[(((long)(g_u16[2]))) & 3]) & 31))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(32767))) >> 2) & 255)])));
    g_u8[1] = (unsigned char)(((unsigned long)(((unsigned char)((*p_u8)) >> ((g_s16[0]) & 7))) - (unsigned long)((~(unsigned short)(t_u16[(((unsigned char)(t_s8[(((short)(g_s32[2]) >> ((t_u16[(((unsigned long)(g_s32[0]) + (unsigned long)(g_u16[2]))) & 3]) & 15))) & 3]) % ((unsigned char)(4660) | 1))) & 3])))));
    if (g_u8[2]) {
        g_u16[2] = (unsigned short)(((unsigned char)(((unsigned short)(0xffffffffUL) - (unsigned short)(0xffffffffUL))) % ((unsigned char)(((unsigned long)(g_s32[3]) - (unsigned long)(g_u32[2]))) | 1)));
    }
    return (unsigned long)(((unsigned long)((*p_u8)) >= (short)(3)));
}

static unsigned char f6(unsigned char a0, signed char a1, long a2)
{
    unsigned long v0 = (unsigned long)128;
    unsigned char i1, i2, i3, i4;
    if (g_u32[1]) {
        t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u8[1]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_u16[0]) - (unsigned char)(t_s16[(((g_u8[3]) ? ((*p_u8)) : (g_s16[1]))) & 3]))) >> 2) & 255)]) & 3] = (unsigned long)(((unsigned char)(((g_s8[0]) ? (g_u32[3]) : (t_u16[(((signed char)((*p_u16)) == (long)(255))) & 3]))) | (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(2) >> 2) & 15) << 8) + (((unsigned short)(v0) >> 2) & 255)])));
    } else {
    }
    return (unsigned char)(((short)(a2) > (unsigned short)(a2)));
}

static long f7(unsigned short a0, unsigned char a1, short a2)
{
    unsigned short v0 = (unsigned short)0;
    unsigned char v1 = (unsigned char)0x80000000UL;
    long v2 = (long)0;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        (*p_u16) = (unsigned short)(((unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(4660) >> ((3) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_u32[(((unsigned short)(a2))) & 3]) % ((unsigned short)(a1) | 1))) >> 2) & 255)]) << ((g_u32[0]) & 7)));
    }
    t_u32[(((unsigned long)(g_s32[1]) ^ (unsigned long)(256))) & 3] &= (unsigned long)(f6(2, ((unsigned char)(t_s32[(((unsigned long)(a1))) & 3]) % ((unsigned char)(t_s8[((*p_u32)) & 3]) | 1)), g_s32[0]));
    g_s32[2] = (long)(f4(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s16[0]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_u8[(((unsigned long)(g_u8[0]) + (unsigned long)(v0))) & 3]) >> ((127) & 15))) >> 2) & 255)], ((unsigned long)(1) + (unsigned long)(v2)), f3(200, 2, 0)));
    return (long)(f0(100, 0, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a1) >> 2) & 15) << 8) + (((unsigned short)((*p_u8)) >> 2) & 255)]));
}

static unsigned long f8(unsigned char a0, unsigned char a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)0xdeadbeefUL;
    signed char v1 = (signed char)0x80000000UL;
    short v2 = (short)4660;
    unsigned char i1, i2, i3, i4;
    (void)f1(((unsigned short)(g_s32[1]) % ((unsigned short)(0x10000UL) | 1)), f3(100, 100, ((short)(g_u16[2]) == (unsigned short)(g_s32[3]))), f4(1, 2, 7));
    (void)f2(((unsigned char)((*p_u16)) + (unsigned char)(v0)), ((127) ? (g_u8[1]) : (0x8000U)), f4(100, t_u8[(((long)(v2) >> (((*p_u8)) & 31))) & 3], 7));
    for (i1 = 0; i1 < 5; i1++) {
        g_s32[0] = (long)(((unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(v1) >> 2) & 15) << 8) + (((unsigned short)(0xffffffffUL) >> 2) & 255)]) / ((unsigned char)(((unsigned long)(4660) ^ (unsigned long)(0x12345UL))) | 1)));
        v1 = (signed char)(0x7fffffffUL);
        for (i2 = 0; i2 < 3; i2++) {
            g_s32[0] = (long)(((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(0x80000000UL) % ((unsigned short)(v2) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(v1) | (unsigned long)(g_s16[1]))) >> 2) & 255)]) * (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(v1) >> ((g_u16[1]) & 7))) >> 2) & 15) << 8) + (((unsigned short)(a2) >> 2) & 255)])));
            (*p_u8) = (unsigned char)(t_u8[(f2(((unsigned char)(v2) >> ((a0) & 7)), ((long)((*p_u16)) >= (signed char)(a0)), ((unsigned short)(v0) + (unsigned short)(a2)))) & 3]);
            (*p_u16) = (unsigned short)(((signed char)(f6(((unsigned short)(v0) % ((unsigned short)((*p_u32)) | 1)), ((v2) && (t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(7) ^ (unsigned long)(g_u32[3]))) >> 2) & 15) << 8) + (((unsigned short)(((short)(v2))) >> 2) & 255)]) & 3])), 7)) != (short)(((short)(a2) == (unsigned long)(g_s16[1])))));
        }
    }
    return (unsigned long)(((unsigned long)((-(unsigned short)(3)))));
}

static short f9(short a0, unsigned short a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)0x80000000UL;
    unsigned long v1 = (unsigned long)32767;
    short v2 = (short)32767;
    unsigned char i1, i2, i3, i4;
    if (f2(7, 0, ((128) || (a0)))) {
        a0 = (short)(f3(2, 100, g_u32[1]));
        t_s16[(f1(32768, ((a1) && (g_u8[3])), t_u16[(((unsigned char)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(a1) >> ((g_u8[2]) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(v1) << ((g_u16[1]) & 7))) >> 2) & 255)]) & 3]))) & 3])) & 3] = (short)((unsigned short)t_s16[(f1(32768, ((a1) && (g_u8[3])), t_u16[(((unsigned char)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(a1) >> ((g_u8[2]) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(v1) << ((g_u16[1]) & 7))) >> 2) & 255)]) & 3]))) & 3])) & 3] & (unsigned short)(f2(7, ((signed char)(g_u8[2]) == (signed char)(t_u32[((-(unsigned short)(v1))) & 3])), 200)));
        a0 = (short)((unsigned short)a0 | (unsigned short)(((unsigned long)(g_s16[2]) | (unsigned long)(((unsigned long)(0x12345UL) | (unsigned long)(127))))));
    } else {
        a2 = (unsigned char)(f0(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(t_u8[(((unsigned short)(0) - (unsigned short)(127))) & 3]) <= (signed char)(a1))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(v0) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_s32[(((unsigned long)(1) ^ (unsigned long)(a0))) & 3]) % ((unsigned short)((*p_u8)) | 1))) >> 2) & 255)]) >> 2) & 255)], 300, ((short)(7) == (short)((*p_u8)))));
    }
    v2 = (short)(((unsigned short)(((long)(g_u32[3]) >= (unsigned short)(7))) - (unsigned short)(((g_u8[1]) ? (t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(a0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_s8[(((unsigned long)(2) & (unsigned long)(t_u32[(((unsigned long)(a1))) & 3]))) & 3]) & (unsigned short)(v1))) >> 2) & 255)]) & 3]) : (v1)))));
    (*p_u8) = (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(t_s32[(((unsigned long)(v0) | (unsigned long)(t_u8[(((short)(255) >> ((v1) & 15))) & 3]))) & 3]) >> ((a0) & 31))) >> 2) & 15) << 8) + (((unsigned short)(g_s16[1]) >> 2) & 255)]);
    return (short)(f5(((signed char)(t_s32[(0xffffU) & 3]) >> ((a2) & 7)), ((unsigned char)(t_s32[((((*p_u32)) ? (g_u16[0]) : (t_s32[((!(unsigned short)(v2))) & 3]))) & 3]) << ((t_s32[(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(v1) ^ (unsigned char)(g_u16[3]))) >> 2) & 15) << 8) + (((unsigned short)(((t_u8[(0x10000UL) & 3]) ? (127) : (g_s16[1]))) >> 2) & 255)]) & 3]) & 3]) & 7)), 300));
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
        fz_res[j * 10 + 6] = (unsigned long)f6((unsigned char)fz_in[j][18], (signed char)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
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

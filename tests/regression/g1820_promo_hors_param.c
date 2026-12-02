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
    {0xa469UL, 0xcb37UL, 0x49c7UL, 0x1e7aUL, 0xffff1256UL, 0x3aaaUL, 0x2d8aUL, 0xf10aUL, 0x8eeUL, 0x6883UL, 0x2018UL, 0xffd3UL, 0x15b52UL, 0x768dUL, 0x77deUL, 0x7fffd0c9UL, 0xa863UL, 0x13b50UL, 0xdead26e2UL, 0xf119UL, 0x660eUL, 0x18260UL, 0xf2aUL, 0xf156UL},
    {0xa95aUL, 0x7d4UL, 0xfd5UL, 0xd4d5UL, 0xffff1be4UL, 0xdUL, 0xd687UL, 0x6236UL, 0x8000786fUL, 0xbd77UL, 0x61b4UL, 0x382dUL, 0x2645UL, 0xe3deUL, 0xb6c2UL, 0x385aUL, 0x8aa5UL, 0xad3dUL, 0xdead89cbUL, 0xfd59UL, 0xdead0b4dUL, 0x67dbUL, 0xffff9a3bUL, 0xdeadae03UL},
    {0xdeadd720UL, 0x2936UL, 0xdead9269UL, 0x19e8bUL, 0xe277UL, 0xa32eUL, 0xdead5c4eUL, 0x36bUL, 0x7fff3ff0UL, 0x9907UL, 0xffffd2faUL, 0xae8cUL, 0xdabdUL, 0x9db4UL, 0x7fff2c9fUL, 0xc115UL, 0x24f6UL, 0xea0fUL, 0x214cUL, 0xbd82UL, 0x18b9cUL, 0x126feUL, 0xffaaUL, 0x13c7UL},
    {0x9392UL, 0xb329UL, 0xae31UL, 0x19d2UL, 0x3c91UL, 0x1319UL, 0xd106UL, 0xdead49e1UL, 0xe6afUL, 0x19a64UL, 0xae6fUL, 0xe86eUL, 0x6f9dUL, 0x2577UL, 0x7444UL, 0x3761UL, 0x1ceadUL, 0xdead535fUL, 0xde9bUL, 0x3dafUL, 0x9411UL, 0xbd19UL, 0x4b90UL, 0x12e4UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x92572a86UL, 0xf7ece2cdUL, 0xf53a5e93UL, 0x47797b17UL, 0x92a82110UL, 0x2e2047f3UL, 0xd6f92326UL, 0xce7acde2UL, 0xf99671d1UL, 0xa9944c3UL, 0x5734fd0dUL, 0xe81e1862UL, 0xd88a9737UL, 0x3d0da327UL, 0xf98ef6bUL, 0x57885002UL, 0xdc9de890UL, 0xc7a81dd1UL, 0xf019b8e9UL, 0x7b2a112aUL, 0x90ab7c4bUL, 0xbaecc849UL, 0xab355d70UL, 0x9945fc1eUL, 0xcbd2f782UL, 0x16e1234dUL, 0x49e64a41UL, 0x2cc4d4e3UL, 0x3f092014UL, 0xab39f57UL, 0xf6c9b5c7UL, 0x22b1258bUL, 0xee304137UL, 0x3a0352cbUL, 0x5ec37adcUL, 0x72292733UL, 0x711c091eUL, 0x2f684263UL, 0x381813UL, 0x128ca2caUL, 0x6fbeb260UL, 0x838b6a4fUL, 0xa82a7eebUL, 0xa0b75e76UL, 0xbb280310UL, 0x9ddaf2fdUL, 0x4ea4c347UL, 0x76e6334aUL},
    {0xf062853bUL, 0xcc8c9df9UL, 0x394c8178UL, 0x23270f62UL, 0x3f9e7556UL, 0x710d85f7UL, 0xd83b8759UL, 0xe07d11b4UL, 0xe918bdddUL, 0x556002aUL, 0x38e6eb73UL, 0xed5b4b2eUL, 0xdca9f39aUL, 0x2e0b4dd8UL, 0x118fe425UL, 0x9072a1f3UL, 0xed4d965UL, 0xea933b8cUL, 0x1ab18194UL, 0xb67a82d9UL, 0xc73fbd8dUL, 0x1c20e412UL, 0xe724b8c4UL, 0xb252369aUL, 0xf0bb3b0eUL, 0xbef0cfceUL, 0xf7dd5c46UL, 0xf23bc274UL, 0xabc422UL, 0xf004ff70UL, 0x8f423452UL, 0xe5294215UL, 0x8c575fedUL, 0x92af4e1eUL, 0x8ce05fe8UL, 0x22235b55UL, 0x34fe1ac4UL, 0xcefb8859UL, 0xb5a37cbeUL, 0x724be837UL, 0xe50810bfUL, 0x11cf61c7UL, 0x21b1185cUL, 0xe2974cadUL, 0xa26f51fdUL, 0x953395eaUL, 0xfae756c9UL, 0x75b9b04bUL},
    {0x32e32888UL, 0x6d3f4944UL, 0x346d85a2UL, 0x23ef4d2cUL, 0x9d659b78UL, 0x9d2b2702UL, 0xee5ae37bUL, 0xa94b8c04UL, 0x9ba21de4UL, 0xfdda1b66UL, 0x9e1ea881UL, 0x12f7d687UL, 0xafe9826fUL, 0x84508c37UL, 0x5112d54eUL, 0x21915810UL, 0x681f50b9UL, 0x133262deUL, 0x1d18f178UL, 0x5ede316aUL, 0x3f399da5UL, 0x9bb9ca34UL, 0x1a469060UL, 0xfba87a8dUL, 0xecff2d59UL, 0xcdb91971UL, 0xe82882f9UL, 0x192334d6UL, 0x4435fdaeUL, 0xeae7ffc8UL, 0xb08ac933UL, 0x46db7539UL, 0x3e7be41UL, 0xf7c8c8deUL, 0x21bf205fUL, 0x19ec995fUL, 0x888e0f3bUL, 0x3623b043UL, 0xa1348e6bUL, 0xeb367b21UL, 0xf39988e9UL, 0x1819fc74UL, 0x25bdffd6UL, 0x3ab0efcUL, 0x7325f852UL, 0x3e6f92adUL, 0xdd190d59UL, 0x99272df6UL},
    {0xd62223bbUL, 0x7dd5cc13UL, 0xd6fe10e7UL, 0x64eb88ceUL, 0xa744e1a8UL, 0xfe05ef0cUL, 0x7dd12b93UL, 0x92d60311UL, 0xcfb2fb0fUL, 0x7225a991UL, 0xbec2e600UL, 0x13c49983UL, 0xf7c1fe82UL, 0xa3823636UL, 0x228cb228UL, 0x231698d1UL, 0x7df86159UL, 0xad1c5839UL, 0xc18fe762UL, 0x5feab2adUL, 0xd902baeaUL, 0x383595ebUL, 0x592dafb7UL, 0xdc3befabUL, 0x3634d67UL, 0x24ee216aUL, 0xc17862c1UL, 0x4a2cfa20UL, 0x405f5cb0UL, 0x37135c7dUL, 0x84c34038UL, 0xcd15d596UL, 0xf8ccb962UL, 0x59cf6cd5UL, 0xae1f4c13UL, 0x3b36b4acUL, 0xcb59f37aUL, 0x8b4d8533UL, 0x2d499510UL, 0x7908118cUL, 0xce0d7fc6UL, 0x9aaff53eUL, 0x8746af3fUL, 0x2bef6af1UL, 0xd39fa111UL, 0x12d910b9UL, 0x7dd3674aUL, 0x99783a4fUL},
};

static signed char f0(signed char a0, long a1, short a2);
static unsigned short f1(unsigned char a0, short a1, short a2);
static unsigned char f2(unsigned short a0, signed char a1, unsigned char a2);
static long f3(unsigned short a0, unsigned char a1, long a2);
static unsigned short f4(short a0, unsigned char a1, unsigned short a2);
static unsigned long f5(short a0, unsigned long a1, unsigned long a2);
static signed char f6(short a0, unsigned short a1, unsigned short a2);
static unsigned char f7(unsigned char a0, unsigned long a1, signed char a2);

static signed char f0(signed char a0, long a1, short a2)
{
    long v0 = (long)0x10000UL;
    long v1 = (long)0x8000U;
    signed char v2 = (signed char)0x8000U;
    unsigned char i1, i2, i3, i4;
    t_s8[(((unsigned long)(g_s16[0]) << ((0xffffU) & 31))) & 3] = (signed char)((((!(unsigned char)(((unsigned short)((*p_u16)) + (unsigned short)(1))))) && (((unsigned short)(g_u8[0]) | (unsigned short)(t_s32[(((unsigned long)(4660) | (unsigned long)(v1))) & 3])))));
    v0 = (long)((unsigned long)v0 - (unsigned long)((*p_u32)));
    if (((v1) || (t_u16[(((unsigned long)(t_u16[(((unsigned char)(0xffffU) & (unsigned char)((*p_u8)))) & 3]) != (signed char)(1))) & 3]))) {
        g_s32[0] = (long)(v1);
        a0 = (signed char)(((long)(((unsigned short)(((unsigned short)(t_s8[((-(unsigned long)(g_u8[1]))) & 3]) + (unsigned short)(g_s16[3]))) | (unsigned short)(((long)(a1) >> ((0x10000UL) & 31))))) >> ((((t_u8[(((unsigned long)((*p_u32)) + (unsigned long)((*p_u32)))) & 3]) && (((unsigned char)(g_u16[0]) & (unsigned char)(t_u16[(((v1) ? (t_s16[(3) & 3]) : (7))) & 3]))))) & 31)));
    } else {
        if (((unsigned short)(3) % ((unsigned short)(((unsigned char)(v0) - (unsigned char)(a0))) | 1))) {
            t_s16[(((long)(g_s16[1]))) & 3] = (short)((*p_u8));
            g_s32[0] = (long)(((((unsigned char)(((signed char)(2) >> ((g_u16[3]) & 7))) - (unsigned char)(((unsigned long)(g_u32[3]) + (unsigned long)(a2))))) || (((unsigned long)(4660) & (unsigned long)(((unsigned char)(v1) / ((unsigned char)(g_s32[0]) | 1)))))));
            a1 = (long)(((unsigned short)(((short)(((unsigned short)(0xffffU) | (unsigned short)(g_u16[0]))) < (long)(((unsigned short)(t_s8[(((unsigned char)(t_u16[(((unsigned char)(0x10000UL) + (unsigned char)(g_s16[2]))) & 3]) ^ (unsigned char)(256))) & 3]))))) << ((((unsigned short)(0xffffU) & (unsigned short)(((unsigned long)(g_s8[1]) | (unsigned long)(v2))))) & 15)));
        } else {
            t_u8[(((unsigned short)(g_u8[1]))) & 3] = (unsigned char)(((unsigned short)(0x7fffffffUL) << ((((long)(v1) != (unsigned long)(((unsigned short)(g_u16[1]) <= (long)(g_u32[2]))))) & 15)));
            v0 = (long)(((unsigned long)(a2)));
        }
        for (i2 = 0; i2 < 4; i2++) {
            (*p_u32) = (unsigned long)(v2);
            g_s8[0] = (signed char)(((unsigned long)(v1) | (unsigned long)(((signed char)(t_s32[(((unsigned char)((*p_u16)) * (unsigned char)((*p_u16)))) & 3]) < (unsigned short)(a0)))));
        }
    }
    g_s16[2] = (short)(((unsigned short)(((unsigned long)(t_s32[(((unsigned char)(t_s8[(((short)(0xffffU) >> ((v1) & 15))) & 3]) & (unsigned char)(g_s8[3]))) & 3]) & (unsigned long)(((unsigned char)(3) >> ((7) & 7)))))));
    return (signed char)(((short)(((long)(((unsigned short)((*p_u32)) > (unsigned short)(g_u8[1]))))) >> ((0xffffffffUL) & 15)));
}

static unsigned short f1(unsigned char a0, short a1, short a2)
{
    unsigned long v0 = (unsigned long)0xdeadbeefUL;
    signed char v1 = (signed char)7;
    unsigned char i1, i2, i3, i4;
    if (((unsigned short)(((long)((*p_u16)) >> ((g_s32[0]) & 31))) % ((unsigned short)(((unsigned short)(t_s8[(((long)(v0) <= (unsigned long)(a0))) & 3]))) | 1))) {
        for (i2 = 0; i2 < 3; i2++) {
            g_u32[0] = (unsigned long)(((signed char)(v1) >> (((~(unsigned short)(g_s8[0]))) & 7)));
            a0 = (unsigned char)(((unsigned long)(((long)(((unsigned long)(a0) & (unsigned long)(a0))))) - (unsigned long)(v1)));
        }
        if (((unsigned long)(((short)(127) >= (unsigned short)(v0))) << ((((short)(127) >> ((1) & 15))) & 31))) {
            t_u32[(((unsigned short)(0) + (unsigned short)(v1))) & 3] = (unsigned long)(((unsigned long)(((unsigned long)(((unsigned short)(g_s16[0]) % ((unsigned short)((*p_u16)) | 1))) & (unsigned long)(f0((*p_u16), 3, g_s16[2])))) ^ (unsigned long)(((signed char)(((signed char)(v1) >= (signed char)((*p_u16)))) != (unsigned short)(((signed char)((*p_u32)) >> ((g_s8[3]) & 7)))))));
            g_u8[3] = (unsigned char)(0x7fffffffUL);
            t_s16[(((unsigned short)(t_u32[(0x7fffffffUL) & 3]))) & 3] = (short)(((signed char)(a0) >> ((0x8000U) & 7)));
        } else {
            a0 = (unsigned char)(f0(g_s16[3], ((unsigned char)(g_s32[1])), f0(((unsigned short)(g_u32[0]) - (unsigned short)(t_s16[(v0) & 3])), ((long)(0x80000000UL) >> ((a2) & 31)), a2)));
        }
    } else {
        g_s8[2] = (signed char)(((unsigned char)(g_u32[2]) * (unsigned char)(a2)));
    }
    return (unsigned short)(128);
}

static unsigned char f2(unsigned short a0, signed char a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)256;
    long v1 = (long)256;
    signed char v2 = (signed char)0x80000000UL;
    unsigned char v3 = (unsigned char)2;
    unsigned char i1, i2, i3, i4;
    g_s32[1] = (long)((unsigned long)g_s32[1] + (unsigned long)(v3));
    g_s32[1] = (long)(((unsigned short)(g_s32[3])));
    for (i1 = 0; i1 < 2; i1++) {
        t_u8[(((unsigned long)(5) >> ((g_s16[0]) & 31))) & 3] = (unsigned char)(((short)(((unsigned short)(f1(t_u16[(((a0) ? (0xffffU) : (g_u8[3]))) & 3], (*p_u8), v1)) / ((unsigned short)(((unsigned short)(t_s16[(((short)(0x10000UL))) & 3]) != (unsigned long)((*p_u8)))) | 1))) > (signed char)(((((unsigned char)(v3) > (long)(v1))) ? (g_s32[1]) : (((short)(7) != (unsigned short)(t_s16[(((short)(g_u8[0]))) & 3])))))));
        (*p_u32) &= (unsigned long)(f0(((0x7fffffffUL) ? ((*p_u8)) : (0xffffffffUL)), ((unsigned char)(5) / ((unsigned char)(0x12345UL) | 1)), t_s16[(((short)(g_u8[3]) <= (unsigned short)(t_s32[(g_u16[1]) & 3]))) & 3]));
        a2 = (unsigned char)(((unsigned long)(((unsigned short)(((short)(a0) >> ((0xdeadbeefUL) & 15))) | (unsigned short)(((0xffffU) || (5))))) << ((((long)(a0) >> ((((unsigned char)((*p_u16)) << ((t_s16[((-(unsigned short)((*p_u32)))) & 3]) & 7))) & 31))) & 31)));
    }
    g_s8[3] = (signed char)((-(unsigned long)((*p_u16))));
    return (unsigned char)(((unsigned char)(((unsigned long)(((unsigned short)(32767) >> ((5) & 15))))) & (unsigned char)(((unsigned short)(((unsigned long)(v3) - (unsigned long)((*p_u8)))) >= (signed char)(g_u8[1])))));
}

static long f3(unsigned short a0, unsigned char a1, long a2)
{
    unsigned short v0 = (unsigned short)4660;
    unsigned short v1 = (unsigned short)0x10000UL;
    unsigned char i1, i2, i3, i4;
    g_u16[0] = (unsigned short)(((unsigned short)(((f2((*p_u32), a1, g_s16[1])) ? (0x80000000UL) : (g_u8[3])))));
    (void)f1(((unsigned char)(0xffffU) << (((*p_u16)) & 7)), ((short)((*p_u32)) >= (unsigned char)(v0)), ((unsigned char)(v0) - (unsigned char)(0xffffffffUL)));
    p_u16 = &t_u16[(((unsigned long)(v0) ^ (unsigned long)(a0))) & 3];
    g_s32[3] = (long)(f0(((unsigned short)(((long)(0x10000UL) >> ((4660) & 31))) ^ (unsigned short)((~(unsigned short)(3)))), ((unsigned char)(((unsigned long)(a2) + (unsigned long)(t_s32[(((g_s32[1]) ? (a2) : ((*p_u8)))) & 3]))) / ((unsigned char)(((unsigned long)(t_u32[(((unsigned char)(a2))) & 3]) - (unsigned long)(g_u16[2]))) | 1)), ((unsigned short)(g_u32[2]) & (unsigned short)(((unsigned long)(0xdeadbeefUL) >= (unsigned char)(1))))));
    a0 = (unsigned short)(((((256) ? (((a0) || (v1))) : (((unsigned long)(3) >> ((127) & 31))))) || (((unsigned long)(a0) & (unsigned long)((!(unsigned char)(g_s16[1])))))));
    if (((unsigned short)(t_s8[(((long)(g_s32[2]))) & 3]) / ((unsigned short)(a1) | 1))) {
        t_u32[(((short)(a1) >> ((0xdeadbeefUL) & 15))) & 3] += (unsigned long)(a2);
        p_u16 = &t_u16[(0xdeadbeefUL) & 3];
        a0 = (unsigned short)(((unsigned char)(((unsigned short)(((signed char)(t_u16[(((unsigned long)(v1) | (unsigned long)(t_u32[(((short)(a1))) & 3]))) & 3]))) > (short)(((unsigned char)(0xffffffffUL) / ((unsigned char)(a0) | 1))))) % ((unsigned char)(((unsigned char)((*p_u8)) >> ((0xffffU) & 7))) | 1)));
    } else {
        t_u8[(((unsigned char)(t_s32[(((a0) || (a1))) & 3]) * (unsigned char)(g_u32[1]))) & 3] = (unsigned char)(4660);
        v1 ^= (unsigned short)(((unsigned char)(((unsigned char)(g_u16[1]) & (unsigned char)(g_s16[2]))) | (unsigned char)(((unsigned short)((*p_u16)) | (unsigned short)(t_s16[(((unsigned char)(0x8000U) >> (((*p_u32)) & 7))) & 3])))));
    }
    return (long)(((((unsigned char)(((unsigned short)(0x8000U) * (unsigned short)((*p_u32)))) % ((unsigned char)(((g_u16[2]) ? (0x8000U) : (1))) | 1))) ? (((((unsigned long)(a1) >> ((t_s32[((*p_u8)) & 3]) & 31))) && (((unsigned short)(t_u8[(((unsigned long)(g_s16[1]) | (unsigned long)((*p_u32)))) & 3]) != (signed char)(32767))))) : (((((unsigned char)(0xffffffffUL) + (unsigned char)(128))) && (((unsigned char)(t_u8[(f0(a0, a0, a2)) & 3]) > (unsigned char)(128)))))));
}

static unsigned short f4(short a0, unsigned char a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)3;
    short v1 = (short)0x10000UL;
    unsigned char v2 = (unsigned char)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    v0 = (unsigned char)(5);
    for (i1 = 0; i1 < 3; i1++) {
        v1 = (short)(((unsigned short)(((((256) ? (1) : (v2))) || (((t_u32[(((t_s8[(((short)(t_u32[(0x80000000UL) & 3]) == (short)(127))) & 3]) ? (v0) : (t_s16[(((unsigned long)(t_u8[(((unsigned long)(g_s32[0]) - (unsigned long)(v0))) & 3]) != (unsigned long)(a1))) & 3]))) & 3]) || (a0))))) | (unsigned short)((*p_u32))));
        (*p_u16) = (unsigned short)(t_u32[(((unsigned long)(t_u8[(((unsigned long)(a2) & (unsigned long)(g_u32[3]))) & 3]) == (unsigned char)(g_s32[0]))) & 3]);
    }
    (*p_u16) = (unsigned short)(((unsigned char)(((unsigned char)(t_s8[(((unsigned char)(v1) * (unsigned char)(0xffffU))) & 3]) >> ((0xffffU) & 7))) + (unsigned char)(g_u32[2])));
    (void)f0(t_u8[(g_s8[1]) & 3], ((signed char)(v0)), ((unsigned long)(g_s8[0]) - (unsigned long)(127)));
    return (unsigned short)(f2(((unsigned long)(((short)(g_u16[2]) >> ((a2) & 15)))), ((unsigned short)(((unsigned short)((*p_u32)) * (unsigned short)(v2))) ^ (unsigned short)(0xffffU)), ((short)(((g_u32[3]) || ((*p_u16)))) >> ((((unsigned char)(t_u16[(((unsigned short)(t_s16[(((unsigned long)(g_s32[2]) << ((v2) & 31))) & 3]))) & 3]) | (unsigned char)(32767))) & 15))));
}

static unsigned long f5(short a0, unsigned long a1, unsigned long a2)
{
    signed char v0 = (signed char)0x7fffffffUL;
    long v1 = (long)2;
    signed char v2 = (signed char)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        v2 = (signed char)(((short)(((((unsigned char)(0x7fffffffUL) ^ (unsigned char)((*p_u16)))) ? (((unsigned long)(v2) >> ((256) & 31))) : (((unsigned long)(0xffffffffUL) < (short)(a1)))))));
        t_s16[(((long)(a2))) & 3] = (short)(((signed char)(4660) >> ((((long)(((unsigned char)((*p_u8)) - (unsigned char)((*p_u16)))) < (unsigned char)(g_u32[2]))) & 7)));
        a0 = (short)(((unsigned short)(((short)(((unsigned short)(v0) | (unsigned short)(g_s8[2]))) != (unsigned long)(((unsigned short)(g_s32[2]) ^ (unsigned short)((*p_u16)))))) & (unsigned short)(((unsigned char)(((unsigned long)((*p_u8)) - (unsigned long)(v1))) & (unsigned char)(((unsigned short)(v0) << ((t_u16[(g_s8[1]) & 3]) & 15)))))));
    }
    (void)f4(g_u32[0], ((g_s8[3]) ? ((*p_u8)) : (128)), ((g_s16[2]) || (g_u16[0])));
    return (unsigned long)(((((unsigned short)(1) * (unsigned short)(((unsigned char)(t_u8[(((unsigned char)(3) - (unsigned char)(g_s32[0]))) & 3]) << ((0x7fffffffUL) & 7))))) ? (((short)(((unsigned long)(g_u32[0]) ^ (unsigned long)(v1))))) : (((((unsigned short)(0xdeadbeefUL) & (unsigned short)(g_u16[0]))) || (((unsigned char)((*p_u32)) / ((unsigned char)(v2) | 1)))))));
}

static signed char f6(short a0, unsigned short a1, unsigned short a2)
{
    signed char v0 = (signed char)1;
    short v1 = (short)0x80000000UL;
    short v2 = (short)0;
    long v3 = (long)128;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
        p_u16 = &t_u16[(((unsigned long)(t_s32[(t_u32[(1) & 3]) & 3]) ^ (unsigned long)(g_u8[2]))) & 3];
        a2 ^= (unsigned short)(((unsigned short)(((unsigned short)(a2) & (unsigned short)(v0))) % ((unsigned short)(((unsigned long)(v3) ^ (unsigned long)(v2))) | 1)));
        (void)f5(((unsigned long)(v1) - (unsigned long)(t_u16[(f4(v0, (*p_u16), g_u8[0])) & 3])), g_s16[0], 0xffffffffUL);
    }
    g_s32[0] = (long)(g_s8[3]);
    return (signed char)(((unsigned short)(128) >> ((((((unsigned long)(t_s32[(((unsigned long)(g_u8[0]) | (unsigned long)(v2))) & 3]) >> ((g_s16[0]) & 31))) || (((unsigned long)(g_u16[1]) - (unsigned long)(t_u32[(((unsigned char)(255))) & 3]))))) & 15)));
}

static unsigned char f7(unsigned char a0, unsigned long a1, signed char a2)
{
    short v0 = (short)7;
    unsigned char i1, i2, i3, i4;
    if (t_u8[(((unsigned short)((*p_u32)) - (unsigned short)(0x80000000UL))) & 3]) {
        a0 |= (unsigned char)(((unsigned long)(((long)(t_s16[((~(unsigned char)(v0))) & 3]) >> ((g_s16[3]) & 31))) >= (short)(((t_u32[(a1) & 3]) ? (t_s32[(((long)(0x8000U) >> ((v0) & 31))) & 3]) : (0x80000000UL)))));
    } else {
        for (i2 = 0; i2 < 4; i2++) {
            (*p_u32) = (unsigned long)(f6(((unsigned char)(((unsigned short)((*p_u32)) > (unsigned long)(a2))) ^ (unsigned char)(((unsigned char)(4660) >> (((*p_u16)) & 7)))), ((unsigned long)(((unsigned char)(a1) * (unsigned char)(0xdeadbeefUL))) >= (short)(((0) && (g_s32[3])))), ((signed char)(((unsigned long)(g_u16[1]) >> ((g_s16[1]) & 31))) >> ((((unsigned char)((*p_u32)) >> ((a2) & 7))) & 7))));
        }
        if (((unsigned char)(f5(g_s8[2], g_u8[3], g_s32[0])) | (unsigned char)((*p_u16)))) {
            g_u32[0] = (unsigned long)(((unsigned short)((*p_u8)) == (unsigned long)(((short)(((unsigned short)(0xdeadbeefUL) / ((unsigned short)(g_u8[2]) | 1)))))));
            t_s16[(((short)(t_u8[(((long)(t_u8[(((unsigned char)(a2) & (unsigned char)(127))) & 3]) >> ((a0) & 31))) & 3]))) & 3] = (short)(((((short)(g_s16[1]) >> ((((signed char)(t_s16[(g_u32[0]) & 3]) > (signed char)(g_u32[3]))) & 15))) ? (0x10000UL) : (((g_u32[2]) && (((unsigned long)(g_u32[3])))))));
        } else {
            g_u16[3] = (unsigned short)(1);
        }
    }
    p_u32 = &t_u32[(((signed char)((*p_u32)))) & 3];
    return (unsigned char)(((((unsigned short)(((signed char)(g_u32[1]))) | (unsigned short)(((unsigned long)(t_s32[(3) & 3]) ^ (unsigned long)(g_u32[0]))))) || (((unsigned short)(a2) % ((unsigned short)(((long)(a2) >> ((t_u32[(((unsigned char)(256) / ((unsigned char)(v0) | 1))) & 3]) & 31))) | 1)))));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((signed char)fz_in[j][0], (long)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned char)fz_in[j][3], (short)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte(); if (j == 0) break;
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (signed char)fz_in[j][7], (unsigned char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned short)fz_in[j][9], (unsigned char)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((short)fz_in[j][12], (unsigned char)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((short)fz_in[j][15], (unsigned long)fz_in[j][16], (unsigned long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((short)fz_in[j][18], (unsigned short)fz_in[j][19], (unsigned short)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (unsigned long)fz_in[j][22], (signed char)fz_in[j][23]);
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

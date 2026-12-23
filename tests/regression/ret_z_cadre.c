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
    {0x486fUL, 0x9e8aUL, 0x7c97UL, 0x40aeUL, 0xac74UL, 0x1556aUL, 0x1e960UL, 0x104c9UL, 0x18af8UL, 0x83f7UL, 0xc7bfUL, 0x1d961UL, 0xb56dUL, 0x5389UL, 0x14df2UL, 0x4f2dUL, 0x80009520UL, 0x1f6bcUL, 0xbf0fUL, 0xabe8UL, 0x7ca5UL, 0x968cUL, 0xf767UL, 0xc12UL},
    {0xa459UL, 0x5d18UL, 0xdd2fUL, 0xdeadd657UL, 0x5e90UL, 0x1855UL, 0x1673UL, 0x36b9UL, 0x41eUL, 0xf096UL, 0xfb4bUL, 0x9bc5UL, 0x7fff19abUL, 0x8000f3d3UL, 0xf49UL, 0x7fffcc54UL, 0x67ddUL, 0x721fUL, 0xae85UL, 0x5573UL, 0xffffca20UL, 0x5d8bUL, 0xdead2089UL, 0x922cUL},
    {0x8000ac8fUL, 0x6208UL, 0x8000112dUL, 0x67bbUL, 0xabe7UL, 0x8000ae09UL, 0x7b74UL, 0x5f90UL, 0x33e5UL, 0x1a70cUL, 0x63ebUL, 0x176d0UL, 0x800052edUL, 0xf994UL, 0xc88dUL, 0x3f14UL, 0x7fff0f09UL, 0xfd64UL, 0x1c09UL, 0x92b4UL, 0x7fffc765UL, 0x378dUL, 0x3de7UL, 0xffff287aUL},
    {0x8b32UL, 0x7fff59e3UL, 0x15d0UL, 0x9b0eUL, 0xffff972aUL, 0x7fffe0a3UL, 0xfd43UL, 0x80004de1UL, 0xd281UL, 0x5e07UL, 0xffffc279UL, 0x7eb8UL, 0xfffff733UL, 0xab70UL, 0x12a87UL, 0xa15bUL, 0x17315UL, 0x9cb0UL, 0x25fbUL, 0x79c0UL, 0xa766UL, 0x80001a0cUL, 0xb90fUL, 0x3bf3UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x4a893201UL, 0x20f5e7ebUL, 0x8d1bb248UL, 0x548a69bfUL, 0x128e642UL, 0xd82ef78UL, 0x72c22680UL, 0xe3ec133bUL, 0x3f39bfa9UL, 0x6756b1b0UL, 0xeebb1b70UL, 0xa38879eUL, 0xee69a2f0UL, 0x9c16f585UL, 0x9a793eeeUL, 0x3865e6bbUL, 0x1f882c13UL, 0xe2bec65aUL, 0x999456b3UL, 0x63dab10dUL, 0x57b0c4e1UL, 0xeb3faf9cUL, 0x2c401dUL, 0xc45fe306UL, 0xef934d8fUL, 0x799ecf2UL, 0xc1d47e24UL, 0xc60ae57UL, 0x40e08fecUL, 0xccfa4b2dUL, 0xa6ca6a86UL, 0xcc986712UL, 0xd2905503UL, 0x9b92a28bUL, 0xcc53caf0UL, 0xad34f032UL, 0x8969e238UL, 0x134d0685UL, 0xd0d27f2UL, 0x353de669UL, 0xdcf718b2UL, 0x421e47b4UL, 0x87944003UL, 0x8e1d168UL, 0x5fc850adUL, 0xb430101UL, 0x7477f1ccUL, 0x2ed9b766UL},
    {0xc9f768ceUL, 0x8a904e7cUL, 0x4378ebf6UL, 0xcc0b8913UL, 0xe496c08cUL, 0xf3c7dd84UL, 0xc6b6a523UL, 0x161146efUL, 0x15f56ea9UL, 0xa7ec29feUL, 0xa6bfdb5eUL, 0x90ae8e77UL, 0x325a745fUL, 0x4975ba69UL, 0xcb2e855aUL, 0x9fabf0e5UL, 0xfc5a59deUL, 0xb60e6c43UL, 0xa914df64UL, 0x7092aa5eUL, 0xcdd32ba0UL, 0x6e62806UL, 0xccabb80fUL, 0xbe57fe6fUL, 0xaf62f18UL, 0xf3713c45UL, 0x939ee763UL, 0x29b6c5ecUL, 0xebc87a3cUL, 0x9cba698cUL, 0x87551961UL, 0xf9fc185dUL, 0x5a5fabd3UL, 0xcb800911UL, 0xf9d75b22UL, 0x76eb3365UL, 0x20d131e0UL, 0x7a374ddaUL, 0x727b0280UL, 0x852aaf1eUL, 0x8513f33bUL, 0xfa203ff6UL, 0xca5a07f1UL, 0xef78bceUL, 0xb8477e85UL, 0x9d633bfaUL, 0x80088795UL, 0xa89fe92cUL},
    {0xb3f2322bUL, 0xe08b907cUL, 0x52c860beUL, 0xd15076bfUL, 0x983b99a6UL, 0x35756291UL, 0xf7afa942UL, 0x10e8b9cUL, 0xd5b0e2bbUL, 0x9e3ce36dUL, 0xbfa1d15aUL, 0x32722a12UL, 0x3ad97b11UL, 0x782ae475UL, 0xa21f2c8eUL, 0x8a850c18UL, 0x4274a7fUL, 0xa9f9bdd5UL, 0xe0fbc918UL, 0xc60ae9ebUL, 0xa2d90e04UL, 0xdd2eee5bUL, 0x4f6df45fUL, 0xe2de6adcUL, 0x7d24a2afUL, 0xadbc3a70UL, 0x11e49aafUL, 0xd65344f7UL, 0x91d08c2bUL, 0xcfcf2651UL, 0xef7e1655UL, 0x88c84706UL, 0x3208dcc5UL, 0xf273bf2bUL, 0xa73d0103UL, 0xe42c900fUL, 0x149d688aUL, 0x8234cd1UL, 0x5aa9a0dfUL, 0xfb0cde14UL, 0xe4b84ed4UL, 0x5f9d927cUL, 0xba2b4861UL, 0xc4636806UL, 0x6a8448aaUL, 0x15da841fUL, 0xf840ddacUL, 0x22b95f94UL},
    {0xa15b13eUL, 0xd85c17f6UL, 0xf0f33bc1UL, 0x2ab395a4UL, 0x972e3809UL, 0xba62a8caUL, 0x90077161UL, 0x11bd1591UL, 0xc3b097e4UL, 0x12b0dd34UL, 0x21cf2261UL, 0x485344d1UL, 0x1b16626dUL, 0xe173aae8UL, 0x419c5d09UL, 0xfb2ed3deUL, 0xad694592UL, 0xe366b7b8UL, 0x77a22cd8UL, 0xdb1ec090UL, 0x431b8324UL, 0x3e918370UL, 0x7ba0eb2fUL, 0x8c54c36bUL, 0xecb947b3UL, 0x2759758cUL, 0xce63d217UL, 0xcdd68c47UL, 0x838b77dUL, 0xf38ae006UL, 0x240fd47bUL, 0x61dbbeb1UL, 0x95f83ffUL, 0xea0648c7UL, 0xe734dffaUL, 0x789ad2e1UL, 0x90279823UL, 0x180bacceUL, 0x8c972789UL, 0xaef2b27aUL, 0x63064c97UL, 0x280fa84bUL, 0xadef7c1UL, 0x1c39eda1UL, 0xccf50fb7UL, 0x6bf78139UL, 0x50adb422UL, 0x833c5dcdUL},
};

static unsigned long f0(unsigned short a0, short a1, unsigned short a2);
static unsigned char f1(unsigned short a0, unsigned long a1, long a2);
static unsigned long f2(unsigned long a0, unsigned char a1, unsigned long a2);
static unsigned long f3(short a0, unsigned char a1, short a2);
static short f4(unsigned long a0, unsigned long a1, signed char a2);
static short f5(long a0, signed char a1, unsigned long a2);
static unsigned short f6(signed char a0, short a1, unsigned short a2);
static unsigned short f7(unsigned char a0, unsigned char a1, unsigned short a2);

static unsigned long f0(unsigned short a0, short a1, unsigned short a2)
{
    signed char v0 = (signed char)128;
    long v1 = (long)0xffffU;
    unsigned char i1, i2, i3, i4;
    a1 = (short)(t_s32[(((short)(g_u16[0]))) & 3]);
    g_u8[0] -= (unsigned char)(((signed char)(g_s16[1]) != (short)(g_s8[1])));
    if (((v1) && (((signed char)(v1) > (long)(a1))))) {
        p_u8 = &t_u8[(((long)(a1))) & 3];
    } else {
        v1 = (long)(0xffffffffUL);
        a1 = (short)(((unsigned char)(((signed char)(((unsigned char)(v1) / ((unsigned char)(4660) | 1))) == (unsigned long)(((unsigned char)(t_u32[(((a0) && (v1))) & 3]) - (unsigned char)((*p_u8)))))) | (unsigned char)(t_u32[(((short)(128))) & 3])));
    }
    if (((unsigned char)(((unsigned short)(g_u8[2]) + (unsigned short)(a0))) | (unsigned char)((-(unsigned long)(4660))))) {
        t_u32[(((unsigned char)(0xdeadbeefUL) == (short)(t_u32[(((signed char)(t_u32[(((long)((*p_u32)) >> ((g_s16[1]) & 31))) & 3]))) & 3]))) & 3] = (unsigned long)(2);
        t_u8[(((unsigned short)(v0) / ((unsigned short)(5) | 1))) & 3] = (unsigned char)(((unsigned char)(a0) == (signed char)(((long)(((unsigned char)(g_s16[0]) << ((t_u16[(((unsigned char)(t_s32[(((unsigned short)(t_s32[(((unsigned char)(t_u32[((!(unsigned short)(g_u32[3]))) & 3]) ^ (unsigned char)((*p_u8)))) & 3]) | (unsigned short)(g_s8[0]))) & 3]) * (unsigned char)((*p_u16)))) & 3]) & 7))) >> ((3) & 31)))));
        if (32767) {
            a2 = (unsigned short)(((unsigned long)(0x8000U) | (unsigned long)(((unsigned short)(((unsigned short)(g_u8[3]) << ((g_s32[3]) & 15)))))));
            g_s16[2] = (short)(v1);
        } else {
            a2 = (unsigned short)(a2);
        }
    } else {
        g_s8[2] = (signed char)(a0);
    }
    if (((t_s8[((-(unsigned long)((*p_u32)))) & 3]) ? (((0x10000UL) || (g_u32[1]))) : (0x80000000UL))) {
        for (i2 = 0; i2 < 5; i2++) {
            a0 = (unsigned short)(t_u16[(((long)(t_s32[(((t_u16[(((unsigned char)(a1) << ((a1) & 7))) & 3]) && (v1))) & 3]) >> ((t_s16[(g_s8[2]) & 3]) & 31))) & 3]);
            (*p_u8) = (unsigned char)(t_u32[(((unsigned char)((*p_u32)) & (unsigned char)(g_u32[0]))) & 3]);
            a2 = (unsigned short)((~(unsigned long)(t_u16[(((unsigned short)((*p_u16)) & (unsigned short)(a0))) & 3])));
        }
        if (t_u16[(((unsigned short)(t_u32[(g_u16[0]) & 3]) ^ (unsigned short)(g_u8[2]))) & 3]) {
            g_u32[3] = (unsigned long)(a0);
            t_u16[(256) & 3] = (unsigned short)(t_u8[(((short)(g_u32[0]))) & 3]);
        } else {
            (*p_u16) = (unsigned short)(((unsigned short)(((unsigned short)(a0) & (unsigned short)(((short)(a0) < (unsigned char)(0xdeadbeefUL))))) - (unsigned short)(1)));
            v1 = (long)(((unsigned short)(((unsigned char)(((t_u8[(v1) & 3]) || (t_u16[(((long)((*p_u8)))) & 3]))) / ((unsigned char)(((0x7fffffffUL) || (a0))) | 1))) % ((unsigned short)(g_u32[0]) | 1)));
        }
        if (((unsigned char)(a2) + (unsigned char)(((unsigned long)(g_s16[2]) | (unsigned long)((*p_u32)))))) {
            g_s8[2] = (signed char)(((unsigned long)(((signed char)(((unsigned short)(g_u32[1]) * (unsigned short)((*p_u16))))))));
            t_u8[(g_s16[3]) & 3] = (unsigned char)(((unsigned short)(((signed char)(((unsigned short)(0xffffU) / ((unsigned short)(t_s8[(((unsigned short)((*p_u8)) >> (((*p_u32)) & 15))) & 3]) | 1))) >> ((((unsigned long)(v1) << ((0xffffU) & 31))) & 7))) > (long)(((unsigned char)(g_s16[2]) == (unsigned long)(256)))));
            v0 = (signed char)(((((unsigned short)(((unsigned short)(t_u8[(0xffffffffUL) & 3]) | (unsigned short)(g_s32[3]))) >> ((((unsigned long)(t_u16[(((signed char)(0xffffffffUL))) & 3]) << (((*p_u32)) & 31))) & 15))) || (a2)));
        } else {
            t_s8[(((unsigned short)((*p_u16)) - (unsigned short)(v1))) & 3] = (signed char)(((((unsigned char)(a0) / ((unsigned char)(g_s32[1]) | 1))) ? (v1) : (((v1) ? (((unsigned long)(4660) << ((g_s32[1]) & 31))) : (((short)(t_u8[(((long)(g_u16[2]))) & 3])))))));
        }
    } else {
        v0 = (signed char)(g_s32[1]);
    }
    a0 = (unsigned short)(((unsigned long)(((long)(v0))) + (unsigned long)(((unsigned long)(((unsigned char)(t_s32[(v0) & 3]) & (unsigned char)(32767))) ^ (unsigned long)(((unsigned long)(t_u8[(((unsigned short)(g_u16[2]) << ((g_s32[2]) & 15))) & 3]) + (unsigned long)(32767)))))));
    return (unsigned long)(g_s8[3]);
}

static unsigned char f1(unsigned short a0, unsigned long a1, long a2)
{
    unsigned short v0 = (unsigned short)5;
    unsigned char i1, i2, i3, i4;
    (*p_u16) |= (unsigned short)(a2);
    g_u32[0] = (unsigned long)(((unsigned char)(((unsigned short)(((unsigned short)(4660) - (unsigned short)(a1))) | (unsigned short)(((unsigned long)(g_u8[3]) << ((g_s16[0]) & 31))))) + (unsigned char)(a0)));
    v0 = (unsigned short)(((unsigned short)(((signed char)(((unsigned long)(127) ^ (unsigned long)(t_u8[(((unsigned short)(t_s8[((-(unsigned long)((*p_u32)))) & 3]) >= (unsigned long)(a2))) & 3]))) <= (unsigned long)(((g_s16[2]) ? (g_s8[1]) : (a0))))) * (unsigned short)(((unsigned short)(((unsigned short)(g_s16[3]) | (unsigned short)(1))) * (unsigned short)(((signed char)(1) == (signed char)(127)))))));
    v0 = (unsigned short)(((long)(((v0) && (((unsigned long)(0x10000UL) + (unsigned long)(a0)))))));
    t_s8[(t_u8[(((unsigned char)(v0) & (unsigned char)(a1))) & 3]) & 3] = (signed char)(((unsigned short)(((unsigned char)(t_u32[(((unsigned char)((*p_u32)) >> ((v0) & 7))) & 3]) ^ (unsigned char)(((g_s8[0]) ? (a1) : (g_u32[1]))))) <= (unsigned char)(a1)));
    g_s16[3] = (short)(((signed char)((-(unsigned char)(((long)(a0) >= (unsigned long)(g_s16[1])))))));
    return (unsigned char)(0x8000U);
}

static unsigned long f2(unsigned long a0, unsigned char a1, unsigned long a2)
{
    signed char v0 = (signed char)0x12345UL;
    unsigned short v1 = (unsigned short)7;
    unsigned long v2 = (unsigned long)2;
    unsigned long v3 = (unsigned long)7;
    unsigned char i1, i2, i3, i4;
    v3 = (unsigned long)(0x80000000UL);
    g_s8[1] = (signed char)(((unsigned char)(((unsigned char)(((unsigned short)(127) % ((unsigned short)(g_u8[1]) | 1))) << ((v0) & 7))) ^ (unsigned char)(t_s16[(((g_s16[1]) ? (t_u8[(((signed char)(a0))) & 3]) : (256))) & 3])));
    (*p_u32) = (unsigned long)(0x8000U);
    for (i1 = 0; i1 < 2; i1++) {
        v1 = (unsigned short)(((unsigned long)(((unsigned short)(((unsigned short)((*p_u32)) >= (long)((*p_u16)))) * (unsigned short)((*p_u16)))) << ((((unsigned long)(((unsigned char)(g_s8[1]) - (unsigned char)(a0))))) & 31)));
    }
    return (unsigned long)(((unsigned short)(((unsigned short)(5) / ((unsigned short)(((unsigned char)(t_s16[(((unsigned short)(g_s16[2]) <= (short)(127))) & 3]) > (long)(g_u8[3]))) | 1))) | (unsigned short)(((((unsigned short)(0x7fffffffUL) % ((unsigned short)(g_s8[2]) | 1))) || (((long)((*p_u8))))))));
}

static unsigned long f3(short a0, unsigned char a1, short a2)
{
    unsigned char v0 = (unsigned char)5;
    short v1 = (short)255;
    unsigned char i1, i2, i3, i4;
    a0 = (short)((unsigned short)a0 & (unsigned short)(((long)(g_u16[0]) >> ((f2((*p_u8), 0x80000000UL, a2)) & 31))));
    return (unsigned long)(((unsigned long)(7) | (unsigned long)(g_u16[3])));
}

static short f4(unsigned long a0, unsigned long a1, signed char a2)
{
    unsigned short v0 = (unsigned short)0x7fffffffUL;
    signed char v1 = (signed char)32767;
    short v2 = (short)256;
    signed char v3 = (signed char)2;
    unsigned char i1, i2, i3, i4;
    a1 = (unsigned long)(((unsigned short)(((unsigned long)(((unsigned short)(t_s8[(((unsigned long)(v0) >= (long)(g_s32[3]))) & 3]) + (unsigned short)(v0))) + (unsigned long)(((unsigned char)(t_s8[(((unsigned short)(0x7fffffffUL) % ((unsigned short)(1) | 1))) & 3]) * (unsigned char)(t_u16[((~(unsigned char)(32767))) & 3]))))) * (unsigned short)(((unsigned char)(((unsigned short)(v3) * (unsigned short)(v0))) * (unsigned char)(f2(g_u8[1], (*p_u8), g_s32[3]))))));
    g_s8[2] = (signed char)((unsigned char)g_s8[2] ^ (unsigned char)(t_s32[(f0(t_s16[(f3(g_u32[1], 0x80000000UL, g_u32[3])) & 3], t_s16[(v0) & 3], 7)) & 3]));
    t_s8[(a2) & 3] = (signed char)(((unsigned short)(((long)(((long)(t_u8[(((unsigned short)(a2) & (unsigned short)(t_u8[(((unsigned short)(v0) << ((0x12345UL) & 15))) & 3]))) & 3]) >> (((*p_u8)) & 31)))))));
    g_s32[2] = (long)((unsigned long)g_s32[2] + (unsigned long)(((unsigned long)(t_s16[(((unsigned char)(v3) != (long)(g_s16[3]))) & 3]))));
    return (short)(((unsigned short)(((short)(((unsigned char)(a1))) >> ((((unsigned short)(0x10000UL) != (unsigned short)(v2))) & 15)))));
}

static short f5(long a0, signed char a1, unsigned long a2)
{
    signed char v0 = (signed char)0x12345UL;
    unsigned short v1 = (unsigned short)2;
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[(((unsigned char)(v0) % ((unsigned char)(t_u32[(f1(g_u32[1], g_s32[1], a0)) & 3]) | 1))) & 3];
    v1 = (unsigned short)(((unsigned long)(f4(((unsigned char)(v0) | (unsigned char)(t_u8[((-(unsigned char)(t_u16[(((unsigned long)(0x10000UL) | (unsigned long)(t_u16[(((unsigned long)(t_s8[(((unsigned char)(a0) >= (signed char)(t_s8[(((unsigned char)(g_u16[0]) ^ (unsigned char)(g_u32[1]))) & 3]))) & 3]) << ((a2) & 31))) & 3]))) & 3]))) & 3])), ((unsigned char)(5) << ((g_u8[0]) & 7)), g_u8[0])) & (unsigned long)(((unsigned long)(((t_u16[(255) & 3]) && (0xdeadbeefUL))) << ((((unsigned char)(a2) != (short)(t_u16[(((unsigned short)(32767) * (unsigned short)(a1))) & 3]))) & 31)))));
    for (i1 = 0; i1 < 3; i1++) {
        a1 = (signed char)(((long)(t_u8[(((unsigned short)(0xdeadbeefUL) >> ((g_s32[0]) & 15))) & 3]) >> ((((unsigned long)((*p_u8)) ^ (unsigned long)(t_u32[(((short)(g_s8[1]) == (unsigned char)(v1))) & 3]))) & 31)));
        v0 = (signed char)(f3(((g_s8[3]) ? (a0) : (g_s8[2])), 32767, ((unsigned short)(((short)(t_s32[(((unsigned long)(a2) - (unsigned long)(0xdeadbeefUL))) & 3]))) ^ (unsigned short)(t_u32[((*p_u16)) & 3]))));
        for (i2 = 0; i2 < 2; i2++) {
            a1 = (signed char)(((unsigned short)(((unsigned char)(((unsigned char)(t_u8[(((unsigned short)((*p_u8)))) & 3]) << ((0) & 7))) / ((unsigned char)(((long)(g_u8[0]) == (long)(0xffffffffUL))) | 1))) & (unsigned short)((*p_u16))));
        }
    }
    p_u8 = &t_u8[(((0xffffffffUL) ? (0x8000U) : (2))) & 3];
    return (short)(((long)(((((unsigned char)(a1) / ((unsigned char)(g_s32[0]) | 1))) || (t_u32[(((unsigned char)(256) | (unsigned char)(g_u16[0]))) & 3])))));
}

static unsigned short f6(signed char a0, short a1, unsigned short a2)
{
    long v0 = (long)0xdeadbeefUL;
    unsigned short v1 = (unsigned short)4660;
    long v2 = (long)127;
    signed char v3 = (signed char)0x10000UL;
    unsigned char i1, i2, i3, i4;
    t_s16[(((unsigned long)(g_u8[2]) << ((g_u8[3]) & 31))) & 3] = (short)(((unsigned short)(((signed char)(((unsigned char)(2) / ((unsigned char)(0x10000UL) | 1))) != (long)(a1))) / ((unsigned short)(((unsigned long)(v3) - (unsigned long)(((unsigned long)(a1))))) | 1)));
    a2 = (unsigned short)(((unsigned long)((*p_u8)) | (unsigned long)(7)));
    a1 = (short)((unsigned short)a1 | (unsigned short)(((long)(((32767) ? (t_s16[(((unsigned short)(a1) >> ((4660) & 15))) & 3]) : (v1))))));
    (void)f0(a2, v3, ((127) ? (v3) : ((*p_u32))));
    g_u32[1] = (unsigned long)(((unsigned short)(t_s16[(v1) & 3]) + (unsigned short)(((unsigned short)(v0) | (unsigned short)(((unsigned char)((*p_u32)) + (unsigned char)(a0)))))));
    (*p_u8) = (unsigned char)(((unsigned long)(((signed char)(((unsigned char)(t_s32[(((long)(a1) >= (unsigned char)(v1))) & 3]) <= (unsigned short)((*p_u8)))))) + (unsigned long)(((((unsigned short)(32767) | (unsigned short)(0xdeadbeefUL))) && (f3(g_u8[2], (*p_u16), (*p_u32)))))));
    if (((unsigned char)((~(unsigned short)(v2))) * (unsigned char)(((unsigned char)(128) | (unsigned char)(t_u16[(a0) & 3]))))) {
        for (i2 = 0; i2 < 3; i2++) {
            t_s16[(((2) ? (0xdeadbeefUL) : (5))) & 3] = (short)(t_s32[(((unsigned char)((*p_u32)) % ((unsigned char)(v3) | 1))) & 3]);
            t_u32[(f2(v3, 0xffffU, 32767)) & 3] = (unsigned long)(f0(v1, g_s16[2], t_u16[(((unsigned short)(a2) * (unsigned short)(a0))) & 3]));
        }
        (void)f0(((unsigned char)(a2) << ((t_s8[(((g_s8[1]) ? (0x80000000UL) : ((*p_u8)))) & 3]) & 7)), 0, ((unsigned long)(3) >> (((*p_u16)) & 31)));
        v0 = (long)(t_s8[(0x8000U) & 3]);
    } else {
        a0 = (signed char)(((((unsigned long)(g_s32[0]))) ? (2) : (((((unsigned char)(a2) >> ((v1) & 7))) && (((signed char)((*p_u16)) == (unsigned long)(0x12345UL)))))));
        v3 = (signed char)(((((short)(((unsigned short)(v3) + (unsigned short)(32767))) >> ((2) & 15))) || (((7) || ((!(unsigned short)(0xffffffffUL)))))));
    }
    return (unsigned short)(((unsigned long)(((unsigned long)(((unsigned long)(5) & (unsigned long)(g_s32[2]))) >> ((((unsigned short)(g_s16[0]) == (unsigned long)(32767))) & 31))) ^ (unsigned long)((*p_u32))));
}

static unsigned short f7(unsigned char a0, unsigned char a1, unsigned short a2)
{
    long v0 = (long)2;
    long v1 = (long)255;
    unsigned char i1, i2, i3, i4;
    g_u8[0] = (unsigned char)(((unsigned long)(t_u16[(((unsigned short)(128) > (short)(a1))) & 3]) | (unsigned long)(f5(((unsigned short)(t_s8[(((unsigned short)(a1) + (unsigned short)(0xffffffffUL))) & 3]) ^ (unsigned short)(7)), ((t_s8[((*p_u8)) & 3]) || (g_u32[2])), ((signed char)(0xffffU) >= (signed char)(v0))))));
    v0 = (long)(((long)((*p_u8)) >> ((((((unsigned long)(g_u16[2]) == (short)(t_u8[(t_s32[(((unsigned long)(a0) + (unsigned long)(a2))) & 3]) & 3]))) && (255))) & 31)));
    p_u32 = &t_u32[(((unsigned char)((*p_u16)))) & 3];
    return (unsigned short)(((unsigned short)(0) >> ((((unsigned short)((*p_u32)) * (unsigned short)(g_u16[3]))) & 15)));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (short)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (unsigned long)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (unsigned char)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (unsigned char)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (unsigned long)fz_in[j][13], (signed char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((long)fz_in[j][15], (signed char)fz_in[j][16], (unsigned long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((signed char)fz_in[j][18], (short)fz_in[j][19], (unsigned short)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (unsigned char)fz_in[j][22], (unsigned short)fz_in[j][23]);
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

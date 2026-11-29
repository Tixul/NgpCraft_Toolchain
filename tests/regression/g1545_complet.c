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
    {0x7fffd53bUL, 0xe966UL, 0x155cUL, 0x80006254UL, 0x4a40UL, 0x7dd5UL, 0x5661UL, 0xa80fUL, 0x2124UL, 0x7fff4556UL, 0x8000214dUL, 0x4249UL, 0x3e33UL, 0x7fff4e56UL, 0x1413UL, 0x9b67UL, 0x9b27UL, 0x3d71UL, 0x8000b296UL, 0x891fUL, 0x73dbUL, 0x75abUL, 0x3cebUL, 0x1d9a8UL},
    {0x26ddUL, 0x3b73UL, 0xd93fUL, 0xdeadad9dUL, 0x80001328UL, 0xdead39f3UL, 0xdead357bUL, 0xfb00UL, 0xffffd84cUL, 0xdead83deUL, 0xe678UL, 0xa248UL, 0x7fcfUL, 0xf302UL, 0x269aUL, 0x8fb5UL, 0xbedbUL, 0xa6aUL, 0xd573UL, 0x1a879UL, 0x1ca3UL, 0xe0e5UL, 0xf4ddUL, 0xdac9UL},
    {0xdead0417UL, 0x1ee66UL, 0xf7ddUL, 0xccd4UL, 0xbcf9UL, 0x8706UL, 0xb99dUL, 0xf757UL, 0xc908UL, 0xc489UL, 0x8000063eUL, 0x7694UL, 0xc068UL, 0x7fff49acUL, 0xdead277bUL, 0x9148UL, 0x21c0UL, 0x934cUL, 0x11b47UL, 0x7fff5bb2UL, 0xdead1c01UL, 0x45d4UL, 0x19c5UL, 0x876UL},
    {0xffff38deUL, 0xdeadac5aUL, 0xb978UL, 0x3628UL, 0x8759UL, 0x1a4f6UL, 0xdeadc4e0UL, 0x82d2UL, 0xa24dUL, 0xdead2f86UL, 0xdeadb85cUL, 0x7fff663dUL, 0xe084UL, 0xbd05UL, 0xbafcUL, 0x7fffee9aUL, 0x7fff45a2UL, 0xffff1aceUL, 0xcb28UL, 0xdead3476UL, 0x373cUL, 0x8000e9fcUL, 0x7e2eUL, 0xdead86d0UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xcfb9946eUL, 0xfc19967aUL, 0x589ee73cUL, 0xc9a0cc22UL, 0x9a8d1ee3UL, 0xdc568c74UL, 0x5a28fabaUL, 0x2628cb1bUL, 0xe51f1b5cUL, 0xdf6ecbf9UL, 0xc1061d1cUL, 0x5930646cUL, 0xd45537e2UL, 0xc7ade97fUL, 0xa59ee02eUL, 0x43854b69UL, 0xa92883a7UL, 0x6b453fUL, 0xf05afddUL, 0xc016e41UL, 0xc3d65326UL, 0x7fc40f0fUL, 0x1116d68cUL, 0x8dc24308UL, 0xb24d748fUL, 0xaaaf2585UL, 0x29e89f5bUL, 0x469c65d7UL, 0xddf8727dUL, 0x786c4854UL, 0xebd080e2UL, 0xb91fa3d1UL, 0x3446dd30UL, 0xaf716666UL, 0x2fe5b9f6UL, 0x853e6690UL, 0x34abfeb8UL, 0x3900f22UL, 0x48e830b0UL, 0x9aabddbfUL, 0x5bcc11ffUL, 0xced2e6fdUL, 0x9ae5306UL, 0xf3305c83UL, 0x5b01e0a5UL, 0x15a07b8UL, 0x9c28e8b8UL, 0x77a2e1ceUL},
    {0x8167915eUL, 0x9fd9c420UL, 0xbd3847caUL, 0xd1bb5f3bUL, 0xedd016e5UL, 0xe53b9f88UL, 0x6f98c87UL, 0x9a00042bUL, 0xe231bd61UL, 0x9ae957cdUL, 0x9475ebf9UL, 0x53ff868eUL, 0x5a3af767UL, 0xebea6d3aUL, 0x4db19ec4UL, 0xf651487cUL, 0xdfab373eUL, 0x10d6e25dUL, 0x381dae07UL, 0xb64cac8fUL, 0x35b12df0UL, 0xb24b9079UL, 0x64492820UL, 0x51f5e87dUL, 0xc931be0aUL, 0x26047182UL, 0xa875cfbdUL, 0x6048a168UL, 0x45fd8bb2UL, 0x657f7efeUL, 0xb4acdaf3UL, 0xca7c889eUL, 0xe9d82832UL, 0x58fff69UL, 0xf8027d62UL, 0x47fd5227UL, 0x249116b3UL, 0x2c7c0a33UL, 0xd48cdca5UL, 0x3a67f89fUL, 0x54e22becUL, 0x4271d6deUL, 0x5a51c79fUL, 0x1a961770UL, 0x9e07b75dUL, 0x9064692bUL, 0x490ed58bUL, 0x21d41bafUL},
    {0x9c69e1b1UL, 0xbc8589b8UL, 0x907b3059UL, 0x9c150d01UL, 0xd71bfb62UL, 0xa933c027UL, 0x65271adcUL, 0x3cfc37bcUL, 0x6f92b18fUL, 0xb807cdaUL, 0xd2664122UL, 0x7184cc37UL, 0x9b845f71UL, 0x697ff7bdUL, 0xa5ccd1b1UL, 0x27f9e2b4UL, 0x86f9d6f0UL, 0xdd2a8479UL, 0xc4227e98UL, 0xb7c3d1bcUL, 0x67be9287UL, 0x6a7c0bb0UL, 0xdaa79c9eUL, 0xb59bc031UL, 0x951e505dUL, 0xcf7c2a47UL, 0x6fe087e5UL, 0x6b22c3beUL, 0x42d802c7UL, 0xecbb0baUL, 0x24ea674UL, 0xd743abddUL, 0xc62bd6abUL, 0x7dfe7feaUL, 0x70e49a5eUL, 0xc5ca4f61UL, 0x4583c87dUL, 0x7c9480c1UL, 0x49804fa2UL, 0x7142218bUL, 0xfd16bc87UL, 0x1d99f644UL, 0x826d1dUL, 0x8129825aUL, 0x86c3a1f2UL, 0x87da02e5UL, 0x598c98d5UL, 0xc58f2aaeUL},
    {0x3c8adc25UL, 0xab2aa854UL, 0x4257a847UL, 0x73a95387UL, 0xf8de6c40UL, 0x7138ad5UL, 0xca39c293UL, 0x28e2189aUL, 0x67722eb3UL, 0x3c5662b0UL, 0xeabe740eUL, 0xb7bfa73eUL, 0x45b21b99UL, 0xb1cc1455UL, 0xbed350d4UL, 0x55b13be9UL, 0x18f3fc42UL, 0x2c8cad61UL, 0xf6b2b3d3UL, 0x94d87a09UL, 0xead114bcUL, 0x804d0532UL, 0xd0a44f1cUL, 0x3e010d88UL, 0x3641655UL, 0xc599e14eUL, 0xa60a0d80UL, 0x848cd472UL, 0xb1c9a949UL, 0x6ee4301eUL, 0x70d35d7bUL, 0x6ef00a90UL, 0x62b3e199UL, 0x73b1dffUL, 0x5c112UL, 0x3a741a60UL, 0x6a046376UL, 0x82894fbUL, 0x7889b9bfUL, 0x1d6258edUL, 0xa8c5a834UL, 0xc6badb51UL, 0x46e2bf8dUL, 0xd143b2a7UL, 0x336dfe0bUL, 0xb6475530UL, 0xe6500291UL, 0x587aef8UL},
};

static signed char f0(unsigned short a0, signed char a1, signed char a2);
static signed char f1(unsigned long a0, signed char a1, unsigned short a2);
static unsigned long f2(short a0, unsigned long a1, unsigned short a2);
static signed char f3(signed char a0, unsigned long a1, long a2);
static unsigned long f4(unsigned long a0, unsigned short a1, long a2);
static unsigned long f5(long a0, signed char a1, short a2);
static signed char f6(unsigned long a0, unsigned short a1, signed char a2);
static short f7(short a0, unsigned long a1, unsigned char a2);

static signed char f0(unsigned short a0, signed char a1, signed char a2)
{
    unsigned char v0 = (unsigned char)7;
    short v1 = (short)2;
    unsigned char i1, i2, i3, i4;
    a2 = (signed char)(t_u32[(((unsigned short)(g_u32[3]) * (unsigned short)(g_s8[2]))) & 3]);
    g_s8[0] = (signed char)(((unsigned char)(((((unsigned long)(g_u16[3]))) || ((*p_u16)))) - (unsigned char)(((unsigned long)(g_u8[3]) | (unsigned long)(((t_u32[(a2) & 3]) ? (a1) : ((*p_u8))))))));
    if (((((unsigned char)((*p_u8)) << ((t_s16[(0x10000UL) & 3]) & 7))) || (((unsigned long)((*p_u16)))))) {
        if (a1) {
            g_s8[1] = (signed char)(((unsigned short)(a0) * (unsigned short)(((unsigned long)(((signed char)(g_u32[2]))) >> ((((unsigned long)(t_s16[(((unsigned short)(t_s32[(((unsigned long)(0x80000000UL))) & 3]))) & 3]) & (unsigned long)(a2))) & 31)))));
            g_s16[2] = (short)(32767);
        } else {
            g_s8[0] = (signed char)(((unsigned long)(((unsigned long)(((unsigned long)(0x10000UL) << ((0xffffffffUL) & 31))) >> ((((g_u16[0]) || (v0))) & 31))) << ((((unsigned short)(((unsigned char)(t_s16[(g_s16[3]) & 3]) / ((unsigned char)(t_u16[(((unsigned short)(7) - (unsigned short)(1))) & 3]) | 1))) * (unsigned short)(((a0) || (g_s32[2]))))) & 31)));
        }
        g_u32[1] = (unsigned long)(((unsigned long)((*p_u32)) + (unsigned long)(((unsigned short)(((unsigned long)(t_s16[(127) & 3]) >> ((t_u16[(((unsigned char)(t_u16[(((unsigned short)(t_s32[(0x7fffffffUL) & 3]) / ((unsigned short)(t_u16[((-(unsigned short)(256))) & 3]) | 1))) & 3]) * (unsigned char)(v0))) & 3]) & 31))) * (unsigned short)(((unsigned char)(1) ^ (unsigned char)(t_u8[((-(unsigned short)((*p_u32)))) & 3])))))));
        p_u16 = &t_u16[(((signed char)(7))) & 3];
    } else {
        (*p_u8) = (unsigned char)(((unsigned long)(t_s32[(((unsigned long)(256) ^ (unsigned long)(0x12345UL))) & 3]) ^ (unsigned long)(t_u8[(t_u8[(((short)(g_u32[3]) >> ((0xdeadbeefUL) & 15))) & 3]) & 3])));
    }
    if (((unsigned short)(((short)(v1) >> ((128) & 15))) ^ (unsigned short)(((unsigned long)(t_s16[(((0x80000000UL) && (g_u32[3]))) & 3]) << ((t_s16[(((unsigned char)((*p_u8)) >> ((a1) & 7))) & 3]) & 31))))) {
        g_u16[3] = (unsigned short)(((unsigned short)(((unsigned char)(((unsigned short)(g_s8[3]) * (unsigned short)((*p_u32)))) / ((unsigned char)(((unsigned char)(255) - (unsigned char)(t_s16[((((*p_u32)) ? (t_s8[(((unsigned short)((*p_u8)) % ((unsigned short)((*p_u32)) | 1))) & 3]) : (g_u32[3]))) & 3]))) | 1))) ^ (unsigned short)(((unsigned char)(((v0) && (g_u32[0])))))));
        p_u8 = &t_u8[(((unsigned char)(g_s16[0]) % ((unsigned char)(g_s16[3]) | 1))) & 3];
    } else {
        g_s8[3] = (signed char)((!(unsigned long)(1)));
        t_u8[(((short)((*p_u32)))) & 3] = (unsigned char)((~(unsigned long)(a2)));
    }
    return (signed char)(((v1) ? (0xdeadbeefUL) : (128)));
}

static signed char f1(unsigned long a0, signed char a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)0xffffffffUL;
    unsigned long v1 = (unsigned long)0;
    long v2 = (long)0x7fffffffUL;
    long v3 = (long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    v0 = (unsigned short)(((unsigned short)((~(unsigned long)(1))) - (unsigned short)(((short)(((unsigned char)(0xffffU) + (unsigned char)(t_u8[(0x80000000UL) & 3]))) == (unsigned short)(((unsigned short)(v1) >= (unsigned char)(g_u32[1])))))));
    if (((unsigned short)(t_u16[(((unsigned short)(t_s16[(((short)(g_u32[3]) <= (short)(v2))) & 3]) << ((t_s8[(f0(5, t_u8[(((unsigned long)(v1))) & 3], t_s16[(f0(g_s8[0], g_u32[1], 0)) & 3])) & 3]) & 15))) & 3]) ^ (unsigned short)(((unsigned long)(a2) - (unsigned long)(v2))))) {
        t_u32[(((long)(t_u16[(((unsigned short)(a0) | (unsigned short)(t_s8[(((unsigned long)(g_u16[0]) > (short)(a1))) & 3]))) & 3]) >> ((0x80000000UL) & 31))) & 3] = (unsigned long)(((unsigned short)(((((unsigned long)(1) ^ (unsigned long)((*p_u32)))) && (g_u32[1])))));
        a2 += (unsigned short)(((long)(f0(0, 0x7fffffffUL, a2)) >> (((~(unsigned short)(t_u32[(((unsigned short)(0) | (unsigned short)(a2))) & 3]))) & 31)));
        for (i2 = 0; i2 < 1; i2++) {
            t_u32[(((long)(t_s8[(((unsigned long)(0x80000000UL) - (unsigned long)(v0))) & 3]))) & 3] = (unsigned long)((*p_u32));
            g_s32[0] = (long)((!(unsigned char)(((((unsigned char)(t_u8[(((unsigned short)(v1) << (((*p_u32)) & 15))) & 3]) / ((unsigned char)((*p_u32)) | 1))) || (((unsigned char)(a2) / ((unsigned char)(g_u32[0]) | 1)))))));
        }
    } else {
        g_s16[1] = (short)(((unsigned char)(((unsigned long)(((unsigned short)(0x10000UL) ^ (unsigned short)(v3))) >> (((*p_u16)) & 31))) / ((unsigned char)(a2) | 1)));
        (*p_u16) = (unsigned short)(f0(f0(((unsigned char)(t_s16[(((short)(t_u32[(((long)(g_s16[0]))) & 3]))) & 3]) >> ((g_s32[0]) & 7)), (-(unsigned short)(t_u16[(t_u32[((*p_u16)) & 3]) & 3])), ((t_s8[(((unsigned short)(v0) >> ((v3) & 15))) & 3]) ? (t_u8[(((unsigned char)(v2) + (unsigned char)(0))) & 3]) : (128))), ((((signed char)(t_u16[(f0(t_s8[(((unsigned short)((*p_u16)) - (unsigned short)(t_u16[(((short)(t_u32[(5) & 3]) == (signed char)(t_u16[(256) & 3]))) & 3]))) & 3], g_u32[2], 256)) & 3]) >> ((v1) & 7))) || (((signed char)(255)))), g_u32[1]));
    }
    (*p_u16) &= (unsigned short)(7);
    (*p_u32) = (unsigned long)(((((unsigned long)((*p_u16)) << ((a1) & 31))) ? (((unsigned char)(0x80000000UL) ^ (unsigned char)(((7) && (t_u32[(((g_s16[1]) ? (g_s32[1]) : (t_u32[(f0((*p_u32), v3, 255)) & 3]))) & 3]))))) : (((unsigned char)(((unsigned char)(a0) << ((v3) & 7))) % ((unsigned char)((*p_u16)) | 1)))));
    g_s16[3] = (short)((unsigned short)g_s16[3] - (unsigned short)(((unsigned char)(((unsigned short)(g_u8[3]) % ((unsigned short)(7) | 1))) - (unsigned char)(((g_s8[3]) || (g_s8[3]))))));
    (void)f0(((long)(t_s32[(((g_s32[3]) ? (a0) : (v3))) & 3])), ((a2) ? (a1) : (t_u16[(((7) ? ((*p_u32)) : ((*p_u8)))) & 3])), g_u8[3]);
    return (signed char)(g_s16[0]);
}

static unsigned long f2(short a0, unsigned long a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)3;
    unsigned char i1, i2, i3, i4;
    a2 -= (unsigned short)(((unsigned long)((*p_u16))));
    (*p_u16) = (unsigned short)(f0(((short)(0xffffU) >> ((((unsigned long)(a2) != (unsigned char)(0x7fffffffUL))) & 15)), ((unsigned long)(((signed char)(t_s32[(((unsigned short)(a2) >> ((g_u16[2]) & 15))) & 3]) >= (unsigned short)((*p_u16)))) + (unsigned long)(0x8000U)), ((unsigned char)(((unsigned long)(a0) + (unsigned long)(255))) | (unsigned char)(((g_u32[1]) && ((*p_u16)))))));
    (*p_u8) = (unsigned char)(((unsigned long)(((unsigned long)(t_u16[(((unsigned short)((*p_u32)) - (unsigned short)(v0))) & 3]) + (unsigned long)(f0(a2, a2, a2)))) | (unsigned long)(((g_u8[1]) ? (g_s8[1]) : (t_s32[(((g_u16[0]) || (32767))) & 3])))));
    p_u8 = &t_u8[((*p_u16)) & 3];
    return (unsigned long)(g_u16[0]);
}

static signed char f3(signed char a0, unsigned long a1, long a2)
{
    unsigned long v0 = (unsigned long)7;
    unsigned short v1 = (unsigned short)4660;
    unsigned short v2 = (unsigned short)255;
    long v3 = (long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    t_u16[(((t_s8[(((long)(g_u32[0]))) & 3]) || (v0))) & 3] = (unsigned short)(t_u16[(((unsigned long)(2) << ((v1) & 31))) & 3]);
    v2 = (unsigned short)(2);
    g_s16[0] = (short)(f0(((unsigned short)(((unsigned char)(t_s16[(((unsigned char)(0x80000000UL) * (unsigned char)(t_s16[(g_u32[2]) & 3]))) & 3]) << ((g_s32[3]) & 7))) * (unsigned short)((*p_u32))), ((unsigned char)(0xdeadbeefUL) * (unsigned char)(((unsigned char)(g_u8[0])))), g_s8[1]));
    g_u16[1] = (unsigned short)(((short)(((unsigned short)((-(unsigned short)(g_u16[0]))) * (unsigned short)(v2))) != (short)(0x8000U)));
    for (i1 = 0; i1 < 5; i1++) {
        g_s8[3] = (signed char)(((unsigned short)(((unsigned char)(g_s32[3]) & (unsigned char)(f0(g_u16[0], g_u8[3], (*p_u8))))) * (unsigned short)(((unsigned char)(((unsigned short)(g_s8[3]) * (unsigned short)(v0))) % ((unsigned char)(((unsigned short)(t_s32[(((short)(t_u16[(v0) & 3]) == (unsigned long)(7))) & 3]) + (unsigned short)(v0))) | 1)))));
        a2 = (long)(((signed char)(((unsigned long)(32767) << ((((unsigned short)(v2) - (unsigned short)(v0))) & 31))) >> ((f1(((g_u8[1]) || (v2)), ((128) ? (g_u8[2]) : (g_u16[1])), (((*p_u32)) ? (32767) : (t_s32[(((unsigned short)(t_s8[(((unsigned char)((*p_u8)) | (unsigned char)(0x80000000UL))) & 3]) << ((g_u8[3]) & 15))) & 3])))) & 7)));
    }
    return (signed char)(((unsigned char)(0x80000000UL) >= (short)(a2)));
}

static unsigned long f4(unsigned long a0, unsigned short a1, long a2)
{
    long v0 = (long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    g_s16[3] = (short)((((~(unsigned short)(f1(t_s32[(g_u8[1]) & 3], t_s16[(((a2) ? (a0) : (a2))) & 3], 256)))) && (((unsigned short)(f2(g_u16[2], (*p_u32), g_s16[0])) - (unsigned short)(127)))));
    a0 = (unsigned long)((-(unsigned long)(v0)));
    return (unsigned long)(((unsigned char)(((long)(((short)(128) >= (signed char)(t_s16[(((unsigned short)((*p_u16)) % ((unsigned short)(a0) | 1))) & 3]))))) >= (long)(((unsigned short)(((unsigned short)(g_u32[3]) % ((unsigned short)(255) | 1))) >> ((a0) & 15)))));
}

static unsigned long f5(long a0, signed char a1, short a2)
{
    signed char v0 = (signed char)0x80000000UL;
    unsigned short v1 = (unsigned short)255;
    signed char v2 = (signed char)32767;
    unsigned char i1, i2, i3, i4;
    t_u16[(v2) & 3] = (unsigned short)(((((unsigned long)(((signed char)(7))) >> ((((unsigned char)((*p_u16)) & (unsigned char)(t_s16[(((unsigned char)(t_u8[((~(unsigned long)(t_s16[(g_s8[2]) & 3]))) & 3]) - (unsigned char)(127))) & 3]))) & 31))) ? (g_u8[0]) : (((unsigned char)(v1)))));
    return (unsigned long)(((unsigned char)(((signed char)((!(unsigned char)(v2))) >= (short)(((unsigned short)(t_s8[(a2) & 3]) * (unsigned short)(t_u32[(((unsigned short)(g_s16[1]) - (unsigned short)(0x7fffffffUL))) & 3]))))) % ((unsigned char)(((unsigned short)(((unsigned short)(0x80000000UL) % ((unsigned short)(a1) | 1))) ^ (unsigned short)(((unsigned short)(v0) & (unsigned short)((*p_u32)))))) | 1)));
}

static signed char f6(unsigned long a0, unsigned short a1, signed char a2)
{
    unsigned char v0 = (unsigned char)0xffffffffUL;
    unsigned short v1 = (unsigned short)3;
    unsigned char i1, i2, i3, i4;
    g_s8[2] = (signed char)((unsigned char)g_s8[2] | (unsigned char)(((unsigned short)(t_u32[(((signed char)(a2) >> ((7) & 7))) & 3]) * (unsigned short)(((unsigned short)(0x7fffffffUL) << ((128) & 15))))));
    return (signed char)(0x10000UL);
}

static short f7(short a0, unsigned long a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)5;
    unsigned char v1 = (unsigned char)7;
    unsigned char v2 = (unsigned char)0x8000U;
    unsigned short v3 = (unsigned short)0x8000U;
    unsigned char i1, i2, i3, i4;
    p_u8 = &t_u8[(((unsigned char)(32767) >> ((t_u16[(((unsigned long)(a1))) & 3]) & 7))) & 3];
    for (i1 = 0; i1 < 2; i1++) {
        if (t_s32[(((unsigned short)(g_u16[0]) | (unsigned short)(g_u32[2]))) & 3]) {
            g_u32[2] = (unsigned long)(f6(((unsigned short)(0x10000UL) ^ (unsigned short)(f0((*p_u16), 0xffffffffUL, v1))), f4(((unsigned long)(32767) & (unsigned long)(g_u32[1])), ((unsigned char)(g_u8[3]) & (unsigned char)(128)), ((unsigned char)(v0) / ((unsigned char)(g_s32[2]) | 1))), ((((unsigned char)(v3) - (unsigned char)(a2))) ? (((unsigned char)((*p_u8)))) : (128))));
            (*p_u16) = (unsigned short)(((unsigned short)(((unsigned short)(g_u32[3]) * (unsigned short)(0x7fffffffUL))) << ((((unsigned short)(((unsigned short)(0x10000UL) * (unsigned short)(v3))) % ((unsigned short)(((long)(g_s8[1]) >> ((v3) & 31))) | 1))) & 15)));
            g_s32[0] = (long)(((long)(((signed char)(((signed char)((*p_u8)) > (short)(v1)))))));
        } else {
            v0 = (unsigned long)(((unsigned long)(((unsigned long)(t_s16[(((unsigned short)(t_s32[(v0) & 3]) % ((unsigned short)(g_s8[2]) | 1))) & 3]) | (unsigned long)(((v2) && (g_u8[0]))))) != (signed char)(f6(g_u16[2], ((signed char)(g_u32[2]) > (unsigned char)((*p_u32))), ((long)(v3))))));
        }
    }
    if (((unsigned char)(((unsigned long)(a0) - (unsigned long)((*p_u8)))) & (unsigned char)(((unsigned long)(4660) ^ (unsigned long)(g_s8[3]))))) {
        if (((unsigned char)(g_u16[0]) / ((unsigned char)(a1) | 1))) {
            g_u16[3] = (unsigned short)(((unsigned char)(((unsigned short)((*p_u8)) % ((unsigned short)(((short)((*p_u8)) < (unsigned long)(a2))) | 1))) / ((unsigned char)(a2) | 1)));
            (*p_u16) = (unsigned short)(((unsigned short)(((long)(((unsigned short)(t_s8[(((unsigned char)(v0))) & 3]) >> ((t_s16[(v0) & 3]) & 15))) == (signed char)(((unsigned char)(v2) << ((3) & 7))))) % ((unsigned short)(g_u32[3]) | 1)));
            g_s32[2] = (long)((*p_u8));
        } else {
            g_s16[1] = (short)(t_u32[(1) & 3]);
        }
        p_u16 = &t_u16[(v3) & 3];
        g_s8[1] = (signed char)((unsigned char)g_s8[1] - (unsigned char)(((unsigned char)(((signed char)(t_u8[(((long)(t_u8[(((255) && (g_s16[2]))) & 3]) >= (unsigned char)(t_u16[(((unsigned short)(t_s16[(((unsigned long)(a0) << (((*p_u16)) & 31))) & 3]) << ((t_u8[(((unsigned short)(1) << ((0xffffU) & 15))) & 3]) & 15))) & 3]))) & 3]))) < (long)(((unsigned long)(0x80000000UL) | (unsigned long)((*p_u32)))))));
    } else {
        v0 = (unsigned long)(((unsigned char)((*p_u32)) + (unsigned char)(((unsigned short)(((unsigned short)(g_s8[1]) << ((a2) & 15))) != (short)(t_s8[(((signed char)(0x12345UL) >> ((v2) & 7))) & 3])))));
    }
    t_s16[(((unsigned long)(t_u16[(((unsigned char)(t_u32[(((unsigned char)(v0) * (unsigned char)((*p_u8)))) & 3]) >> ((v1) & 7))) & 3]) ^ (unsigned long)(v3))) & 3] = (short)(((unsigned short)(v2) % ((unsigned short)(((unsigned char)(((unsigned long)(0x12345UL) ^ (unsigned long)(v2))) >> ((((unsigned short)(t_u32[(((unsigned long)(v0) ^ (unsigned long)(0x10000UL))) & 3]) / ((unsigned short)(2) | 1))) & 7))) | 1)));
    v1 = (unsigned char)(((long)(((unsigned short)(((unsigned char)(v3) + (unsigned char)(g_s32[2]))))) >> (((!(unsigned short)(((unsigned char)(v1) & (unsigned char)(v1))))) & 31)));
    return (short)(((long)(((t_s16[(((unsigned long)(a2) & (unsigned long)(g_s32[3]))) & 3]) || (((signed char)((*p_u8)) >> ((t_u16[(t_u8[(((unsigned long)(0xdeadbeefUL) >= (unsigned char)(0x8000U))) & 3]) & 3]) & 7))))) >> ((t_s32[(t_s8[(((unsigned char)(g_u16[1]))) & 3]) & 3]) & 31)));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (signed char)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (signed char)fz_in[j][4], (unsigned short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((short)fz_in[j][6], (unsigned long)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned long)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (unsigned short)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((long)fz_in[j][15], (signed char)fz_in[j][16], (short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned long)fz_in[j][18], (unsigned short)fz_in[j][19], (signed char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((short)fz_in[j][21], (unsigned long)fz_in[j][22], (unsigned char)fz_in[j][23]);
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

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
    {0x3b66UL, 0x1e0a1UL, 0x9caaUL, 0xa780UL, 0x5b3bUL, 0x7fff3c68UL, 0x14d8UL, 0x8000094fUL, 0x3b40UL, 0xffff1d74UL, 0xdd8UL, 0xdeade24dUL, 0x4c56UL, 0xef48UL, 0xa90cUL, 0x121f6UL, 0x8be3UL, 0x1baedUL, 0xffffd728UL, 0x6a29UL, 0xd242UL, 0x1259UL, 0x92dfUL, 0xeb91UL},
    {0xbabdUL, 0xc1UL, 0xdeadb1dbUL, 0x7fff3977UL, 0x460eUL, 0x5c1bUL, 0xfb4aUL, 0x7fff5ee2UL, 0x9835UL, 0x8000844cUL, 0x502bUL, 0x9997UL, 0x9accUL, 0xdeadb2d1UL, 0xe2aaUL, 0x36c7UL, 0x9714UL, 0x11d73UL, 0xf78UL, 0x4574UL, 0xd037UL, 0x705dUL, 0x6196UL, 0x90aeUL},
    {0x4843UL, 0x19dUL, 0x58e2UL, 0x8000cbf1UL, 0x7fff9991UL, 0xae0eUL, 0xdead6619UL, 0x818bUL, 0x186bcUL, 0x8460UL, 0xf270UL, 0x6005UL, 0xe78UL, 0x1ce82UL, 0xdead9e48UL, 0x662bUL, 0x7fffaeccUL, 0x7fff97dbUL, 0x6e2dUL, 0xe88bUL, 0xffffe5aaUL, 0x145baUL, 0xb11aUL, 0x800058f9UL},
    {0xfda3UL, 0x279cUL, 0x2988UL, 0x1eefUL, 0x8267UL, 0x9088UL, 0xf993UL, 0x767dUL, 0xea51UL, 0x14434UL, 0xb15fUL, 0x1bcf7UL, 0x9bfeUL, 0xf3bcUL, 0xf352UL, 0x12d9UL, 0x8c59UL, 0xde92UL, 0x915fUL, 0xfcbeUL, 0x6bc6UL, 0x1d81UL, 0xafdUL, 0xa833UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x8696c7dUL, 0x6f634a28UL, 0xcc4fe87aUL, 0x5b40960UL, 0x4804ef70UL, 0x80130e3aUL, 0xfb25bd4cUL, 0x9423579eUL, 0x764da0a1UL, 0x77230846UL, 0x6bb79bd2UL, 0x418aaecfUL, 0x588a905dUL, 0xf5a06e68UL, 0xba4ffc27UL, 0x782f7ceaUL, 0xf5aeb505UL, 0xd20c02c0UL, 0x2e94b173UL, 0x351387edUL, 0x2b838875UL, 0xfa04d0e8UL, 0xc3eee047UL, 0x2314fb32UL, 0x8519b9beUL, 0xbb286b80UL, 0xff811aebUL, 0x16e470d2UL, 0xf28cbb87UL, 0xedd36860UL, 0x986a0b9cUL, 0x75ce1504UL, 0xb75980b7UL, 0x47dacb0fUL, 0x9d295b95UL, 0x97dca9d7UL, 0x76499ea9UL, 0x53169cdUL, 0x211d6bf0UL, 0xdd813892UL, 0x8cb90ce2UL, 0xc0c7483cUL, 0xc8ec36a2UL, 0x18e2fa09UL, 0x4a8c3b82UL, 0x60a1fe03UL, 0x653e626bUL, 0x85d1b892UL},
    {0x1f472182UL, 0x89a70a6aUL, 0xa4e54b86UL, 0x41ea2668UL, 0x7dc3fb81UL, 0x86d0606cUL, 0x78a3d055UL, 0xd336aef2UL, 0x512f45bfUL, 0x2f414ca0UL, 0x3e73c8dbUL, 0x6fbf06b9UL, 0xd764807UL, 0x3c7680ddUL, 0x842d8971UL, 0xd3f9e28aUL, 0xbb33835cUL, 0x3527e2a4UL, 0x9259b16fUL, 0x4a2e9a67UL, 0xad180682UL, 0xbf6a5f0fUL, 0x3e61df36UL, 0x34b433eUL, 0xf37e24cdUL, 0x1cb8bf2UL, 0x254a3ac4UL, 0x617cfb5fUL, 0x3f778ad9UL, 0x1c105d14UL, 0xa5df5650UL, 0xa0243eccUL, 0x8f556590UL, 0x58419a06UL, 0x272fb496UL, 0x17ba3740UL, 0x99db1e91UL, 0xc566f7eUL, 0x89814b56UL, 0x3fe1a33fUL, 0xae27396eUL, 0xe899dcb6UL, 0x6e92e540UL, 0x2af370b4UL, 0x9c700ce0UL, 0xfa05fc31UL, 0x74930c62UL, 0xdbccb6fcUL},
    {0xd2016e7eUL, 0x91d961f8UL, 0xd6da0a47UL, 0xa9b2abaUL, 0xfd75c3caUL, 0x31791942UL, 0xde567e00UL, 0x53790eaaUL, 0x3f495b5cUL, 0xe21472dbUL, 0x9fc2c7d1UL, 0xf4720269UL, 0x436912fcUL, 0x864675b7UL, 0xf6fcd7b3UL, 0x4fc7d3fbUL, 0x3f0d6caaUL, 0x6180bc25UL, 0x23d594f8UL, 0x946486d8UL, 0x429f6e02UL, 0x639bbf78UL, 0x7681c562UL, 0xeee06e66UL, 0xb42b3d21UL, 0xa6d3e215UL, 0xc2c83a94UL, 0xfcf49ba0UL, 0x92471c0bUL, 0x8b80aedaUL, 0xd982b79cUL, 0x5dbd5878UL, 0x80bda8e9UL, 0x78facf07UL, 0xc1777bf5UL, 0x365f58f3UL, 0xb978a1c2UL, 0x8a60a5c2UL, 0x1833b119UL, 0x9b6f4f18UL, 0x83402a82UL, 0xfd30d799UL, 0xb865b748UL, 0xdf36903UL, 0xa52f6ebUL, 0x2a214b8eUL, 0x7470cf48UL, 0x3ea58123UL},
    {0x73e87aaeUL, 0xb178ef1eUL, 0xc3e1c8c2UL, 0xecbc37adUL, 0x656e7976UL, 0x2276af6dUL, 0x86ce7ef0UL, 0x7a1798adUL, 0xb68511a3UL, 0xd7193905UL, 0x2e2a20ffUL, 0x16335994UL, 0xcb52ba70UL, 0x9531a3cdUL, 0xc62418dcUL, 0x1d69edb2UL, 0x432b25d5UL, 0xe235da11UL, 0xc76c2d3fUL, 0xdb8cee82UL, 0x2805f1c8UL, 0x290530d6UL, 0x607aa3bfUL, 0xe05a6036UL, 0x40a6b4f8UL, 0x826457d5UL, 0x663ac122UL, 0x4602f0f8UL, 0xf5d39531UL, 0x3d46ae0UL, 0xf2c64741UL, 0xd8be5917UL, 0x67c3320dUL, 0x8b0e3d5UL, 0xa741beb5UL, 0xcd25e6bfUL, 0x77a4890UL, 0x5638b673UL, 0xf6c115b7UL, 0xa59fa93bUL, 0x83f1aa31UL, 0xd1e2a60fUL, 0xa049a507UL, 0xa9c93555UL, 0x8da06778UL, 0xe2707fb1UL, 0xba616bfaUL, 0x327aa632UL},
};

static long f0(short a0, unsigned short a1, unsigned char a2);
static unsigned short f1(unsigned short a0, unsigned char a1, unsigned short a2);
static signed char f2(short a0, unsigned short a1, unsigned long a2);
static unsigned char f3(signed char a0, signed char a1, short a2);
static short f4(short a0, unsigned long a1, short a2);
static long f5(unsigned short a0, unsigned char a1, signed char a2);
static unsigned short f6(short a0, short a1, signed char a2);
static short f7(unsigned char a0, unsigned long a1, unsigned short a2);

static long f0(short a0, unsigned short a1, unsigned char a2)
{
    signed char v0 = (signed char)2;
    unsigned char i1, i2, i3, i4;
    (*p_u16) = (unsigned short)(0x7fffffffUL);
    g_s8[2] = (signed char)((unsigned char)g_s8[2] & (unsigned char)(((unsigned short)(v0) << ((((long)(g_s16[1]) > (unsigned char)(5))) & 15))));
    if (((unsigned long)(((unsigned char)(t_u8[(((unsigned short)(a2) < (signed char)(a1))) & 3]) % ((unsigned char)(g_u32[2]) | 1))) == (unsigned char)(((unsigned long)(g_s16[3]) + (unsigned long)((*p_u16)))))) {
        if (((((unsigned char)(t_s16[(((unsigned short)(g_u32[3]) | (unsigned short)(32767))) & 3]) & (unsigned char)(127))) ? (((unsigned short)(a1) * (unsigned short)(1))) : (((unsigned short)(t_u8[(((unsigned char)(a2) * (unsigned char)(a2))) & 3]) / ((unsigned short)(g_u16[2]) | 1))))) {
            a2 = (unsigned char)(((unsigned short)(((unsigned short)(a0) * (unsigned short)(((unsigned short)(t_u32[(((t_s8[(g_u16[2]) & 3]) || (0x80000000UL))) & 3]) | (unsigned short)(g_u8[2]))))) ^ (unsigned short)(((unsigned short)(((short)(t_s8[(t_u8[(((long)(g_u32[2]) >= (unsigned long)(t_u32[(((unsigned char)(0x10000UL) >> ((a0) & 7))) & 3]))) & 3]) & 3]) < (unsigned short)(255))) & (unsigned short)(7)))));
            v0 = (signed char)(((((unsigned short)((!(unsigned char)(t_u32[(((unsigned long)(t_s16[(((unsigned long)(t_u8[(0x8000U) & 3]))) & 3]) >> ((255) & 31))) & 3]))) != (long)(((short)(128) != (long)(0x10000UL))))) ? (((unsigned short)(((unsigned char)(g_s16[2]))) % ((unsigned short)((((*p_u32)) && (g_s16[3]))) | 1))) : (((unsigned char)(g_u32[1]) ^ (unsigned char)(((t_s16[(((t_s8[(t_s32[(((unsigned short)(a0) != (signed char)(t_u8[(((unsigned char)(g_u32[3]) & (unsigned char)(a1))) & 3]))) & 3]) & 3]) || (v0))) & 3]) ? (a0) : (4660)))))));
            v0 = (signed char)(((((((v0) && (0))) ? ((!(unsigned short)(g_s16[2]))) : (((unsigned char)(g_s32[2]) | (unsigned char)(a2))))) ? (((unsigned long)(((unsigned char)(a1) == (long)(t_u16[(((unsigned char)((*p_u8)))) & 3]))) - (unsigned long)(((32767) || (g_u32[0]))))) : (1)));
        } else {
            g_s32[1] = (long)(((unsigned char)(((signed char)(((unsigned long)(0xdeadbeefUL) & (unsigned long)((*p_u8)))) >> ((((unsigned char)(1) >> ((0xdeadbeefUL) & 7))) & 7))) << (((*p_u8)) & 7)));
        }
        g_s16[0] = (short)(((unsigned char)(((unsigned char)((*p_u16)) == (unsigned char)((*p_u8)))) - (unsigned char)(a0)));
        g_s8[3] = (signed char)(128);
    } else {
        (*p_u8) = (unsigned char)(((unsigned char)(((unsigned short)(((unsigned long)(t_u16[(((short)(g_u32[1]) >> ((t_u8[(((unsigned char)(7) + (unsigned char)(g_s32[3]))) & 3]) & 15))) & 3]) ^ (unsigned long)(a2)))))));
        a0 = (short)((unsigned short)a0 + (unsigned short)((*p_u32)));
    }
    if (((((unsigned long)(v0) != (long)(t_s16[(((unsigned short)(3) - (unsigned short)(t_u16[(((long)(g_s16[3]))) & 3]))) & 3]))) && (((unsigned char)(t_u16[(((unsigned char)(0x10000UL) >> (((*p_u32)) & 7))) & 3]))))) {
        p_u32 = &t_u32[(g_s8[0]) & 3];
        (*p_u8) = (unsigned char)(g_s8[1]);
        a2 = (unsigned char)(((unsigned long)(((long)(((unsigned char)((*p_u8)) & (unsigned char)(t_s32[(((unsigned short)((*p_u8)) != (unsigned long)(0xffffffffUL))) & 3])))))));
    } else {
        a2 = (unsigned char)(0x80000000UL);
        t_s8[(4660) & 3] = (signed char)(((((unsigned short)(((unsigned long)(g_s16[0]) | (unsigned long)(g_s8[0]))) & (unsigned short)(((unsigned char)(a2) + (unsigned char)((*p_u8)))))) ? (((unsigned short)(((7) || (g_s16[2]))) * (unsigned short)((!(unsigned short)(g_u16[0]))))) : (((unsigned short)(t_u32[(g_u8[2]) & 3]) >= (unsigned long)(g_u32[2])))));
    }
    if (((signed char)(2))) {
        a2 = (unsigned char)(((unsigned char)(((unsigned char)(((unsigned long)(a2) < (unsigned char)(t_u16[(((unsigned short)(32767) - (unsigned short)(7))) & 3]))) >> (((*p_u16)) & 7))) * (unsigned char)(((unsigned long)(((unsigned short)(v0) - (unsigned short)(127))) != (short)(((unsigned short)(g_u8[2]) * (unsigned short)((*p_u16))))))));
        (*p_u16) = (unsigned short)(((unsigned short)(((unsigned long)(3) + (unsigned long)(t_u16[((!(unsigned short)(0x8000U))) & 3]))) >> ((((unsigned short)(((unsigned char)(g_s32[0]) >= (unsigned short)((*p_u16)))) - (unsigned short)(((unsigned char)(a2) ^ (unsigned char)(4660))))) & 15)));
        if (0xffffU) {
            t_s16[(((unsigned long)(v0) + (unsigned long)(1))) & 3] = (short)(((((unsigned char)(((signed char)(255))) / ((unsigned char)(((unsigned char)(g_s16[1]) * (unsigned char)(t_s8[(((unsigned char)(t_u8[(((signed char)(t_s8[(((unsigned char)(g_s8[2]) % ((unsigned char)(a0) | 1))) & 3]) <= (signed char)(g_u16[2]))) & 3]) <= (signed char)(5))) & 3]))) | 1))) ? (((unsigned char)(((unsigned char)((*p_u8)) - (unsigned char)(v0))) << ((((unsigned long)(t_s32[(((unsigned char)(256) ^ (unsigned char)(255))) & 3]) ^ (unsigned long)(g_s8[0]))) & 7))) : ((*p_u16))));
            a1 = (unsigned short)(((unsigned long)(((signed char)(((unsigned long)(0x10000UL) + (unsigned long)(a1))) == (long)(((g_s16[2]) ? (g_u32[1]) : (g_s8[1]))))) + (unsigned long)(((unsigned char)(((unsigned short)(32767) ^ (unsigned short)(128))) / ((unsigned char)(((long)(3) >> ((32767) & 31))) | 1)))));
            t_u8[(((signed char)((*p_u8)) >> ((g_u32[3]) & 7))) & 3] = (unsigned char)(0xffffffffUL);
        } else {
            (*p_u32) = (unsigned long)(((unsigned long)(((unsigned short)(((unsigned short)(t_u32[(((unsigned short)(g_u32[0]) - (unsigned short)(t_u32[(a0) & 3]))) & 3]) | (unsigned short)(t_s8[(((1) ? (g_u16[2]) : (5))) & 3]))))) & (unsigned long)(((t_u16[(((unsigned long)(g_u32[2]) < (unsigned long)(a0))) & 3]) && (0xdeadbeefUL)))));
        }
    } else {
        g_s16[0] = (short)((unsigned short)g_s16[0] | (unsigned short)(((a2) ? (((unsigned short)(a2) / ((unsigned short)(g_u32[0]) | 1))) : ((*p_u32)))));
    }
    a2 &= (unsigned char)(v0);
    return (long)(((unsigned short)(((((unsigned long)(g_s32[1]) | (unsigned long)((*p_u16)))) ? (((unsigned short)(v0) & (unsigned short)(g_u16[1]))) : (a1))) >= (unsigned long)(((unsigned long)(a0) == (unsigned char)(((signed char)(v0) >> ((g_u16[3]) & 7)))))));
}

static unsigned short f1(unsigned short a0, unsigned char a1, unsigned short a2)
{
    short v0 = (short)0x8000U;
    long v1 = (long)0xffffU;
    long v2 = (long)0x80000000UL;
    unsigned char v3 = (unsigned char)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    a0 = (unsigned short)(g_s16[2]);
    p_u32 = &t_u32[(((unsigned short)(5) & (unsigned short)(0xdeadbeefUL))) & 3];
    p_u8 = &t_u8[(((unsigned char)(g_u8[3]) & (unsigned char)(g_s8[0]))) & 3];
    g_s32[1] = (long)(v3);
    (*p_u8) = (unsigned char)(1);
    g_s8[3] = (signed char)(((short)(((unsigned short)((~(unsigned long)(0xffffU))) & (unsigned short)(((unsigned long)(t_u16[(t_s16[(((g_s32[2]) && (a1))) & 3]) & 3]) << ((g_u32[1]) & 31))))) < (long)(2)));
    for (i1 = 0; i1 < 2; i1++) {
        (*p_u32) = (unsigned long)(((signed char)(t_s8[(((unsigned char)(7) * (unsigned char)(v0))) & 3])));
        for (i2 = 0; i2 < 2; i2++) {
            v2 = (long)((!(unsigned char)(((long)(((unsigned long)(v0) >> ((t_u16[(t_u32[(g_u16[2]) & 3]) & 3]) & 31)))))));
            t_u16[(((unsigned short)(t_u16[(((t_s32[(((unsigned char)(v1) >> ((0x7fffffffUL) & 7))) & 3]) || (a0))) & 3]) < (signed char)(g_u8[0]))) & 3] = (unsigned short)(127);
            g_u8[0] = (unsigned char)(((unsigned char)(((unsigned char)(((short)(t_s8[(((unsigned char)(t_s32[(((unsigned long)(v0) + (unsigned long)(7))) & 3]) << (((*p_u8)) & 7))) & 3]) >> ((t_u8[(((long)(0x8000U))) & 3]) & 15))) ^ (unsigned char)(((short)(0x12345UL) >> ((128) & 15))))) ^ (unsigned char)((*p_u32))));
        }
        v2 = (long)(((unsigned long)(((unsigned short)(((unsigned long)(t_u8[(((unsigned long)(t_u32[(((unsigned short)((*p_u8)) << ((t_u32[(((unsigned long)(4660) + (unsigned long)(a2))) & 3]) & 15))) & 3]) & (unsigned long)(g_s32[0]))) & 3]) >> ((t_s16[(2) & 3]) & 31))) << ((((unsigned short)(g_s32[0]) << ((7) & 15))) & 15))) - (unsigned long)((~(unsigned long)(v2)))));
    }
    return (unsigned short)(((unsigned short)(((((unsigned char)(t_s32[(a2) & 3]) - (unsigned char)(t_s8[(((unsigned char)(g_u8[3]) % ((unsigned char)(3) | 1))) & 3]))) ? (((unsigned long)(g_u8[0]) == (unsigned long)(t_s32[(((short)(v2) >> (((*p_u32)) & 15))) & 3]))) : (g_s8[0]))) & (unsigned short)(t_u8[(((unsigned char)(t_s8[(f0((*p_u16), g_u8[3], 0xdeadbeefUL)) & 3]) * (unsigned char)(v0))) & 3])));
}

static signed char f2(short a0, unsigned short a1, unsigned long a2)
{
    unsigned short v0 = (unsigned short)0xffffffffUL;
    signed char v1 = (signed char)0xffffU;
    signed char v2 = (signed char)0x8000U;
    unsigned char i1, i2, i3, i4;
    g_u8[3] = (unsigned char)(((unsigned char)(((unsigned char)(((signed char)((*p_u8)))) / ((unsigned char)(((unsigned char)(5) - (unsigned char)(t_u16[(((unsigned short)(256))) & 3]))) | 1))) | (unsigned char)(t_s32[(((unsigned short)(0xffffffffUL) & (unsigned short)(v0))) & 3])));
    a2 ^= (unsigned long)(0x8000U);
    (void)f0(f0(t_u8[(t_s16[(((unsigned char)(a2) % ((unsigned char)(v1) | 1))) & 3]) & 3], 0xffffU, (*p_u32)), ((short)(g_u8[2])), ((unsigned char)(v0) > (long)(t_u8[(((v0) || (0xffffU))) & 3])));
    if (((unsigned long)(((unsigned char)((*p_u16)))) << ((a1) & 31))) {
        (*p_u16) -= (unsigned short)(v2);
    } else {
        a1 = (unsigned short)(((v2) ? (((unsigned char)(((signed char)(a1))) * (unsigned char)(((unsigned char)(a0))))) : (f1(((unsigned long)(0x80000000UL) == (unsigned char)(t_u16[(((unsigned char)(a2) / ((unsigned char)(t_u32[(((unsigned short)(v0) - (unsigned short)(v1))) & 3]) | 1))) & 3])), ((5) ? (t_s16[(((unsigned long)((*p_u8)) << ((v1) & 31))) & 3]) : (0)), ((unsigned short)(t_s32[((*p_u16)) & 3]) | (unsigned short)(g_u8[2]))))));
    }
    if (((unsigned short)(f1(0x7fffffffUL, (*p_u32), 4660)) << ((((unsigned char)((*p_u8)) + (unsigned char)(v1))) & 15))) {
        (*p_u32) = (unsigned long)(((signed char)(((unsigned long)(g_u16[3]) >> (((*p_u16)) & 31)))));
        g_s8[1] = (signed char)(((unsigned long)(4660) == (unsigned long)(((unsigned short)(v0) & (unsigned short)(((unsigned char)(t_u16[(((unsigned long)(g_u32[3]))) & 3])))))));
        p_u32 = &t_u32[(((unsigned short)(0xffffU) * (unsigned short)(3))) & 3];
    } else {
        p_u32 = &t_u32[(((unsigned char)(a1) << ((0xffffU) & 7))) & 3];
        g_s8[2] = (signed char)((unsigned char)g_s8[2] + (unsigned char)(((unsigned long)(((long)((*p_u32)))))));
    }
    return (signed char)(((unsigned short)(((unsigned char)(((long)(v2) >> ((g_s8[2]) & 31))) >= (signed char)(g_u16[3]))) * (unsigned short)(((((t_s32[(((unsigned char)(0xffffU) / ((unsigned char)(t_u16[(a2) & 3]) | 1))) & 3]) && (0x8000U))) ? ((-(unsigned char)(g_u8[3]))) : (((unsigned long)((*p_u32)) & (unsigned long)(v2)))))));
}

static unsigned char f3(signed char a0, signed char a1, short a2)
{
    unsigned char v0 = (unsigned char)255;
    short v1 = (short)32767;
    short v2 = (short)127;
    long v3 = (long)2;
    unsigned char i1, i2, i3, i4;
    if (((unsigned long)(((unsigned short)(0x80000000UL) + (unsigned short)(0x7fffffffUL))) + (unsigned long)(g_u8[2]))) {
        t_u32[(((unsigned long)(t_u16[(((0x8000U) || (t_s8[(((unsigned short)(0x7fffffffUL) ^ (unsigned short)(a2))) & 3]))) & 3]) ^ (unsigned long)(3))) & 3] ^= (unsigned long)(((unsigned long)(((unsigned char)(0x8000U) == (short)(t_s32[(((unsigned short)(a2) % ((unsigned short)(v2) | 1))) & 3]))) ^ (unsigned long)((*p_u8))));
    } else {
        g_u32[0] = (unsigned long)(0x12345UL);
    }
    a0 = (signed char)((unsigned char)a0 - (unsigned char)(((short)(((t_s16[((-(unsigned long)(v0))) & 3]) && (0x80000000UL))) < (long)(f0(3, g_u16[1], 2)))));
    t_s16[(((unsigned char)(1) / ((unsigned char)(32767) | 1))) & 3] = (short)(((unsigned short)(t_s32[(f0(0x80000000UL, 2, t_s16[(g_u32[0]) & 3])) & 3]) / ((unsigned short)(((long)(((unsigned short)(t_u8[(((unsigned short)(v0) | (unsigned short)(32767))) & 3]) ^ (unsigned short)(2))) <= (signed char)(((unsigned long)(g_u8[2]))))) | 1)));
    return (unsigned char)(f1(((long)(0xffffU) < (short)(((unsigned char)(g_s8[1]) & (unsigned char)(g_s32[3])))), ((unsigned short)(((unsigned long)(0xffffffffUL) != (short)(g_s16[2]))) * (unsigned short)(((long)(t_s32[(((unsigned long)(0xffffU) >= (short)(g_s16[1]))) & 3])))), (~(unsigned long)(((short)(a2) >> (((*p_u8)) & 15))))));
}

static short f4(short a0, unsigned long a1, short a2)
{
    signed char v0 = (signed char)0x12345UL;
    unsigned short v1 = (unsigned short)0x10000UL;
    long v2 = (long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        v1 = (unsigned short)(a2);
        (void)f0((~(unsigned short)(0x80000000UL)), ((long)(v1)), ((long)(g_u16[0]) == (unsigned long)(0x10000UL)));
    }
    if (((unsigned short)(f0(t_s16[(((unsigned short)(v1) * (unsigned short)(t_u32[((!(unsigned char)(0xffffU))) & 3]))) & 3], a1, v2)) % ((unsigned short)(((a0) ? ((*p_u16)) : (v2))) | 1))) {
        if (((unsigned long)(((long)(127) >> ((g_u32[0]) & 31))) << ((((unsigned char)(a0) ^ (unsigned char)(0x12345UL))) & 31))) {
            t_s8[(((unsigned short)(0x10000UL) & (unsigned short)(t_s8[((*p_u16)) & 3]))) & 3] = (signed char)(f2(((unsigned long)(((signed char)(0xdeadbeefUL) >> ((a0) & 7))) << ((((unsigned long)((*p_u32)))) & 31)), ((unsigned long)(((unsigned long)(g_u32[0]) & (unsigned long)(g_u8[0])))), ((unsigned long)(0xffffffffUL) != (unsigned long)(v0))));
        } else {
            (*p_u16) = (unsigned short)(((short)(((unsigned char)(((long)(t_s8[(((long)(t_s8[(f2(t_s8[(((unsigned long)(a0) + (unsigned long)(32767))) & 3], g_u16[1], t_u16[(((unsigned char)(a1) ^ (unsigned char)(7))) & 3])) & 3]) > (signed char)(t_u16[(7) & 3]))) & 3]))) * (unsigned char)(t_u8[(((unsigned char)(256) ^ (unsigned char)(4660))) & 3]))) < (signed char)(f2(g_u16[2], ((a2) ? (a0) : (a0)), ((unsigned char)(v1) * (unsigned char)(a1))))));
        }
    } else {
        for (i2 = 0; i2 < 3; i2++) {
            (*p_u8) = (unsigned char)(((((unsigned long)(t_u8[(((unsigned char)(t_s16[(t_s32[(((unsigned long)(1))) & 3]) & 3]) << (((*p_u16)) & 7))) & 3]) | (unsigned long)(((long)((*p_u16)) >> ((v0) & 31))))) ? ((!(unsigned long)(t_s8[(((unsigned short)(t_s16[(((unsigned short)(v0) <= (short)(t_u32[(((unsigned char)(g_u32[1]) - (unsigned char)(t_s32[(((unsigned short)(v0) >> ((v1) & 15))) & 3]))) & 3]))) & 3]) ^ (unsigned short)((*p_u32)))) & 3]))) : (((unsigned short)(((unsigned long)(0xffffffffUL) & (unsigned long)(t_s16[(((unsigned char)(t_u16[(((unsigned long)(g_s16[2]) >> ((t_u32[(((unsigned short)(v2) % ((unsigned short)(g_u32[0]) | 1))) & 3]) & 31))) & 3]) & (unsigned char)(0))) & 3]))) & (unsigned short)(((unsigned short)(g_s32[1]) - (unsigned short)(t_u16[(((unsigned long)(4660))) & 3])))))));
            g_u32[1] = (unsigned long)(256);
        }
    }
    g_s32[1] = (long)(((unsigned short)(((unsigned char)(((unsigned char)(v0) / ((unsigned char)(0x8000U) | 1))) ^ (unsigned char)(((unsigned short)(t_s16[((-(unsigned short)(2))) & 3]) / ((unsigned short)(t_s16[(3) & 3]) | 1)))))));
    g_s16[3] = (short)(((unsigned char)(((signed char)(((0x10000UL) && (t_s8[(g_u16[0]) & 3]))) < (unsigned short)(((unsigned long)((*p_u8)) << ((a2) & 31))))) + (unsigned char)(((unsigned long)(v0) >> ((((short)(g_u8[1]) > (unsigned short)(t_s8[(t_u8[(((unsigned short)(v2) >> ((0xffffffffUL) & 15))) & 3]) & 3]))) & 31)))));
    return (short)(0xffffU);
}

static long f5(unsigned short a0, unsigned char a1, signed char a2)
{
    unsigned long v0 = (unsigned long)0x10000UL;
    signed char v1 = (signed char)0x12345UL;
    unsigned long v2 = (unsigned long)0x12345UL;
    long v3 = (long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    v3 = (long)(((unsigned char)(((unsigned short)(((unsigned long)(0) == (unsigned short)(v3))))) << ((((unsigned char)((*p_u8)))) & 7)));
    for (i1 = 0; i1 < 5; i1++) {
        a1 = (unsigned char)(((long)(v3) != (long)(((unsigned long)(((unsigned short)(256) * (unsigned short)(256))) | (unsigned long)((*p_u8))))));
    }
    (*p_u16) = (unsigned short)(((short)(((long)(((t_s8[(((g_s8[3]) || (t_s16[(((unsigned short)(0x7fffffffUL))) & 3]))) & 3]) && ((*p_u16)))))) >> ((((unsigned char)(f4(g_u8[2], (*p_u32), a1)) / ((unsigned char)(((short)((*p_u8)))) | 1))) & 15)));
    a1 = (unsigned char)(((((short)(((a0) || (v3))) >> ((((unsigned char)(a2))) & 15))) || (((long)(t_s16[(((v0) ? (a0) : (g_s32[0]))) & 3]) == (long)(((short)(v2) >> ((t_u32[(((g_s32[2]) ? (g_s32[2]) : (g_s8[2]))) & 3]) & 15)))))));
    t_s8[(g_s16[1]) & 3] = (signed char)(((unsigned char)(f1(t_s16[(((unsigned short)(g_s8[2]) >> ((t_u32[(((unsigned char)(a1) % ((unsigned char)(t_u8[(g_s32[1]) & 3]) | 1))) & 3]) & 15))) & 3], ((unsigned short)(g_s8[0]) % ((unsigned short)(0x80000000UL) | 1)), t_u32[(((short)(v0) >> ((g_u16[3]) & 15))) & 3])) > (unsigned char)(((((signed char)(g_s32[3]))) ? (((unsigned short)(t_s32[(((v0) || (a2))) & 3]) - (unsigned short)(t_u32[(((signed char)(0x7fffffffUL))) & 3]))) : (7)))));
    t_u16[(((unsigned char)(v2) % ((unsigned char)(a0) | 1))) & 3] = (unsigned short)(((unsigned char)(((unsigned long)(((unsigned short)(v0) - (unsigned short)(g_s32[0]))))) * (unsigned char)(((long)(((long)(a2) >> ((v0) & 31))) > (signed char)(((short)(t_s32[((*p_u8)) & 3])))))));
    return (long)(1);
}

static unsigned short f6(short a0, short a1, signed char a2)
{
    signed char v0 = (signed char)1;
    long v1 = (long)3;
    unsigned short v2 = (unsigned short)256;
    unsigned char i1, i2, i3, i4;
    if (((short)(((unsigned char)(g_u16[1]) << ((g_u16[2]) & 7))))) {
        if (((unsigned char)(((unsigned long)(t_s16[(a0) & 3]) + (unsigned long)(a1))) ^ (unsigned char)(a1))) {
            g_u16[3] = (unsigned short)(((unsigned long)(((unsigned char)(((unsigned char)(v1) != (unsigned short)(127))) + (unsigned char)(f5(t_u8[(v2) & 3], g_s16[0], t_s32[(((unsigned long)(0xdeadbeefUL))) & 3])))) - (unsigned long)(((long)(4660)))));
            (*p_u8) = (unsigned char)(t_u16[(((unsigned short)(g_s8[1]) << ((t_s16[(((unsigned short)(t_u16[(4660) & 3]) % ((unsigned short)(g_u32[1]) | 1))) & 3]) & 15))) & 3]);
            t_u16[(((a0) ? (g_u16[2]) : (v1))) & 3] = (unsigned short)(0xdeadbeefUL);
        } else {
            v2 = (unsigned short)(v2);
            t_u32[(((short)(a1))) & 3] = (unsigned long)(((unsigned long)(t_s8[(((unsigned char)(v2) & (unsigned char)(256))) & 3])));
        }
        if ((!(unsigned char)(((4660) ? (a1) : (t_u8[(((unsigned short)(g_s32[1]) + (unsigned short)(0x8000U))) & 3]))))) {
            (*p_u8) = (unsigned char)(((unsigned long)(((unsigned char)(f5(v1, a1, (*p_u16))))) << ((((unsigned char)(((signed char)(v2) >= (unsigned short)(g_s32[2]))) | (unsigned char)(((unsigned short)(127) / ((unsigned short)(128) | 1))))) & 31)));
        } else {
            t_u16[(((unsigned char)(a1) ^ (unsigned char)(a1))) & 3] = (unsigned short)(((unsigned short)(g_u16[2]) / ((unsigned short)(t_s8[(((unsigned long)(g_u16[3]) < (unsigned short)(2))) & 3]) | 1)));
        }
    } else {
        (*p_u32) = (unsigned long)(((unsigned short)(0xdeadbeefUL)));
    }
    g_s32[3] = (long)((*p_u16));
    (*p_u32) = (unsigned long)(((unsigned char)(v2) % ((unsigned char)(((unsigned char)(((unsigned long)(a1) > (signed char)(1))) & (unsigned char)(((signed char)(0x7fffffffUL))))) | 1)));
    if (((unsigned short)(((unsigned long)(2) << ((0) & 31))))) {
        for (i2 = 0; i2 < 1; i2++) {
            t_s8[(((unsigned long)(0x12345UL) >> ((g_u32[0]) & 31))) & 3] = (signed char)(0x10000UL);
            g_s32[2] = (long)(((unsigned char)(f5(((unsigned char)((*p_u16)) * (unsigned char)(0x8000U)), t_u16[(((signed char)(g_s32[0]) >> ((0x8000U) & 7))) & 3], ((v1) ? (g_s32[3]) : (v1)))) * (unsigned char)(0)));
        }
    } else {
        (void)f3(f4(0x80000000UL, v1, a0), ((short)((*p_u16)) <= (short)(t_u16[(((signed char)(v2) < (short)(t_s16[(((unsigned long)(g_u8[0]) - (unsigned long)(2))) & 3]))) & 3])), ((g_s16[3]) && (t_s8[(a0) & 3])));
    }
    a0 = (short)(((unsigned long)(v0) | (unsigned long)(((unsigned char)(7) % ((unsigned char)(((unsigned char)(t_s16[(((unsigned char)((*p_u16)) - (unsigned char)(g_u32[2]))) & 3]) & (unsigned char)(a1))) | 1)))));
    v1 = (long)(((unsigned long)(((unsigned char)(((unsigned char)(a1) & (unsigned char)((*p_u8)))) * (unsigned char)(a2)))));
    t_u8[(((unsigned short)(255) >> ((t_s16[(((unsigned long)(g_s8[1]) >> ((3) & 31))) & 3]) & 15))) & 3] = (unsigned char)(((signed char)(v0) == (unsigned long)((!(unsigned short)(a1)))));
    return (unsigned short)(f0(((unsigned short)(((unsigned short)(256) % ((unsigned short)(t_s8[(((unsigned long)((*p_u16)) + (unsigned long)(a0))) & 3]) | 1))) / ((unsigned short)(((unsigned short)(0x10000UL) << ((g_u16[2]) & 15))) | 1)), ((unsigned short)(f5(t_s16[(((long)(v1) >> ((t_u32[(((unsigned long)(t_u16[(((short)((*p_u32)) < (unsigned short)(0))) & 3]) - (unsigned long)(g_u32[1]))) & 3]) & 31))) & 3], g_s8[1], g_s32[1])) / ((unsigned short)(f1(g_s16[2], g_u16[3], t_s8[(((signed char)(g_s16[0]))) & 3])) | 1)), ((unsigned short)((*p_u8)) | (unsigned short)(a1))));
}

static short f7(unsigned char a0, unsigned long a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        g_s8[3] = (signed char)((unsigned char)g_s8[3] + (unsigned char)(((short)(g_s16[1]))));
        p_u8 = &t_u8[(((unsigned short)(a0) % ((unsigned short)(0xffffU) | 1))) & 3];
        g_s8[1] = (signed char)(((unsigned char)(((unsigned short)((*p_u32)) ^ (unsigned short)(((unsigned long)(t_u32[(((short)(t_u32[(g_u32[1]) & 3]))) & 3]) << ((3) & 31))))) % ((unsigned char)(a2) | 1)));
    }
    (void)f4(((0x7fffffffUL) ? (t_s16[(((unsigned long)(t_s32[(256) & 3]) ^ (unsigned long)(0x7fffffffUL))) & 3]) : (255)), v0, ((unsigned short)((*p_u16))));
    if (((long)(((g_u8[2]) || (0x10000UL))) >> (((((*p_u32)) || (t_s16[(v0) & 3]))) & 31))) {
        for (i2 = 0; i2 < 2; i2++) {
            g_s16[1] = (short)(((short)(g_s16[1])));
            a2 = (unsigned short)(a1);
        }
        p_u8 = &t_u8[(((unsigned long)(a1) << ((t_s16[(((g_u8[2]) && (a0))) & 3]) & 31))) & 3];
        (*p_u8) = (unsigned char)(((unsigned long)(f5(((short)((*p_u32))), (*p_u16), 1)) << ((f3(((signed char)((*p_u32)) >> (((*p_u16)) & 7)), f2(2, (*p_u8), 0xffffU), f1(g_s8[3], t_u32[(g_u8[0]) & 3], a1))) & 31)));
    } else {
        for (i2 = 0; i2 < 2; i2++) {
            a0 = (unsigned char)(((unsigned short)(((unsigned short)(g_u32[0]) ^ (unsigned short)(((unsigned char)((*p_u8)) | (unsigned char)(t_u16[(((short)(0x7fffffffUL) <= (long)((*p_u16)))) & 3]))))) / ((unsigned short)(((unsigned long)(t_u16[(((a2) ? (256) : (g_u8[2]))) & 3]) << ((((unsigned short)(v0) * (unsigned short)((*p_u32)))) & 31))) | 1)));
            (*p_u8) = (unsigned char)(g_u16[0]);
        }
        (*p_u32) = (unsigned long)(((unsigned char)(a2) << ((3) & 7)));
    }
    a1 = (unsigned long)(t_u32[(f0(v0, (*p_u32), a2)) & 3]);
    return (short)(((unsigned short)(((unsigned long)(((unsigned long)(g_u32[3]) - (unsigned long)((*p_u16)))))) | (unsigned short)(((unsigned long)(f6(g_s32[0], a1, 2)) + (unsigned long)(a1)))));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((short)fz_in[j][0], (unsigned short)fz_in[j][1], (unsigned char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte(); break;
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (unsigned char)fz_in[j][4], (unsigned short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((short)fz_in[j][6], (unsigned short)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (signed char)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((short)fz_in[j][12], (unsigned long)fz_in[j][13], (short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned short)fz_in[j][15], (unsigned char)fz_in[j][16], (signed char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((short)fz_in[j][18], (short)fz_in[j][19], (signed char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (unsigned long)fz_in[j][22], (unsigned short)fz_in[j][23]);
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

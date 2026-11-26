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
    {0x737eUL, 0x836eUL, 0xf620UL, 0xdeadb204UL, 0x60caUL, 0x7ffff445UL, 0x8d27UL, 0x6587UL, 0x80cfUL, 0xffffab2aUL, 0x78a5UL, 0xe082UL, 0x188UL, 0x18a49UL, 0x1f28UL, 0xe4acUL, 0x4ba3UL, 0x464UL, 0x6a96UL, 0x80008593UL, 0xb25aUL, 0xf9f7UL, 0x4586UL, 0xa142UL},
    {0xb63cUL, 0xffffacaaUL, 0xdb04UL, 0x6e0dUL, 0x40dbUL, 0x9af4UL, 0x7fff0bc6UL, 0x7fff3e22UL, 0xeb5UL, 0x7fffc520UL, 0x4714UL, 0x7d70UL, 0x56dUL, 0xc9b4UL, 0x15261UL, 0xdeadbe00UL, 0xded4UL, 0x8000db97UL, 0x1140cUL, 0xec90UL, 0x1d46UL, 0x7fff5276UL, 0xdead155aUL, 0x4c5bUL},
    {0xffffdde6UL, 0xd5c0UL, 0x5ebcUL, 0x4851UL, 0xd6a4UL, 0x8000a51cUL, 0xe6f0UL, 0x882bUL, 0xf2a3UL, 0xffff8ce0UL, 0xdead53a1UL, 0xdead4f4dUL, 0xaee0UL, 0xd73fUL, 0x9f8aUL, 0x1e95UL, 0x15325UL, 0x496cUL, 0xe1e3UL, 0x3cfcUL, 0x94e0UL, 0x65dcUL, 0x80004530UL, 0xf471UL},
    {0x39aeUL, 0x5efbUL, 0x3ef7UL, 0x800015dbUL, 0x2a3aUL, 0xdaaaUL, 0x27b7UL, 0xd093UL, 0x4582UL, 0xffffce62UL, 0x975eUL, 0x5075UL, 0x8000248eUL, 0xffff212cUL, 0xbca0UL, 0xd7b5UL, 0xe670UL, 0x705eUL, 0xdeadf849UL, 0xc23fUL, 0x730aUL, 0xdead8bc7UL, 0xe2c7UL, 0x3cb1UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xef1ea925UL, 0xcbed8f99UL, 0x4d258111UL, 0x2905ae28UL, 0x5b140b98UL, 0xf413f55dUL, 0xc2dc2e22UL, 0x3cf73b9bUL, 0x5f7a1110UL, 0x92efa5e0UL, 0x9eda6bb5UL, 0x7d467b7dUL, 0xe769d043UL, 0x60cb1cb7UL, 0xd46c3e75UL, 0xc68029d9UL, 0xc6cf3f2dUL, 0xfe7d059fUL, 0x7aad9fcdUL, 0x139a713cUL, 0x8b8d1244UL, 0x50f01d04UL, 0x34e26263UL, 0x7a6c9d69UL, 0xfbb0bc82UL, 0x7ea36889UL, 0x2831010bUL, 0x4359700fUL, 0xf0741441UL, 0x2d9a0f43UL, 0xe7ea7048UL, 0xe53798d7UL, 0x6c1c91f4UL, 0xe942af72UL, 0x1651598bUL, 0x2fe01d3fUL, 0xff54b130UL, 0x9452844UL, 0xa65a3b0aUL, 0x8dc9ca1UL, 0xa43910a8UL, 0x9d3659a1UL, 0x359f66e3UL, 0x3801a1a2UL, 0x922b7b1bUL, 0x61072272UL, 0x20cbc5fcUL, 0x79eeb732UL},
    {0x9c3dc8b2UL, 0x82456147UL, 0xfb3e23aeUL, 0x7b9894d4UL, 0xc9209aabUL, 0x8e243a9aUL, 0xb280d5adUL, 0x67523773UL, 0x9f6a38f3UL, 0x93776dbfUL, 0x27c40efUL, 0xeed049e4UL, 0xbe8e0c52UL, 0x8c6b5f05UL, 0x43a0b355UL, 0x8349c88bUL, 0x49a57a07UL, 0x3591e30dUL, 0x911e0629UL, 0xbe364dc6UL, 0x5de448f1UL, 0x49f37531UL, 0x9dff1257UL, 0x80fd6591UL, 0xbcb1dbb6UL, 0x987ffacdUL, 0x3090dc00UL, 0x112310adUL, 0x6c425694UL, 0xf9dfd5b1UL, 0x78baf2bbUL, 0xc5b6b8c5UL, 0x4be44c50UL, 0x3d07b901UL, 0xcbad8042UL, 0x4f85a4faUL, 0xf3c484a0UL, 0xf11c385eUL, 0xe6091dcfUL, 0x1613d9b4UL, 0x3150e940UL, 0xc085f69eUL, 0xe4e4609cUL, 0xefd5e5d8UL, 0x718099c2UL, 0x2f1988a8UL, 0x991fc3a2UL, 0xf89ff059UL},
    {0x67520e52UL, 0xd73261caUL, 0xc92d628eUL, 0x61bb614UL, 0xcbbfe2f5UL, 0x1fbc5a81UL, 0x2328ed26UL, 0xf08d64b4UL, 0x53bc6272UL, 0xe918ef82UL, 0xa4f1d655UL, 0x7b13fe47UL, 0x420fde08UL, 0x535d32dcUL, 0xd4ef8653UL, 0x4055daf0UL, 0x17725b19UL, 0xd801b23fUL, 0xc7b64554UL, 0xc8684335UL, 0x3d688287UL, 0x1de3a7dUL, 0x2d53c653UL, 0x45ce773aUL, 0x4f226f0dUL, 0x25196980UL, 0xd5fa0aceUL, 0x173e2c00UL, 0x2da303feUL, 0xe8727b2dUL, 0x47c6ff2cUL, 0x321d2d0fUL, 0x41953105UL, 0xdd7d994bUL, 0x72c6a05aUL, 0x9e793e70UL, 0x43a15f38UL, 0x128d81a1UL, 0x73765bdUL, 0x23c77445UL, 0xf3ec0939UL, 0x100bae4cUL, 0x1b87f848UL, 0x9afba7c0UL, 0x60dbce61UL, 0x64302171UL, 0x2790c4f6UL, 0x2a49afedUL},
    {0xb35a9f10UL, 0x7f9a24acUL, 0xc12ee702UL, 0xe509c0c6UL, 0xf2323a43UL, 0x109ea666UL, 0x9be5cf73UL, 0x760a46b6UL, 0x4238c45cUL, 0xe90e84b5UL, 0x7f6842d7UL, 0x74db62fbUL, 0xcbf91e0eUL, 0xf55fcc9aUL, 0xeb524970UL, 0x3b620082UL, 0xeb944aefUL, 0xdf68962bUL, 0xdf441458UL, 0x742faebcUL, 0xa75175aeUL, 0x50edaf3cUL, 0xe649250dUL, 0x913ecbaaUL, 0x27ff14eeUL, 0x3bf3c760UL, 0x2712cdddUL, 0x33e652bUL, 0x85c19842UL, 0x2932397aUL, 0xbb05de54UL, 0x5bfa45e5UL, 0x761cde7aUL, 0x45f3613eUL, 0x13a03f78UL, 0x2456225cUL, 0xe77919d2UL, 0xde985b5aUL, 0x4717766bUL, 0x8a362cf3UL, 0x212252aaUL, 0xa2d883e2UL, 0x46ed2724UL, 0xb708c710UL, 0x3d7fe3a3UL, 0x5d9de9a7UL, 0x24164cd6UL, 0x97453996UL},
};

static unsigned short f0(long a0, long a1, signed char a2);
static long f1(unsigned long a0, signed char a1, short a2);
static unsigned char f2(unsigned char a0, unsigned char a1, long a2);
static unsigned short f3(signed char a0, unsigned char a1, unsigned long a2);
static short f4(unsigned long a0, signed char a1, unsigned long a2);
static unsigned short f5(unsigned short a0, signed char a1, unsigned short a2);
static signed char f6(unsigned char a0, signed char a1, long a2);
static unsigned short f7(unsigned long a0, unsigned char a1, long a2);

static unsigned short f0(long a0, long a1, signed char a2)
{
    short v0 = (short)128;
    short v1 = (short)2;
    long v2 = (long)256;
    short v3 = (short)32767;
    unsigned char i1, i2, i3, i4;
    (*p_u16) = (unsigned short)(((unsigned long)(v1) | (unsigned long)(((unsigned long)((~(unsigned char)(t_u32[(0x10000UL) & 3]))) + (unsigned long)(((t_u16[(v2) & 3]) ? (g_u8[1]) : (256)))))));
    if (((((unsigned long)(a0) + (unsigned long)(g_u32[3]))) ? (((unsigned long)((*p_u16)) != (unsigned long)(0))) : (((unsigned long)(g_s8[2]) << ((v0) & 31))))) {
        v0 = (short)(g_u16[1]);
        (*p_u16) = (unsigned short)(((((unsigned short)(((long)(t_s8[(((g_u8[3]) ? (v3) : (v0))) & 3]) >> ((a0) & 31))) << ((((unsigned char)(v1) != (unsigned long)(t_u16[(((g_s8[0]) && (g_s32[3]))) & 3]))) & 15))) ? (g_s16[1]) : (((unsigned short)(((unsigned char)(a2) / ((unsigned char)(g_s16[3]) | 1))) - (unsigned short)(((unsigned short)(0x7fffffffUL) & (unsigned short)(127)))))));
    } else {
        g_s8[0] = (signed char)(((unsigned char)(((unsigned short)((*p_u16)) * (unsigned short)(((unsigned long)(t_s32[(((unsigned short)((*p_u32)) % ((unsigned short)(v0) | 1))) & 3]) >> ((0x8000U) & 31))))) * (unsigned char)(v2)));
        g_s8[0] = (signed char)(((unsigned long)(g_s16[2]) << ((((unsigned char)(((short)(t_u32[(g_s8[3]) & 3]))) < (signed char)(0xffffU))) & 31)));
    }
    return (unsigned short)(((unsigned char)(a2) << ((((short)(((signed char)(t_u32[(((unsigned short)(5) << ((t_u32[(t_s8[(a1) & 3]) & 3]) & 15))) & 3]) >> ((g_s16[0]) & 7))) >> ((t_s8[(((unsigned char)(t_u16[(((unsigned long)(255) | (unsigned long)(v1))) & 3]) ^ (unsigned char)(0xffffffffUL))) & 3]) & 15))) & 7)));
}

static long f1(unsigned long a0, signed char a1, short a2)
{
    unsigned char v0 = (unsigned char)4660;
    long v1 = (long)0xffffU;
    unsigned char i1, i2, i3, i4;
    v0 -= (unsigned char)(((unsigned long)(((unsigned char)(2) >> ((4660) & 7))) >> ((((unsigned char)(t_u8[(((unsigned char)(5) << ((g_u8[1]) & 7))) & 3]) | (unsigned char)(4660))) & 31)));
    a2 = (short)(((unsigned long)(((unsigned char)(((unsigned short)((*p_u16)) & (unsigned short)(g_u32[2]))) >> ((((32767) && (v1))) & 7))) + (unsigned long)(((unsigned char)(((unsigned char)(t_u32[(g_s32[2]) & 3]) & (unsigned char)(g_s8[0]))) * (unsigned char)(((t_s16[(f0(a0, v1, 0x12345UL)) & 3]) ? (t_u32[(((unsigned char)(a1) * (unsigned char)(g_u32[2]))) & 3]) : (v0)))))));
    (void)f0(t_s8[(((g_u8[0]) ? (g_u16[0]) : (g_u32[1]))) & 3], ((unsigned char)(g_s32[2]) & (unsigned char)(g_u32[2])), ((unsigned short)(4660) ^ (unsigned short)(g_u16[3])));
    if (a1) {
        p_u16 = &t_u16[(f0(a2, v1, v0)) & 3];
        for (i2 = 0; i2 < 4; i2++) {
            g_u32[0] = (unsigned long)((~(unsigned short)(((unsigned long)(((long)(3))) | (unsigned long)(((g_s8[1]) && (g_s16[1])))))));
            v0 = (unsigned char)(((unsigned long)(((unsigned long)(((unsigned long)((*p_u16)) ^ (unsigned long)((*p_u16)))) << ((f0(t_u32[(128) & 3], v1, a0)) & 31))) << ((((unsigned short)(((t_u32[(((unsigned short)(0xdeadbeefUL) / ((unsigned short)((*p_u16)) | 1))) & 3]) && (0x12345UL))) & (unsigned short)(((unsigned short)(t_u32[(0x12345UL) & 3]) & (unsigned short)(v1))))) & 31)));
        }
    } else {
        g_s8[1] = (signed char)(((unsigned short)(v1) * (unsigned short)(((unsigned long)(((4660) ? (t_s16[(v1) & 3]) : (v0))) - (unsigned long)(((a2) ? (v1) : ((*p_u8))))))));
        if (((unsigned long)(((unsigned short)(v0) < (short)(a1))) << ((((unsigned char)(t_s16[((*p_u8)) & 3]) * (unsigned char)(t_u16[(f0(2, 127, v0)) & 3]))) & 31))) {
            g_u32[3] = (unsigned long)((-(unsigned char)(((unsigned short)(((unsigned long)(127))) + (unsigned short)(f0(g_u16[2], g_u16[1], a0))))));
        } else {
            t_u16[(((unsigned short)((*p_u32)) & (unsigned short)(a1))) & 3] = (unsigned short)(((unsigned long)(((unsigned char)(0x80000000UL) + (unsigned char)(((unsigned short)(t_s16[((((*p_u32)) && (g_s8[2]))) & 3]) + (unsigned short)(v1))))) >= (long)(((unsigned long)(t_u32[(((unsigned short)(5))) & 3]) << ((((unsigned short)(t_s32[(((unsigned short)(255) + (unsigned short)(0x12345UL))) & 3]) > (unsigned short)(t_u32[(((unsigned short)(a1) | (unsigned short)(v0))) & 3]))) & 31)))));
        }
    }
    return (long)(((unsigned char)(((unsigned char)(((long)(32767) == (unsigned long)(0xffffffffUL))) / ((unsigned char)(((unsigned long)(v0) & (unsigned long)(t_u32[(((unsigned char)(t_u32[(((unsigned short)(v1) >> ((a2) & 15))) & 3]) / ((unsigned char)(g_u32[0]) | 1))) & 3]))) | 1))) + (unsigned char)(((short)(((unsigned short)(g_u16[3]) * (unsigned short)(a1))) >> ((((unsigned short)(1) % ((unsigned short)((*p_u32)) | 1))) & 15)))));
}

static unsigned char f2(unsigned char a0, unsigned char a1, long a2)
{
    long v0 = (long)0xffffffffUL;
    signed char v1 = (signed char)1;
    signed char v2 = (signed char)0xffffU;
    unsigned short v3 = (unsigned short)128;
    unsigned char i1, i2, i3, i4;
    if (0) {
        if (a0) {
            g_s8[0] = (signed char)(t_u32[(g_u32[3]) & 3]);
            (*p_u8) = (unsigned char)(127);
            g_u8[2] = (unsigned char)(0);
        } else {
            g_u16[3] = (unsigned short)(((g_u8[1]) ? (((unsigned long)(((unsigned short)(g_u16[3]) / ((unsigned short)(a2) | 1))) >> ((((unsigned short)(0xffffU) - (unsigned short)(v0))) & 31))) : (((unsigned short)(g_u8[3]) * (unsigned short)(((signed char)((*p_u8)) >> ((t_s8[(((unsigned long)(a2) < (long)((*p_u32)))) & 3]) & 7)))))));
            t_u16[(((unsigned char)(t_u8[(((unsigned short)(t_u32[(t_s16[(((short)(t_s8[(((unsigned char)(t_u16[(((unsigned short)(1) >> ((g_s32[3]) & 15))) & 3]) << ((g_s8[0]) & 7))) & 3]) > (unsigned long)(g_u32[0]))) & 3]) & 3]) % ((unsigned short)(t_u16[(f0(32767, a0, t_s32[((!(unsigned short)(t_u32[(((unsigned char)(0xffffffffUL) >> (((*p_u16)) & 7))) & 3]))) & 3])) & 3]) | 1))) & 3]) - (unsigned char)(2))) & 3] = (unsigned short)(((signed char)((-(unsigned short)(g_s16[1]))) != (unsigned char)(((unsigned short)(v0) == (long)(((unsigned short)(v1) >> ((t_s8[(((signed char)(a1))) & 3]) & 15)))))));
        }
        if (((unsigned long)(127) & (unsigned long)(t_s8[(((unsigned long)(a1))) & 3]))) {
            v1 = (signed char)(((unsigned short)(256)));
        } else {
            (*p_u8) = (unsigned char)(((signed char)(((unsigned char)(((unsigned long)((*p_u32)) >> (((*p_u8)) & 31))) << ((((unsigned short)(g_s32[2]) + (unsigned short)(g_s16[0]))) & 7)))));
            t_s8[(((v0) ? (0x7fffffffUL) : (a0))) & 3] = (signed char)(((unsigned short)(((signed char)((!(unsigned char)(g_u16[0]))))) * (unsigned short)(((signed char)(((unsigned long)((*p_u16)))) >> (((-(unsigned short)(v1))) & 7)))));
        }
    } else {
        v1 = (signed char)(f0(((((unsigned long)(t_u8[(((unsigned char)(1) & (unsigned char)(g_s16[2]))) & 3]) & (unsigned long)(g_u32[1]))) || (t_u32[(f1(t_s16[(t_u8[(((short)(t_u16[(((unsigned long)(v3) | (unsigned long)(g_u16[2]))) & 3]) >= (short)(g_s32[0]))) & 3]) & 3], 32767, (*p_u16))) & 3])), ((((unsigned long)(g_u32[0]) + (unsigned long)(a2))) ? (((t_u16[(((unsigned short)(g_u32[1]) * (unsigned short)(0x8000U))) & 3]) ? (v0) : (t_s32[(((short)(128) >> ((t_u16[(((unsigned long)(0))) & 3]) & 15))) & 3]))) : (((signed char)(g_s8[3])))), ((unsigned long)(((t_u16[(((g_s32[0]) && (0x12345UL))) & 3]) ? (0x10000UL) : (g_u8[1]))) << ((((unsigned long)(5) - (unsigned long)(0xffffU))) & 31))));
        if (((unsigned long)(f1(0, t_u32[(((unsigned long)(g_u16[0]) << ((a1) & 31))) & 3], (*p_u32))) >> ((((signed char)(3) >> ((2) & 7))) & 31))) {
            g_u16[3] = (unsigned short)(((unsigned long)((!(unsigned long)(t_s32[(1) & 3]))) + (unsigned long)(((unsigned short)(((long)((*p_u16)))) >= (signed char)(((unsigned short)(a2)))))));
            v0 = (long)(((short)(((signed char)(((unsigned short)(7) / ((unsigned short)(32767) | 1)))))));
        } else {
            (*p_u16) = (unsigned short)(((signed char)(((v1) && (((signed char)((*p_u8)) >= (unsigned short)(0x10000UL))))) != (unsigned short)(g_u32[1])));
        }
    }
    a1 |= (unsigned char)(((unsigned short)(((unsigned char)(g_u16[1]) | (unsigned char)(v2))) | (unsigned short)(((unsigned short)((*p_u32)) | (unsigned short)(v0)))));
    return (unsigned char)(((unsigned long)(((unsigned short)(0x10000UL) * (unsigned short)(((unsigned short)((*p_u32)) * (unsigned short)(t_u8[(((short)(t_s32[(((unsigned long)(t_s8[((*p_u16)) & 3]) | (unsigned long)(t_s8[(f1(256, 0xdeadbeefUL, 7)) & 3]))) & 3]) >> ((g_s16[2]) & 15))) & 3]))))) >> ((((short)(((unsigned long)(v1) << (((*p_u16)) & 31))))) & 31)));
}

static unsigned short f3(signed char a0, unsigned char a1, unsigned long a2)
{
    long v0 = (long)0x7fffffffUL;
    long v1 = (long)32767;
    unsigned long v2 = (unsigned long)32767;
    unsigned char v3 = (unsigned char)127;
    unsigned char i1, i2, i3, i4;
    if (2) {
        (*p_u32) = (unsigned long)(((unsigned long)(((unsigned char)(((unsigned short)(127) / ((unsigned short)(t_s32[(((t_u16[(t_u16[(((unsigned char)(t_u16[(((0xffffU) ? (g_u32[1]) : (t_s8[(((unsigned short)(t_u8[(t_s8[((!(unsigned char)(0x80000000UL))) & 3]) & 3]) ^ (unsigned short)(t_u8[(((short)((*p_u32)) >> ((t_u16[(t_u32[(a1) & 3]) & 3]) & 15))) & 3]))) & 3]))) & 3]) * (unsigned char)(g_u8[3]))) & 3]) & 3]) ? (4660) : (3))) & 3]) | 1))) >> ((g_s16[3]) & 7))) - (unsigned long)((!(unsigned char)(((unsigned short)(0x12345UL) | (unsigned short)(0x10000UL)))))));
        for (i2 = 0; i2 < 1; i2++) {
            g_u16[0] = (unsigned short)((*p_u32));
        }
        (void)f1(((unsigned short)(a0) - (unsigned short)(v3)), (~(unsigned short)(0x12345UL)), ((g_u8[2]) || (4660)));
    } else {
        g_s16[0] = (short)(t_u32[(v2) & 3]);
        t_s16[(a2) & 3] = (short)((unsigned short)t_s16[(a2) & 3] + (unsigned short)(((unsigned long)(((unsigned char)(a2) / ((unsigned char)(v1) | 1))))));
    }
    v0 = (long)((unsigned long)v0 + (unsigned long)(((unsigned long)(((short)(v2) > (short)((*p_u8)))))));
    (*p_u16) = (unsigned short)((!(unsigned char)(((unsigned short)(((unsigned short)(v2) > (unsigned long)(g_s16[1]))) | (unsigned short)(0x80000000UL)))));
    (void)f2(((unsigned char)(a1) >> ((v1) & 7)), 1, 128);
    if (((unsigned char)(((long)(0xdeadbeefUL) >> ((a0) & 31))) == (short)(((unsigned long)(v0) + (unsigned long)(t_s16[(((long)(1))) & 3]))))) {
        for (i2 = 0; i2 < 2; i2++) {
            t_u16[(((unsigned long)(g_u8[1]) + (unsigned long)(128))) & 3] = (unsigned short)(g_u8[1]);
            t_u8[(((unsigned long)(128) >> ((a0) & 31))) & 3] = (unsigned char)(((unsigned char)(((signed char)(g_s32[3]))) | (unsigned char)(((short)(((unsigned short)((*p_u32)) << ((v2) & 15)))))));
            t_s16[(a2) & 3] = (short)(((unsigned long)(((((unsigned short)(0xffffffffUL) * (unsigned short)(0x10000UL))) ? (t_s16[(v0) & 3]) : (((unsigned short)((*p_u16)) + (unsigned short)((*p_u8)))))) | (unsigned long)(((unsigned char)(g_u8[3]) != (unsigned char)(g_s8[0])))));
        }
        a2 &= (unsigned long)(((signed char)(((unsigned short)(g_s8[0]) | (unsigned short)(g_u16[2]))) < (signed char)(0xffffffffUL)));
    } else {
        t_s16[(((unsigned short)((*p_u16)) % ((unsigned short)(0x10000UL) | 1))) & 3] = (short)((unsigned short)t_s16[(((unsigned short)((*p_u16)) % ((unsigned short)(0x10000UL) | 1))) & 3] | (unsigned short)(((unsigned char)(t_u8[(g_s8[0]) & 3]) | (unsigned char)(((unsigned char)(t_u32[(((unsigned long)(g_u32[3]) | (unsigned long)(v1))) & 3]) >> ((v3) & 7))))));
        g_u16[1] ^= (unsigned short)(f2(((signed char)(v3) != (short)(g_s32[2])), ((unsigned char)(a0) * (unsigned char)(g_u16[0])), ((unsigned char)(t_u32[(((unsigned char)(t_s16[(((unsigned short)((*p_u8)) + (unsigned short)(v3))) & 3]))) & 3]) - (unsigned char)(g_u8[0]))));
    }
    (*p_u16) -= (unsigned short)(a1);
    return (unsigned short)(((unsigned long)(((unsigned char)(g_s32[0]) ^ (unsigned char)(((v2) && (0xdeadbeefUL))))) - (unsigned long)(((unsigned long)(((unsigned long)(0x80000000UL) << ((v1) & 31))) ^ (unsigned long)(f0(t_s8[(((unsigned char)(0x8000U) + (unsigned char)(g_s16[1]))) & 3], g_s32[0], v2))))));
}

static short f4(unsigned long a0, signed char a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)1;
    short v1 = (short)2;
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[(((unsigned long)(g_s32[2]) + (unsigned long)(t_s32[(((long)(256) == (short)(g_s16[2]))) & 3]))) & 3];
    return (short)(((unsigned short)(g_s32[1]) * (unsigned short)(v0)));
}

static unsigned short f5(unsigned short a0, signed char a1, unsigned short a2)
{
    signed char v0 = (signed char)0x80000000UL;
    unsigned char v1 = (unsigned char)0x7fffffffUL;
    unsigned short v2 = (unsigned short)0x10000UL;
    unsigned char i1, i2, i3, i4;
    g_u32[2] = (unsigned long)(((unsigned short)(t_s16[(((unsigned short)(4660) - (unsigned short)(g_s32[1]))) & 3]) ^ (unsigned short)(t_s8[(0x80000000UL) & 3])));
    if (((unsigned short)(t_u32[(32767) & 3]) & (unsigned short)(g_s8[2]))) {
        t_u8[(f1(a1, t_u16[(((unsigned char)(4660) % ((unsigned char)(a0) | 1))) & 3], v1)) & 3] = (unsigned char)(((short)(((long)(f1(g_u16[1], g_s32[2], 0x80000000UL)))) >= (unsigned char)(((unsigned char)(((unsigned char)((*p_u8)) | (unsigned char)(t_s8[(((unsigned char)(3) + (unsigned char)(t_s16[(((signed char)(g_s8[0]))) & 3]))) & 3]))) + (unsigned char)(((unsigned char)(t_u8[(((long)(g_u32[1]) == (unsigned char)(g_s8[0]))) & 3]) % ((unsigned char)(127) | 1)))))));
        a0 = (unsigned short)(((unsigned char)((!(unsigned short)(((unsigned long)(a0) >> ((0x10000UL) & 31))))) >> ((((((unsigned char)((*p_u32)) >> ((127) & 7))) ? (((5) ? (t_u8[(t_s32[(((unsigned char)(a2) ^ (unsigned char)(g_u8[3]))) & 3]) & 3]) : (t_s16[(((unsigned char)(g_s32[3]) >> ((v2) & 7))) & 3]))) : (((4660) ? (0x12345UL) : (0x8000U))))) & 7)));
        for (i2 = 0; i2 < 5; i2++) {
            g_s16[0] = (short)(((unsigned long)(((unsigned short)(((unsigned long)(0xffffU))) % ((unsigned short)(t_u16[(((unsigned short)(t_s32[(((signed char)(128) >> ((t_s16[(((unsigned short)(128) / ((unsigned short)(v2) | 1))) & 3]) & 7))) & 3]) ^ (unsigned short)((*p_u8)))) & 3]) | 1))) + (unsigned long)((*p_u16))));
        }
    } else {
        if (g_u32[3]) {
            (*p_u16) = (unsigned short)((-(unsigned char)(t_s16[(v1) & 3])));
        } else {
            t_u32[((((*p_u32)) ? (v1) : (g_s8[3]))) & 3] = (unsigned long)(t_u32[(((t_u16[(((signed char)(t_s16[(((unsigned char)(t_u8[(((unsigned short)(g_u16[0]) * (unsigned short)(g_u8[1]))) & 3]) & (unsigned char)(0xffffU))) & 3]))) & 3]) ? (g_s8[1]) : ((*p_u32)))) & 3]);
            (*p_u16) = (unsigned short)(v2);
        }
        for (i2 = 0; i2 < 5; i2++) {
            g_s8[1] = (signed char)(((unsigned short)(((long)(t_u32[(((unsigned char)(a1) - (unsigned char)(t_u8[(((g_u16[2]) && (0xdeadbeefUL))) & 3]))) & 3]))) / ((unsigned short)(((unsigned char)(((unsigned long)(3))) / ((unsigned char)(t_u8[(((unsigned long)(t_u16[(((unsigned long)(t_s16[(((unsigned long)(t_u8[(3) & 3]) >> (((*p_u32)) & 31))) & 3]) & (unsigned long)(t_u8[((!(unsigned short)(0x8000U))) & 3]))) & 3]) & (unsigned long)(1))) & 3]) | 1))) | 1)));
            g_s32[3] = (long)(((unsigned char)(((unsigned short)(((short)(0xffffffffUL))) / ((unsigned short)(((unsigned char)(0x8000U) / ((unsigned char)((*p_u8)) | 1))) | 1))) & (unsigned char)(((unsigned short)(((short)(t_u8[(g_u8[2]) & 3]))) + (unsigned short)(g_s32[1])))));
        }
    }
    (*p_u8) = (unsigned char)(7);
    v2 = (unsigned short)((*p_u16));
    for (i1 = 0; i1 < 1; i1++) {
        (void)f4(a1, v2, ((unsigned short)(7) % ((unsigned short)(g_u32[3]) | 1)));
        a2 = (unsigned short)((*p_u8));
        if (((((unsigned char)(g_u8[1]) | (unsigned char)(0))) && (0xffffU))) {
            (*p_u16) = (unsigned short)(v0);
            v1 = (unsigned char)(((unsigned char)(g_u8[1]) / ((unsigned char)(((unsigned char)(((unsigned char)(v1) < (unsigned char)(32767))) <= (long)(((signed char)(g_u8[3]))))) | 1)));
            g_s16[2] = (short)(0x7fffffffUL);
        } else {
            g_s32[3] = (long)(((short)((*p_u32))));
            a2 = (unsigned short)(((unsigned long)(((unsigned long)(((unsigned char)(0x8000U) & (unsigned char)((*p_u16)))))) + (unsigned long)(((((a1) ? (t_s16[(a2) & 3]) : ((*p_u16)))) ? (((unsigned short)(t_u16[(((unsigned char)(g_u32[1]) * (unsigned char)(32767))) & 3]) % ((unsigned short)((*p_u32)) | 1))) : ((-(unsigned short)(g_s16[2])))))));
        }
    }
    return (unsigned short)(a0);
}

static signed char f6(unsigned char a0, signed char a1, long a2)
{
    unsigned short v0 = (unsigned short)0;
    unsigned char v1 = (unsigned char)7;
    unsigned short v2 = (unsigned short)1;
    unsigned long v3 = (unsigned long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (v0) {
        a0 = (unsigned char)(((t_u32[(((0xffffU) || (g_s16[0]))) & 3]) ? (((long)(((unsigned char)(v3) ^ (unsigned char)(g_u8[3]))))) : (((unsigned long)(v0) & (unsigned long)(((unsigned char)(4660) % ((unsigned char)(4660) | 1)))))));
    } else {
        a0 = (unsigned char)(((unsigned char)(t_s16[(f3(g_u8[2], g_s16[2], g_s32[3])) & 3]) / ((unsigned char)(((unsigned char)(((unsigned char)(g_s8[3]) * (unsigned char)(256))))) | 1)));
    }
    return (signed char)(((((unsigned char)(((signed char)(v0))) / ((unsigned char)(((short)(t_u16[(((signed char)(g_u8[1]) <= (long)((*p_u8)))) & 3]))) | 1))) && (((signed char)(((unsigned char)(t_u8[(t_u16[(((unsigned char)(g_s32[2]) - (unsigned char)(7))) & 3]) & 3]) % ((unsigned char)(0xffffffffUL) | 1)))))));
}

static unsigned short f7(unsigned long a0, unsigned char a1, long a2)
{
    long v0 = (long)4660;
    unsigned char v1 = (unsigned char)1;
    short v2 = (short)32767;
    unsigned char i1, i2, i3, i4;
    a2 = (long)((unsigned long)a2 + (unsigned long)(((signed char)((*p_u8)))));
    for (i1 = 0; i1 < 5; i1++) {
        v1 -= (unsigned char)(1);
    }
    if ((*p_u16)) {
        a0 = (unsigned long)(((unsigned long)(f4(a1, ((short)(t_s8[(((unsigned short)((*p_u32)) - (unsigned short)(a0))) & 3])), ((unsigned long)(t_s32[(g_s8[1]) & 3]) ^ (unsigned long)(t_u32[(((unsigned char)(0x10000UL))) & 3])))) & (unsigned long)(((long)(((unsigned short)(0x10000UL) | (unsigned short)(g_s32[0]))) == (unsigned long)(((long)(g_u32[0]) > (short)(4660)))))));
    } else {
        if (((unsigned short)(((g_u16[0]) && ((*p_u32)))) & (unsigned short)(((unsigned char)((*p_u16)) + (unsigned char)(4660))))) {
            t_s16[(((unsigned long)(v0) <= (unsigned short)(t_s8[(((255) ? (t_u8[(((unsigned char)(v0) | (unsigned char)(255))) & 3]) : (t_u8[((!(unsigned long)(t_u8[(t_s8[((*p_u8)) & 3]) & 3]))) & 3]))) & 3]))) & 3] = (short)(((unsigned short)(((unsigned char)(0x7fffffffUL) * (unsigned char)(((unsigned short)(255))))) + (unsigned short)(((unsigned short)(((unsigned short)((*p_u32)) >> (((*p_u16)) & 15))) > (long)(((unsigned short)((*p_u32)) * (unsigned short)(g_s16[3])))))));
            a0 = (unsigned long)(((signed char)(f1(g_u32[3], ((5) || (t_s16[(((long)(a0) > (long)(g_s16[2]))) & 3])), f1(g_s8[2], 127, t_u32[(((signed char)(a0))) & 3]))) >> ((a1) & 7)));
        } else {
            v1 = (unsigned char)(((unsigned short)(((unsigned long)(((long)(128) >> (((*p_u16)) & 31))))) + (unsigned short)(t_u16[(((unsigned short)(0x8000U) + (unsigned short)(0x80000000UL))) & 3])));
            t_s32[(((unsigned short)(5) | (unsigned short)(g_u32[1]))) & 3] = (long)((*p_u16));
        }
        for (i2 = 0; i2 < 3; i2++) {
            g_u32[1] = (unsigned long)(((unsigned char)(((unsigned short)(((0xffffffffUL) ? (7) : ((*p_u16)))) | (unsigned short)(((unsigned char)(0xffffU))))) | (unsigned char)(((unsigned char)((*p_u32))))));
            a0 = (unsigned long)(((unsigned short)(((((unsigned char)(v0))) ? (((unsigned short)(t_u8[(t_s8[(((unsigned short)(t_s32[(((short)(g_u16[0]))) & 3]) != (unsigned short)(t_u8[(((unsigned long)(v0) >> (((*p_u16)) & 31))) & 3]))) & 3]) & 3]) ^ (unsigned short)(t_s32[(((unsigned char)(t_s32[(((unsigned long)(t_u32[((!(unsigned char)(0x12345UL))) & 3]) >> ((a2) & 31))) & 3]) % ((unsigned char)(g_s8[2]) | 1))) & 3]))) : (((unsigned short)(g_s16[1]) & (unsigned short)(v2))))) <= (short)(256)));
            g_s32[1] = (long)(((unsigned long)(((g_s16[2]) || (((unsigned char)(t_s16[(v1) & 3]) >> ((g_u8[1]) & 7))))) < (short)(((unsigned short)(((long)((*p_u16)) != (short)(g_s32[3]))) <= (unsigned short)(((unsigned long)(t_s8[(((unsigned long)(g_s16[3]) > (unsigned long)(1))) & 3])))))));
        }
    }
    g_u32[1] = (unsigned long)(((long)((*p_u32)) != (unsigned long)(((short)(((unsigned char)(0x8000U) - (unsigned char)(v2))) >> ((((signed char)(a2))) & 15)))));
    g_s32[0] = (long)((unsigned long)g_s32[0] - (unsigned long)(((unsigned char)(((unsigned char)(0x7fffffffUL) % ((unsigned char)(t_u16[(((unsigned char)(t_s8[(((unsigned short)((*p_u8)))) & 3]) / ((unsigned char)(v0) | 1))) & 3]) | 1))) * (unsigned char)(0x12345UL))));
    return (unsigned short)(v2);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (long)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (signed char)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (unsigned char)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned char)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (signed char)fz_in[j][13], (unsigned long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned short)fz_in[j][15], (signed char)fz_in[j][16], (unsigned short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned char)fz_in[j][18], (signed char)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned long)fz_in[j][21], (unsigned char)fz_in[j][22], (long)fz_in[j][23]);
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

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
    {0x4dbfUL, 0x8ec4UL, 0x951cUL, 0x6af4UL, 0xdead0116UL, 0x8c5bUL, 0x10f5UL, 0x64c5UL, 0x7809UL, 0x1b4eUL, 0x7813UL, 0x1867UL, 0xca58UL, 0xc833UL, 0x12e61UL, 0x5f58UL, 0xf9d7UL, 0xe27bUL, 0x5618UL, 0x384fUL, 0x6305UL, 0x7aefUL, 0xffff94d6UL, 0x5dd0UL},
    {0x9597UL, 0xffffe0fdUL, 0xb049UL, 0xbab1UL, 0xeabbUL, 0xc28UL, 0x8d16UL, 0x1e4d1UL, 0x8bc3UL, 0x4302UL, 0x1465UL, 0xdeadce3aUL, 0x154dbUL, 0x1c68UL, 0xf754UL, 0xffffc258UL, 0x80003518UL, 0x5490UL, 0xdead50ffUL, 0xffff0e29UL, 0xaeceUL, 0xc4d7UL, 0xd29fUL, 0xf76dUL},
    {0x9d57UL, 0x40a7UL, 0xe373UL, 0xdeadfa4dUL, 0x102a6UL, 0xdeadfb1eUL, 0xcc63UL, 0x8000880eUL, 0x5ff1UL, 0x369dUL, 0x10f34UL, 0x59d9UL, 0x2bd8UL, 0xebc5UL, 0xb4e3UL, 0xdead177fUL, 0x131a1UL, 0x99f8UL, 0x3520UL, 0xe721UL, 0xf585UL, 0xfebdUL, 0xc87dUL, 0x7fff03a0UL},
    {0x5b4UL, 0xc931UL, 0x122beUL, 0x5654UL, 0xdead02faUL, 0x8803UL, 0x1e558UL, 0x9da3UL, 0x6980UL, 0xd9ebUL, 0x6239UL, 0x3646UL, 0xbf4cUL, 0x845cUL, 0xcda9UL, 0x38UL, 0x126cUL, 0x13aeUL, 0xd43aUL, 0x1c2eeUL, 0x25abUL, 0x3ca8UL, 0x96eaUL, 0xb3f6UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x4c628a63UL, 0x42b3484UL, 0x2271c4c9UL, 0xb27f011eUL, 0x45372ff6UL, 0x9571e421UL, 0x1e95f1ddUL, 0x46272fd2UL, 0xa24ae6a2UL, 0xec417c1aUL, 0x82957cb5UL, 0xe64f3290UL, 0x63f437aaUL, 0x93699634UL, 0x166bd353UL, 0x46223aaeUL, 0x961de791UL, 0x44140c5aUL, 0x2502030dUL, 0x521a0fd4UL, 0xdebde853UL, 0x9e8dc722UL, 0xaf375c38UL, 0x2116bb43UL, 0xed988b7bUL, 0x5f77a2fcUL, 0x46868e71UL, 0xfb4ce71dUL, 0x3af78d90UL, 0xd17603fdUL, 0xab50e73fUL, 0x9a3c70e9UL, 0xb3e6c755UL, 0x1e12f74bUL, 0xd7009564UL, 0x22bd68f8UL, 0x59c2ee24UL, 0xade22e43UL, 0x46128df4UL, 0x5ff323e1UL, 0xffaaa90eUL, 0x6a6e3b65UL, 0x7f077248UL, 0xc5a405e2UL, 0xe7be093aUL, 0xe28badb5UL, 0x8d1521f3UL, 0x826e745dUL},
    {0xb3752c1aUL, 0x541216c9UL, 0xe62e7fa0UL, 0xde35fcbcUL, 0x585a9878UL, 0x632e5151UL, 0x9c9dc902UL, 0x8dac2f6cUL, 0x80867645UL, 0x460b32d2UL, 0x45229ec3UL, 0xc2cbe64dUL, 0x9f8a2257UL, 0x3499e78bUL, 0x2a79d019UL, 0xa968ce6UL, 0x3020e881UL, 0x9d5cc923UL, 0x4dfe3c9bUL, 0xe31b3e1cUL, 0x3eb388b8UL, 0x2b8a45d5UL, 0x807bdcd7UL, 0x32863a0fUL, 0xa2168fb7UL, 0x8001dabeUL, 0x50c64367UL, 0x10fe1c1eUL, 0x5e67834dUL, 0xdd52a880UL, 0x8838eef7UL, 0xe3d4cce7UL, 0x2e3cd12UL, 0x94b03b9aUL, 0x4d249cc7UL, 0xe1c6f12fUL, 0x663fe003UL, 0xad21d62dUL, 0x6c38cebfUL, 0x3c0b9e8cUL, 0x5c9a67c7UL, 0xe2461f83UL, 0x83f2ca0eUL, 0x301dc79aUL, 0x81a945e8UL, 0x8cdccc63UL, 0xb33372d2UL, 0xfdf34a77UL},
    {0x316f1da0UL, 0xfbb9b4f6UL, 0x55856b1bUL, 0xb9199a86UL, 0x851d837dUL, 0x16e1a9caUL, 0xaff84f0cUL, 0xc30b627bUL, 0x8ecb162bUL, 0xdaceb38cUL, 0x160480aaUL, 0x6a78acbcUL, 0xa0de00d0UL, 0x6ad2a8d9UL, 0x70c4d2c8UL, 0xf1f1a476UL, 0x812b4ffaUL, 0x1296d408UL, 0xf04f1d0cUL, 0x510b4071UL, 0xdd18b01dUL, 0x24c84f75UL, 0x3ade4d5cUL, 0xda528841UL, 0x6b147cdUL, 0xd0cf7be1UL, 0x85631131UL, 0x23dda550UL, 0x3bdd22c1UL, 0xb6291799UL, 0x568923ebUL, 0x72a825c1UL, 0x73db967eUL, 0x4c52e577UL, 0xe08763bdUL, 0x1d721585UL, 0xc556f734UL, 0xa4a7dfcUL, 0xe1a6bdbcUL, 0x35255291UL, 0x2024a88dUL, 0x1538b752UL, 0x5acd14e7UL, 0x54183ee0UL, 0x14acae1eUL, 0xa9cf0d50UL, 0x53449cb1UL, 0x78e1d24UL},
    {0x4a254d5UL, 0x18c98e53UL, 0x889321baUL, 0xa6053efUL, 0x5ea54900UL, 0x366a30abUL, 0xc769a24aUL, 0xfe153818UL, 0x743f78ffUL, 0xee9758cUL, 0x2b6904ddUL, 0x3d7eb213UL, 0x52ea8638UL, 0x14861586UL, 0x8ae0b470UL, 0x321311f4UL, 0x766a3319UL, 0xdf4eee08UL, 0x3072b7e4UL, 0xd1b3f87aUL, 0x43a03d4eUL, 0x2ff5e935UL, 0xe2de916UL, 0xdccd08ffUL, 0xfcb079dfUL, 0xf4d45908UL, 0x22c135b0UL, 0x939e79d7UL, 0x50084d24UL, 0x76b62726UL, 0x1aac365aUL, 0xfda2bf0aUL, 0xb5f97ba6UL, 0x43bda5e7UL, 0x471a0dbdUL, 0xabfc54aUL, 0xe72ee15dUL, 0x1777a0aaUL, 0x8e8dcca7UL, 0x4fc92aaUL, 0x313d2e9bUL, 0x2342fb09UL, 0xb59d2f20UL, 0xdc376c13UL, 0xc6e38fe0UL, 0x7b50835cUL, 0x62f2bba8UL, 0xc99b9994UL},
};

static signed char f0(long a0, unsigned long a1, unsigned long a2);
static signed char f1(unsigned short a0, signed char a1, short a2);
static signed char f2(short a0, unsigned char a1, short a2);
static signed char f3(signed char a0, unsigned long a1, short a2);
static unsigned char f4(unsigned char a0, unsigned char a1, unsigned char a2);
static short f5(signed char a0, long a1, signed char a2);
static long f6(signed char a0, unsigned long a1, short a2);
static short f7(unsigned short a0, short a1, signed char a2);

static signed char f0(long a0, unsigned long a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)4660;
    unsigned char i1, i2, i3, i4;
    if (((unsigned short)((((*p_u16)) && (a2))))) {
        t_s32[(v0) & 3] = (long)(g_u32[0]);
        a2 = (unsigned long)(((unsigned short)(((unsigned char)((*p_u32)) ^ (unsigned char)(((unsigned long)(1))))) | (unsigned short)(((unsigned short)((*p_u8))))));
        if (((127) || (((unsigned long)((*p_u16)))))) {
            a2 = (unsigned long)(0x12345UL);
            a1 = (unsigned long)(a1);
        } else {
            g_u8[1] = (unsigned char)(((a2) ? (g_s32[0]) : (t_u32[(((unsigned long)(32767) ^ (unsigned long)(g_s8[3]))) & 3])));
            t_u16[(g_s8[3]) & 3] = (unsigned short)((((!(unsigned char)(((t_s8[(g_s16[0]) & 3]) && ((*p_u8)))))) ? (t_u16[(((short)(127) >> ((a0) & 15))) & 3]) : (((((short)(g_u16[1]))) && (((unsigned short)((*p_u8)) ^ (unsigned short)(a1)))))));
        }
    } else {
        g_s32[1] = (long)(((unsigned char)(((unsigned short)(((g_s8[0]) ? (t_u16[(256) & 3]) : (v0))) >> (((*p_u32)) & 15))) << ((((unsigned char)(g_s8[2]) & (unsigned char)(((unsigned short)(a0) > (short)(a1))))) & 7)));
        if ((~(unsigned long)(((unsigned char)(g_u32[3]) >= (long)(5))))) {
            g_s8[2] = (signed char)(g_u16[2]);
            (*p_u32) = (unsigned long)(((unsigned char)(((signed char)(5) >> ((a1) & 7))) % ((unsigned char)(t_u16[(((unsigned short)(0xdeadbeefUL) & (unsigned short)(a2))) & 3]) | 1)));
        } else {
            (*p_u32) = (unsigned long)(((unsigned long)((*p_u16))));
            g_s32[3] = (long)(a1);
        }
    }
    g_u8[1] += (unsigned char)((*p_u32));
    g_s8[1] = (signed char)(((unsigned short)(g_u32[1]) / ((unsigned short)(((long)((!(unsigned long)(0x12345UL))) > (unsigned long)(t_s8[(0x7fffffffUL) & 3]))) | 1)));
    p_u32 = &t_u32[(0xffffffffUL) & 3];
    return (signed char)(((unsigned short)(((short)(a1) >> ((a1) & 15)))));
}

static signed char f1(unsigned short a0, signed char a1, short a2)
{
    signed char v0 = (signed char)0xdeadbeefUL;
    short v1 = (short)4660;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        p_u8 = &t_u8[(((long)(g_s32[2]) >> ((0x80000000UL) & 31))) & 3];
    }
    v0 = (signed char)(((unsigned char)(((unsigned long)((!(unsigned long)(v0))) | (unsigned long)((~(unsigned char)(v1))))) % ((unsigned char)(((unsigned short)(((unsigned short)(a2) - (unsigned short)(a2))) << ((((signed char)(t_u16[((((*p_u32)) && (0x10000UL))) & 3]))) & 15))) | 1)));
    g_u8[0] = (unsigned char)(((short)(t_s32[(((long)(0xffffU) >> ((32767) & 31))) & 3]) != (unsigned char)(((a1) && (1)))));
    for (i1 = 0; i1 < 5; i1++) {
        p_u16 = &t_u16[(((unsigned long)(1) | (unsigned long)(a1))) & 3];
        t_s16[(((long)(g_u16[2]) == (unsigned char)(4660))) & 3] = (short)(g_s8[2]);
        for (i2 = 0; i2 < 5; i2++) {
            g_u8[1] = (unsigned char)(((unsigned char)(((unsigned short)(((unsigned char)(5) % ((unsigned char)((*p_u32)) | 1))) * (unsigned short)(f0(0xdeadbeefUL, 0xffffU, t_u8[(((unsigned short)(a1) & (unsigned short)(128))) & 3])))) << ((((unsigned short)(((t_u8[(((unsigned short)(0) | (unsigned short)(g_s32[2]))) & 3]) || (g_s16[0]))) | (unsigned short)(((short)((*p_u8)))))) & 7)));
            a1 = (signed char)(((signed char)(((unsigned char)(((long)(g_u16[1]))))) == (unsigned char)(((((long)(a0) == (short)((*p_u8)))) && (((unsigned char)(t_s16[(((unsigned char)(g_u32[2]))) & 3]) >= (signed char)(a0)))))));
        }
    }
    a0 = (unsigned short)(((unsigned char)(((unsigned char)(t_u32[(((short)(g_s32[0]) >> ((t_u8[(a1) & 3]) & 15))) & 3]) ^ (unsigned char)(((unsigned char)(t_u32[((((*p_u32)) || (t_u16[((~(unsigned short)(0xdeadbeefUL))) & 3]))) & 3]) - (unsigned char)(0xffffffffUL))))) | (unsigned char)(((((unsigned char)((*p_u16)) ^ (unsigned char)(v1))) && (f0(5, (*p_u8), g_u8[0]))))));
    a2 = (short)(((unsigned short)(((short)(((unsigned char)(g_s32[0]) * (unsigned char)(t_u8[(((unsigned long)(v1) & (unsigned long)(g_s32[1]))) & 3]))))) - (unsigned short)(((unsigned long)(((unsigned long)(t_s32[(0xffffU) & 3]))) & (unsigned long)(v0)))));
    a0 = (unsigned short)(g_u32[2]);
    return (signed char)(((unsigned short)(((short)(((unsigned short)(a2) << ((a0) & 15))))) & (unsigned short)(((((unsigned char)(a2) | (unsigned char)(g_u32[1]))) && (((g_u32[3]) ? (3) : (t_u8[(((unsigned long)(0xffffffffUL) << ((t_u16[(((unsigned long)(a2))) & 3]) & 31))) & 3])))))));
}

static signed char f2(short a0, unsigned char a1, short a2)
{
    unsigned short v0 = (unsigned short)0xdeadbeefUL;
    long v1 = (long)1;
    short v2 = (short)3;
    unsigned char i1, i2, i3, i4;
    t_u32[(((unsigned long)(g_s32[1]) & (unsigned long)(a2))) & 3] = (unsigned long)(a2);
    if (f0(((unsigned short)(t_u16[(g_u8[1]) & 3]) % ((unsigned short)(7) | 1)), ((unsigned short)(a2) / ((unsigned short)(t_u16[(((unsigned char)(255))) & 3]) | 1)), 128)) {
        g_u32[3] = (unsigned long)(((long)(((unsigned long)((*p_u8)) >= (unsigned long)(((unsigned long)(g_s16[2]) >> ((0x12345UL) & 31))))) >= (unsigned char)(g_s32[2])));
    } else {
        (void)f1((*p_u16), a1, (((*p_u8)) && (g_s32[3])));
        g_s16[2] = (short)(255);
    }
    return (signed char)(((unsigned long)(((unsigned char)((((*p_u8)) ? (v0) : (g_s32[1]))) * (unsigned char)(((unsigned long)(t_s32[(((unsigned long)(0xdeadbeefUL) | (unsigned long)((*p_u8)))) & 3]) | (unsigned long)(t_u8[(((unsigned long)(g_s16[3]) >> ((t_u8[((*p_u16)) & 3]) & 31))) & 3]))))) | (unsigned long)((*p_u32))));
}

static signed char f3(signed char a0, unsigned long a1, short a2)
{
    long v0 = (long)0xffffffffUL;
    short v1 = (short)4660;
    unsigned char v2 = (unsigned char)2;
    signed char v3 = (signed char)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (((((unsigned short)(a1) * (unsigned short)(a0))) && ((*p_u32)))) {
        for (i2 = 0; i2 < 3; i2++) {
            t_s8[(((signed char)(0xffffffffUL))) & 3] = (signed char)(f1(((unsigned long)(g_s8[2]) != (unsigned long)(t_u32[(((unsigned short)(t_u8[(((unsigned long)(v2) - (unsigned long)(1))) & 3]) << ((t_u32[(((long)(t_u8[((-(unsigned char)(0xdeadbeefUL))) & 3]))) & 3]) & 15))) & 3])), 127, ((unsigned short)(0xffffffffUL) != (long)(((signed char)(t_u16[(t_u32[(g_s16[1]) & 3]) & 3]) >> ((a1) & 7))))));
        }
        v1 = (short)((-(unsigned char)(((unsigned short)(((unsigned char)(t_u8[(7) & 3]) / ((unsigned char)((*p_u32)) | 1))) << ((a0) & 15)))));
        if (((((unsigned long)(a1) | (unsigned long)(v3))) || (t_s8[(((unsigned long)(g_s8[1]) | (unsigned long)(g_s8[3]))) & 3]))) {
            v3 = (signed char)(((unsigned char)((~(unsigned char)(((unsigned long)(v1) ^ (unsigned long)(256))))) >> ((((unsigned char)(((unsigned long)(t_u32[(((unsigned char)((*p_u8)) / ((unsigned char)(g_s32[0]) | 1))) & 3]) ^ (unsigned long)(v1))) % ((unsigned char)(((unsigned char)(a0) / ((unsigned char)(v2) | 1))) | 1))) & 7)));
            v0 = (long)(f1(a0, ((unsigned char)(((unsigned char)(g_u32[1]) ^ (unsigned char)((*p_u32)))) & (unsigned char)(((signed char)((*p_u16)) >> ((0xffffffffUL) & 7)))), t_u16[((~(unsigned long)(g_u8[0]))) & 3]));
        } else {
            v0 = (long)(f1(((unsigned long)(((unsigned short)(v1) * (unsigned short)(g_s8[1]))) - (unsigned long)((-(unsigned char)(0x12345UL)))), ((unsigned long)(((unsigned long)(t_s16[(((unsigned char)(127))) & 3]))) >> ((256) & 31)), ((unsigned short)(f2(g_u16[2], g_u8[3], t_u8[(((unsigned short)(t_s32[(f0((*p_u8), 0x8000U, v2)) & 3]) ^ (unsigned short)(v2))) & 3])) | (unsigned short)(((unsigned short)(g_u8[2]) ^ (unsigned short)(t_u32[((((*p_u32)) ? (a0) : (g_u8[2]))) & 3]))))));
            t_s16[(((unsigned short)(0x7fffffffUL) * (unsigned short)(a0))) & 3] = (short)(t_s16[(((t_u32[(((long)(a0))) & 3]) && (g_s16[1]))) & 3]);
        }
    } else {
        for (i2 = 0; i2 < 1; i2++) {
            t_u16[(((unsigned long)(g_s16[0]) + (unsigned long)(a2))) & 3] = (unsigned short)(((unsigned short)(((signed char)(((unsigned char)(1) ^ (unsigned char)(g_s8[1]))) >> ((((unsigned short)(255) % ((unsigned short)(t_s32[(((unsigned char)(t_u8[(((long)(7))) & 3]) - (unsigned char)(g_u16[3]))) & 3]) | 1))) & 7))) + (unsigned short)((~(unsigned char)(((unsigned char)(g_s16[2])))))));
            (*p_u16) = (unsigned short)(((((unsigned char)(g_s16[1]) - (unsigned char)(f1(v1, 0x12345UL, t_s8[(((unsigned short)(g_u32[0]) * (unsigned short)(g_u16[0]))) & 3])))) || (((0xffffU) ? ((*p_u8)) : (((long)(1)))))));
            t_s32[(((unsigned short)((*p_u32)) * (unsigned short)(v3))) & 3] = (long)(((((unsigned char)(g_s16[1]) >> ((((unsigned long)(0x80000000UL) << (((*p_u32)) & 31))) & 7))) ? (((unsigned short)((!(unsigned short)(5))))) : (0xffffU)));
        }
    }
    t_s8[(((short)(g_s32[0]) >> ((g_u8[3]) & 15))) & 3] = (signed char)(((unsigned short)(((unsigned short)(f1(a0, a2, t_u8[(128) & 3])) - (unsigned short)(((t_s8[(((a0) ? (a2) : (a1))) & 3]) ? (g_s8[3]) : (0xffffU))))) % ((unsigned short)(((unsigned char)((*p_u32)) < (short)((-(unsigned short)(t_u16[(((unsigned char)(v0) >> ((v0) & 7))) & 3]))))) | 1)));
    return (signed char)(((unsigned char)(((unsigned long)(((long)(0xffffffffUL) >> ((v2) & 31))) & (unsigned long)(((unsigned char)(a1) * (unsigned char)(t_s32[(5) & 3]))))) ^ (unsigned char)(0xffffffffUL)));
}

static unsigned char f4(unsigned char a0, unsigned char a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)5;
    unsigned char i1, i2, i3, i4;
    a2 = (unsigned char)(((unsigned char)(((short)(((unsigned char)(v0) % ((unsigned char)(g_s32[1]) | 1))) >> ((t_u16[(((unsigned short)(127) + (unsigned short)(v0))) & 3]) & 15))) / ((unsigned char)(t_u16[(((long)(t_s8[(((unsigned short)(g_s8[2]) | (unsigned short)(g_u8[0]))) & 3]) > (unsigned short)(a1))) & 3]) | 1)));
    a1 = (unsigned char)(((unsigned long)(((unsigned char)(((unsigned short)(t_s16[(((unsigned short)(5) | (unsigned short)(t_u32[(0x8000U) & 3]))) & 3]) % ((unsigned short)(a0) | 1))) * (unsigned char)(127))) == (long)(((unsigned short)(((unsigned char)(0))) & (unsigned short)(((short)(g_s32[2]) >> (((*p_u16)) & 15)))))));
    g_s16[2] = (short)(((unsigned long)(((((unsigned long)(t_u16[(0x12345UL) & 3]) & (unsigned long)(a0))) ? (t_s32[(((unsigned long)(v0) >> ((0xdeadbeefUL) & 31))) & 3]) : (((unsigned short)((*p_u32)) | (unsigned short)(a0)))))));
    return (unsigned char)(((t_s16[(((unsigned long)(g_s32[3]) << (((*p_u32)) & 31))) & 3]) ? (((unsigned long)(t_s16[(((unsigned long)(a2) >= (unsigned short)(g_u16[2]))) & 3]) | (unsigned long)(((unsigned long)(a2) == (signed char)(256))))) : (t_u16[(((v0) ? (a2) : (32767))) & 3])));
}

static short f5(signed char a0, long a1, signed char a2)
{
    short v0 = (short)2;
    unsigned char i1, i2, i3, i4;
    t_s32[(t_u16[(256) & 3]) & 3] = (long)(0x10000UL);
    g_s32[0] = (long)((unsigned long)g_s32[0] - (unsigned long)(((unsigned short)((*p_u16)) - (unsigned short)(0xffffU))));
    if (((unsigned long)(((unsigned char)(a0) * (unsigned char)((*p_u16)))) ^ (unsigned long)(a1))) {
        for (i2 = 0; i2 < 3; i2++) {
            g_s32[2] = (long)(t_u8[(((signed char)(0xffffffffUL) > (unsigned long)(v0))) & 3]);
            a1 = (long)(((((long)(((unsigned char)(v0) - (unsigned char)(0x8000U))) > (long)(a1))) && (((unsigned short)(g_s32[3]) % ((unsigned short)(((long)(v0) == (unsigned short)(128))) | 1)))));
        }
        g_s16[3] = (short)(g_u16[0]);
    } else {
        g_s32[2] = (long)(((unsigned long)(g_s16[0]) + (unsigned long)(a2)));
        a2 = (signed char)(((signed char)(((unsigned char)(((unsigned char)(g_s16[1]) - (unsigned char)(a2))) - (unsigned char)(0x80000000UL))) < (signed char)(((short)(((unsigned char)(0x12345UL) + (unsigned char)(g_u32[2]))) >> ((((short)((*p_u32)) == (long)(0))) & 15)))));
    }
    a0 = (signed char)(0x10000UL);
    (void)f4(((unsigned char)(t_s8[(((long)(g_s8[0]) >> ((g_u16[2]) & 31))) & 3]) / ((unsigned char)(t_u32[(t_s8[(((signed char)(t_u8[(((unsigned char)(a1) % ((unsigned char)((*p_u32)) | 1))) & 3]) < (unsigned long)(g_s8[2]))) & 3]) & 3]) | 1)), ((long)(t_u16[(((unsigned short)(t_s32[(((unsigned char)((*p_u32)) >> ((a0) & 7))) & 3]) & (unsigned short)((*p_u16)))) & 3]) > (long)((*p_u32))), ((unsigned short)(g_s8[0]) % ((unsigned short)(t_u16[(((unsigned long)(g_s16[1]) ^ (unsigned long)(a2))) & 3]) | 1)));
    if (a1) {
        a1 = (long)((unsigned long)a1 & (unsigned long)(((signed char)(((g_s8[3]) || (127))))));
        p_u16 = &t_u16[(((unsigned char)((*p_u8)) % ((unsigned char)(t_u32[(((a0) ? (t_u8[(((unsigned char)((*p_u8)) <= (unsigned short)(g_u16[3]))) & 3]) : (32767))) & 3]) | 1))) & 3];
    } else {
        for (i2 = 0; i2 < 2; i2++) {
            t_u8[(((signed char)(0x80000000UL))) & 3] = (unsigned char)(((unsigned short)((((((*p_u16)) ? (0x8000U) : (g_u32[3]))) ? ((*p_u32)) : (((unsigned char)((*p_u16)) + (unsigned char)(a0))))) >> ((a0) & 15)));
        }
        p_u8 = &t_u8[(((signed char)(255) >= (unsigned char)(g_u32[0]))) & 3];
    }
    return (short)(((unsigned short)(a1)));
}

static long f6(signed char a0, unsigned long a1, short a2)
{
    unsigned short v0 = (unsigned short)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    a1 = (unsigned long)(0x10000UL);
    (*p_u8) = (unsigned char)(((unsigned short)(((unsigned char)(0xdeadbeefUL) / ((unsigned char)(((unsigned char)(a2) >> ((t_s8[(((g_s32[2]) ? (g_u32[3]) : ((*p_u8)))) & 3]) & 7))) | 1))) | (unsigned short)(g_s32[0])));
    v0 -= (unsigned short)(((((signed char)(a2) >> ((a1) & 7))) ? (((short)(a1))) : (((long)(g_s8[0]) >> ((t_u16[(((unsigned long)(127) ^ (unsigned long)((*p_u32)))) & 3]) & 31)))));
    g_s16[0] = (short)(((((unsigned short)(((unsigned char)(t_u32[(v0) & 3]) << ((t_s16[(((unsigned char)(a2) > (unsigned long)(t_s8[(((long)(t_s32[(((long)(g_s8[1]) >> ((t_s8[((*p_u32)) & 3]) & 31))) & 3]) >> (((*p_u32)) & 31))) & 3]))) & 3]) & 7))) % ((unsigned short)(((unsigned short)(a0) | (unsigned short)(t_u16[(((short)(v0))) & 3]))) | 1))) ? (5) : (((unsigned long)(((0x8000U) || (127))) >> ((((unsigned char)(t_s32[(((unsigned short)(t_s16[(((unsigned char)(g_u8[1]) & (unsigned char)((*p_u8)))) & 3]) | (unsigned short)(0))) & 3]) % ((unsigned char)(3) | 1))) & 31)))));
    (*p_u8) = (unsigned char)(f5(((unsigned short)(0x80000000UL) & (unsigned short)(g_s8[2])), ((long)(((g_u16[0]) && (a0))) >> ((((unsigned short)(255) < (unsigned short)(g_s8[3]))) & 31)), ((unsigned long)(a2) & (unsigned long)(((unsigned short)(7) % ((unsigned short)(g_s16[0]) | 1))))));
    t_u16[(a0) & 3] = (unsigned short)(32767);
    return (long)(((unsigned short)(((unsigned short)(a0) / ((unsigned short)((-(unsigned short)(g_u16[3]))) | 1))) << ((0xffffffffUL) & 15)));
}

static short f7(unsigned short a0, short a1, signed char a2)
{
    unsigned short v0 = (unsigned short)0x10000UL;
    short v1 = (short)0xdeadbeefUL;
    short v2 = (short)0x12345UL;
    long v3 = (long)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (((unsigned long)(((unsigned char)(127) ^ (unsigned char)(v2))))) {
        g_u32[1] = (unsigned long)(((t_s32[(((long)(g_s32[1]) <= (unsigned short)(v2))) & 3]) ? (((unsigned short)(7) ^ (unsigned short)(((unsigned char)((*p_u16)) - (unsigned char)(g_s32[1]))))) : (((unsigned char)(((unsigned short)(3) - (unsigned short)(0x7fffffffUL))) & (unsigned char)(a0)))));
    } else {
        p_u32 = &t_u32[(((long)(v2))) & 3];
        t_s16[(((short)((*p_u8)) > (signed char)((*p_u32)))) & 3] = (short)((unsigned short)t_s16[(((short)((*p_u8)) > (signed char)((*p_u32)))) & 3] + (unsigned short)((*p_u8)));
    }
    for (i1 = 0; i1 < 1; i1++) {
        v2 = (short)(((unsigned short)(v2) <= (short)(((unsigned char)(3) & (unsigned char)(((signed char)(a2)))))));
        (*p_u16) = (unsigned short)(((unsigned long)(t_s32[(((unsigned char)(v3))) & 3]) - (unsigned long)((~(unsigned long)(((unsigned long)(v2) << ((32767) & 31)))))));
    }
    p_u32 = &t_u32[(v3) & 3];
    t_u8[(t_s16[(((unsigned char)(a0) * (unsigned char)(g_s32[3]))) & 3]) & 3] = (unsigned char)(((short)(((unsigned short)(((unsigned char)(a1) & (unsigned char)((*p_u16)))) & (unsigned short)(((unsigned long)(g_u16[1])))))));
    (*p_u32) = (unsigned long)(((unsigned long)(f4(v1, ((unsigned short)(v2) * (unsigned short)(t_u8[(((unsigned short)(2) + (unsigned short)(4660))) & 3])), ((unsigned short)(v2) / ((unsigned short)(t_u16[(((unsigned long)(0x7fffffffUL) << ((g_u32[3]) & 31))) & 3]) | 1)))) << ((((unsigned long)(((long)(7) > (unsigned long)(0x12345UL))) << (((*p_u32)) & 31))) & 31)));
    t_s32[(((unsigned short)(5) * (unsigned short)(t_u16[((*p_u8)) & 3]))) & 3] = (long)((unsigned long)t_s32[(((unsigned short)(5) * (unsigned short)(t_u16[((*p_u8)) & 3]))) & 3] + (unsigned long)(f0(f4(0xffffU, g_u8[1], 1), 256, ((long)(127)))));
    return (short)(((unsigned long)(((unsigned short)(((unsigned char)(t_s16[(((unsigned short)(t_s8[((*p_u8)) & 3]) | (unsigned short)(0))) & 3]) <= (long)(4660))) | (unsigned short)(((signed char)(v2))))) - (unsigned long)(((unsigned short)(((signed char)(t_s32[(((unsigned long)(a2) << ((32767) & 31))) & 3]))) % ((unsigned short)(((unsigned long)(0xffffffffUL) - (unsigned long)(g_u8[1]))) | 1)))));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (unsigned long)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (signed char)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((short)fz_in[j][6], (unsigned char)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned long)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (unsigned char)fz_in[j][13], (unsigned char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (long)fz_in[j][16], (signed char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((signed char)fz_in[j][18], (unsigned long)fz_in[j][19], (short)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned short)fz_in[j][21], (short)fz_in[j][22], (signed char)fz_in[j][23]);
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

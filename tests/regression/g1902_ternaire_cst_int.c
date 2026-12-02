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
    {0xffffd64dUL, 0xd01aUL, 0xcfceUL, 0x3c23UL, 0xdead5480UL, 0xb4a3UL, 0x2143UL, 0xdead80cfUL, 0x80003ac4UL, 0xa01bUL, 0x5b37UL, 0xaf9fUL, 0xa994UL, 0xddaUL, 0x8000fe8bUL, 0xa0a9UL, 0x8000111aUL, 0xd50dUL, 0x9b62UL, 0x7fffaeebUL, 0x3d5cUL, 0x2bfeUL, 0x985eUL, 0xdeadaaf9UL},
    {0x4e68UL, 0xb6ecUL, 0x9e7UL, 0xd7d3UL, 0xe317UL, 0x8c37UL, 0x8000ab3cUL, 0x59b5UL, 0xb531UL, 0xe82eUL, 0xdead4bb5UL, 0xffff1555UL, 0x1de9UL, 0x8000e495UL, 0x16266UL, 0x70feUL, 0xffffd2f1UL, 0x4f77UL, 0xa650UL, 0x9951UL, 0x8000024aUL, 0x9fc4UL, 0x91b6UL, 0x78f1UL},
    {0xa294UL, 0xffff6a05UL, 0x1512UL, 0x8000dadbUL, 0x1ba62UL, 0xffff48e1UL, 0xb10fUL, 0x3885UL, 0xec21UL, 0xd42dUL, 0xecd0UL, 0x7fff532cUL, 0x7fff1c90UL, 0x8000fe23UL, 0x3733UL, 0xffffe53aUL, 0x86afUL, 0x600dUL, 0x73fUL, 0xda3dUL, 0xf81fUL, 0x222fUL, 0x7fff966aUL, 0x7fff523bUL},
    {0xdf8bUL, 0x5d34UL, 0x9bbUL, 0x7fff6e18UL, 0x9654UL, 0x3efdUL, 0x7a40UL, 0xb4a0UL, 0x1a05UL, 0xa8aaUL, 0xdeadf7a9UL, 0x66f3UL, 0xb77cUL, 0xe532UL, 0xd256UL, 0xd382UL, 0x7fff8c86UL, 0x1d51UL, 0xd652UL, 0xa19bUL, 0x9b94UL, 0xffff04aaUL, 0xdf59UL, 0x1bf7fUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xb6edbcbeUL, 0x849bb440UL, 0x28afd5c9UL, 0x38ea1475UL, 0x3e599935UL, 0x7d48a65dUL, 0x70944984UL, 0xc8ee2f03UL, 0xba1c2b03UL, 0xfc806e27UL, 0x8e7d1d17UL, 0xe1bf86b0UL, 0x605aaf0dUL, 0x63c8e171UL, 0x65842713UL, 0x1de017edUL, 0xc787f599UL, 0xb7761cd4UL, 0xa4dec798UL, 0x63154b92UL, 0x7ed28843UL, 0x53983d61UL, 0xbe534c66UL, 0x6dc7a474UL, 0x772781efUL, 0x87fd47c5UL, 0x6e170496UL, 0xf2a85e94UL, 0xeb386b97UL, 0x1f27209eUL, 0xf1306819UL, 0x1a2644e5UL, 0xe9e6e1aaUL, 0x5ce4b648UL, 0x3b9425b8UL, 0xbbfcbe9UL, 0x7e64750UL, 0x33b60041UL, 0xfb4d1e4cUL, 0xe9d0be6eUL, 0x87ba1156UL, 0x376ba45eUL, 0xbacc80a7UL, 0xd501735dUL, 0x3169ec8eUL, 0x76f3835aUL, 0x8304d50UL, 0x52e2d9aaUL},
    {0xfb0f448eUL, 0x16aafae6UL, 0x962ff57eUL, 0xebda89aeUL, 0x8a071575UL, 0xc067fb0dUL, 0x7d40defbUL, 0xa146f729UL, 0x56bd2770UL, 0xbc8b1464UL, 0x3ccc829dUL, 0xb168852bUL, 0xf7a4361eUL, 0xdf9b8690UL, 0x5da132d6UL, 0xa4d59e2fUL, 0xe6173c0bUL, 0x2cd5ad6bUL, 0xbdb5fa37UL, 0xecc72398UL, 0x7947d744UL, 0x550dd53eUL, 0x87872446UL, 0xa7baa818UL, 0x9eacc8eeUL, 0x8c04d085UL, 0x6df73e10UL, 0x376a96fbUL, 0x5c6c544dUL, 0xcc05163fUL, 0x5c6ed57aUL, 0xa0069d5aUL, 0xc9099671UL, 0xf6f71ff2UL, 0xcc459caeUL, 0x82d54bffUL, 0x2ba66cfeUL, 0x7b7f4d9fUL, 0x30b7b2bcUL, 0x6c5e74cUL, 0x8d0cecd8UL, 0xefd602efUL, 0x44c31d78UL, 0x16e9d243UL, 0xcd51751bUL, 0x137a9e20UL, 0xd0c3af5UL, 0xb0e8cb85UL},
    {0x25b535daUL, 0xafc609d6UL, 0xbb90c5c0UL, 0xb29cea41UL, 0x6678f0ebUL, 0x6f1a155fUL, 0x48151b7aUL, 0x27bb03ddUL, 0xb8d97d05UL, 0x5d27570UL, 0x4dd5b20eUL, 0x24f03572UL, 0x1428905eUL, 0x6136bc07UL, 0x97b577daUL, 0x5d019c0cUL, 0xc5502f94UL, 0x38475a95UL, 0x26a475c1UL, 0x6f23fd55UL, 0x7ad143caUL, 0xe9641638UL, 0x8a92fa30UL, 0x7ecc3bafUL, 0x7eb61856UL, 0xfc127d4dUL, 0x73a59831UL, 0x1a77a72eUL, 0x402d87baUL, 0xc559eff3UL, 0xc0d766e5UL, 0x3830d1deUL, 0xdffe70bbUL, 0x3928b1cbUL, 0x364fd4deUL, 0xd7b54efbUL, 0xdb27dc14UL, 0x241f6d5eUL, 0xc4dad5d0UL, 0x8923eaeeUL, 0x97bcff62UL, 0x1de5a005UL, 0xdbac4acbUL, 0xa6a1385dUL, 0x62c00968UL, 0x2f3f8129UL, 0xf1e1dec5UL, 0x3a722c3aUL},
    {0x830da742UL, 0xb19dadaUL, 0x848338daUL, 0x84337417UL, 0x38e9a224UL, 0x102b9a13UL, 0x23cee68fUL, 0x5a8856d3UL, 0x4a198f6bUL, 0xc615d8faUL, 0xf5ff8e4cUL, 0xa73af3a4UL, 0xc15cf56fUL, 0xd11161fbUL, 0xff3e183dUL, 0x2d7ce8adUL, 0xd4120c6UL, 0xe06d1ff8UL, 0xc0f7a1b3UL, 0x70a60fb9UL, 0xc37aeaf4UL, 0xf92f3f86UL, 0x3d70a75aUL, 0x58b2d89fUL, 0xb6baf7b9UL, 0x5dfff1beUL, 0x8f161039UL, 0x2cc9d1c7UL, 0xca6a7482UL, 0x2b114927UL, 0xa4eb06fUL, 0xafa0e98fUL, 0x26fcd803UL, 0xf71eb47fUL, 0x13c713d7UL, 0xd505623aUL, 0xcb6cf598UL, 0x2c755cd9UL, 0xb913cb04UL, 0x7db80d43UL, 0x60ef8e56UL, 0xddf611ffUL, 0x4048120dUL, 0x999e6faeUL, 0x8c1301e1UL, 0xd894c9ffUL, 0x59840437UL, 0xd5744573UL},
};

static unsigned char f0(unsigned char a0, short a1, unsigned long a2);
static unsigned char f1(signed char a0, unsigned char a1, short a2);
static long f2(signed char a0, unsigned short a1, short a2);
static short f3(long a0, short a1, unsigned char a2);
static unsigned short f4(unsigned long a0, long a1, signed char a2);
static signed char f5(short a0, unsigned short a1, short a2);
static short f6(long a0, short a1, long a2);
static unsigned char f7(unsigned char a0, long a1, unsigned long a2);

static unsigned char f0(unsigned char a0, short a1, unsigned long a2)
{
    signed char v0 = (signed char)0xffffU;
    short v1 = (short)0x80000000UL;
    unsigned char v2 = (unsigned char)0x7fffffffUL;
    long v3 = (long)256;
    unsigned char i1, i2, i3, i4;
    a0 &= (unsigned char)(t_u32[(g_u16[2]) & 3]);
    if (a1) {
        g_u16[3] = (unsigned short)(((((unsigned char)(t_s16[(((unsigned long)(t_u32[(((unsigned char)(a0) | (unsigned char)(0x10000UL))) & 3]) - (unsigned long)(a2))) & 3]) ^ (unsigned char)(((signed char)(1) > (signed char)(t_u16[(((short)(g_s32[3]))) & 3]))))) ? (((unsigned long)(((unsigned char)(t_s16[(((unsigned short)(a2) >> ((v3) & 15))) & 3]) + (unsigned char)(t_s8[(v1) & 3]))) + (unsigned long)(((unsigned char)(t_s8[(((unsigned short)((*p_u16)) != (long)(g_u32[0]))) & 3]) - (unsigned char)((*p_u16)))))) : (((unsigned short)(v0) ^ (unsigned short)(255)))));
        g_s32[3] = (long)(((unsigned long)(0x10000UL) >> ((((unsigned char)(((unsigned long)(5) & (unsigned long)(v1))) & (unsigned char)(((unsigned short)(t_s8[(((unsigned char)(g_u32[1]) / ((unsigned char)(0xffffU) | 1))) & 3]) & (unsigned short)(v1))))) & 31)));
    } else {
        if (2) {
            v1 = (short)(256);
            t_s16[(((v3) ? ((*p_u32)) : (a2))) & 3] = (short)(((g_u8[1]) ? (((unsigned long)(((long)(127) != (unsigned char)((*p_u8)))) | (unsigned long)(((signed char)(g_u8[3]) >> ((a2) & 7))))) : (t_u16[(((unsigned char)(0xffffffffUL) % ((unsigned char)(g_u8[2]) | 1))) & 3])));
            v3 = (long)(v1);
        } else {
            a0 = (unsigned char)(((short)((*p_u32)) >> ((((signed char)(((unsigned short)(g_u16[0]) <= (long)(a1))) == (unsigned long)(((unsigned short)(4660) ^ (unsigned short)(7))))) & 15)));
        }
    }
    if (((unsigned long)(((unsigned short)(a1))) & (unsigned long)(((signed char)(127) >> ((5) & 7))))) {
        t_s8[(5) & 3] = (signed char)(((short)(((unsigned char)(g_u16[0]) << ((t_s8[(((unsigned long)(0x10000UL) + (unsigned long)(t_s32[(g_s8[1]) & 3]))) & 3]) & 7))) >= (unsigned char)(((unsigned char)(((unsigned long)(0x10000UL) ^ (unsigned long)(g_s16[3]))) - (unsigned char)(((unsigned char)(a2) >> ((0xffffffffUL) & 7)))))));
        v2 = (unsigned char)((*p_u8));
    } else {
        g_u8[2] = (unsigned char)(5);
    }
    t_s32[(7) & 3] = (long)(((unsigned short)(((unsigned long)(((unsigned char)(a2) >> ((g_u16[1]) & 7))) - (unsigned long)(((unsigned char)((*p_u16)) & (unsigned char)(v2))))) & (unsigned short)(g_s8[0])));
    t_s8[(0) & 3] = (signed char)(((((unsigned long)(((t_u8[(t_s8[(((unsigned short)(g_s32[2]))) & 3]) & 3]) && (t_s16[(((unsigned long)(g_s8[1]) | (unsigned long)(t_s32[(((signed char)(0) != (long)(v3))) & 3]))) & 3]))) >> ((((unsigned long)(t_s32[(t_s16[(((unsigned long)(g_u16[1]) | (unsigned long)(32767))) & 3]) & 3]) < (unsigned long)(a1))) & 31))) ? (((unsigned short)(((g_u16[3]) || (t_s8[(5) & 3]))) << ((256) & 15))) : (((unsigned long)(((unsigned short)(v1) < (short)(g_s32[0]))) << ((((unsigned long)(g_u8[2]))) & 31)))));
    return (unsigned char)(((unsigned char)(((signed char)(((unsigned short)(t_u16[(((unsigned long)(g_s32[1]) + (unsigned long)(t_s16[(((unsigned char)(g_u8[2]) % ((unsigned char)(g_s16[2]) | 1))) & 3]))) & 3]))) < (unsigned long)(((a0) ? (g_s32[3]) : ((*p_u8))))))));
}

static unsigned char f1(signed char a0, unsigned char a1, short a2)
{
    unsigned long v0 = (unsigned long)0xdeadbeefUL;
    unsigned long v1 = (unsigned long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    if (a1) {
        g_u32[2] = (unsigned long)(((long)(((((unsigned short)(t_s16[(((unsigned short)(g_s32[1]))) & 3]) / ((unsigned short)((*p_u32)) | 1))) && (a1))) > (unsigned short)(((unsigned char)(((unsigned short)(a2) + (unsigned short)(0x7fffffffUL))) % ((unsigned char)(((a2) && (a0))) | 1)))));
        if (((short)(((unsigned char)(g_s8[0]) * (unsigned char)((*p_u32)))))) {
            t_s32[(((signed char)(g_u16[0]) <= (unsigned char)(a0))) & 3] = (long)(((((unsigned char)(((long)(t_s8[(((unsigned char)(a0) - (unsigned char)((*p_u16)))) & 3]) > (unsigned char)(a2))) - (unsigned char)(((unsigned long)(a0) << ((g_s16[2]) & 31))))) || (t_s32[(((unsigned long)(g_s8[1]) - (unsigned long)(g_s32[0]))) & 3])));
        } else {
            v0 = (unsigned long)(((((unsigned short)((((*p_u8)) && (a0))) >> ((((short)(g_s16[0]) >= (unsigned short)((*p_u32)))) & 15))) || (g_u32[0])));
        }
        for (i2 = 0; i2 < 1; i2++) {
            v1 = (unsigned long)(((unsigned char)(((unsigned char)(((a0) || (0x12345UL))) - (unsigned char)(a0)))));
        }
    } else {
        if (((unsigned short)(((signed char)(0x8000U) != (unsigned long)(2))) | (unsigned short)(((unsigned char)(0xffffffffUL))))) {
            t_u8[(((a1) ? (g_u8[1]) : (v1))) & 3] = (unsigned char)(v0);
        } else {
            g_u16[3] = (unsigned short)(((unsigned short)(((unsigned char)(((0x7fffffffUL) && (t_s32[(((g_u32[1]) || (v1))) & 3]))) / ((unsigned char)(((unsigned short)(5) - (unsigned short)(a2))) | 1))) >> ((((((unsigned long)(7) << ((g_u16[1]) & 31))) ? (t_u16[(t_u16[(((long)(g_u32[3]) >> ((t_s32[(((unsigned char)(255) << ((g_u8[3]) & 7))) & 3]) & 31))) & 3]) & 3]) : ((!(unsigned char)((*p_u16)))))) & 15)));
        }
        for (i2 = 0; i2 < 4; i2++) {
            t_s32[(((unsigned char)((*p_u16)) & (unsigned char)(v0))) & 3] = (long)(((unsigned short)(((unsigned char)(((unsigned long)(a1) | (unsigned long)((*p_u32)))) % ((unsigned char)(((short)(t_s32[(((g_u16[3]) || (a1))) & 3]) == (signed char)(t_u32[(((unsigned char)(256) & (unsigned char)(256))) & 3]))) | 1))) >> ((a2) & 15)));
            (*p_u32) = (unsigned long)(((signed char)(((unsigned short)(g_s16[0]) * (unsigned short)(((unsigned char)((*p_u8)) & (unsigned char)(128)))))));
            (*p_u32) = (unsigned long)(g_s8[1]);
        }
    }
    (void)f0(((unsigned char)(v1) > (unsigned long)(g_u8[2])), ((unsigned short)(2) + (unsigned short)(v1)), (*p_u16));
    (*p_u16) = (unsigned short)(((unsigned long)(((short)(((unsigned short)(a1) + (unsigned short)((*p_u8)))) != (unsigned char)(((g_s32[0]) && (0x8000U))))) >> ((((short)(((unsigned char)(g_u16[0]) << (((*p_u16)) & 7))))) & 31)));
    g_s8[3] = (signed char)(t_s8[(((unsigned char)((*p_u8)) ^ (unsigned char)(g_s16[2]))) & 3]);
    (void)f0(((unsigned short)(g_s32[1]) - (unsigned short)(0x10000UL)), ((unsigned short)(a1) + (unsigned short)(a0)), ((unsigned char)(a0) >> ((g_s32[2]) & 7)));
    (void)f0(((unsigned long)(v1) - (unsigned long)(a1)), ((unsigned char)(0x10000UL) - (unsigned char)(0x80000000UL)), (*p_u8));
    if (((short)(((unsigned char)(t_u8[(((unsigned short)(g_u16[0]) * (unsigned short)(v1))) & 3]) | (unsigned char)(g_s8[0]))))) {
        a1 = (unsigned char)(t_u16[(((unsigned short)(a0) << ((2) & 15))) & 3]);
    } else {
        for (i2 = 0; i2 < 1; i2++) {
            g_s8[3] = (signed char)((((*p_u8)) ? (((2) || (((unsigned long)(g_s16[1]))))) : (0x7fffffffUL)));
            v1 = (unsigned long)(((long)(a1)));
        }
        p_u8 = &t_u8[(g_s16[2]) & 3];
    }
    return (unsigned char)(((unsigned long)(((v1) ? (0x10000UL) : (g_u32[1]))) ^ (unsigned long)(a0)));
}

static long f2(signed char a0, unsigned short a1, short a2)
{
    long v0 = (long)5;
    unsigned char i1, i2, i3, i4;
    g_u8[0] -= (unsigned char)(((unsigned short)(a2) >> ((((short)(t_u16[(((v0) ? (g_s8[0]) : (a1))) & 3]))) & 15)));
    (*p_u8) = (unsigned char)((!(unsigned short)(((((unsigned long)(t_u8[(((long)(t_u8[(((0x7fffffffUL) ? ((*p_u32)) : (t_s32[(a1) & 3]))) & 3]))) & 3]) << ((t_u32[(((unsigned long)(g_u16[1]) + (unsigned long)(g_u16[2]))) & 3]) & 31))) ? (((signed char)(1) >> ((t_u8[(a1) & 3]) & 7))) : (t_u16[(((unsigned char)(a0) >= (short)(3))) & 3])))));
    for (i1 = 0; i1 < 1; i1++) {
        g_u16[1] += (unsigned short)(((((unsigned short)(t_u8[(((127) ? (127) : (a2))) & 3]) * (unsigned short)(t_s16[(((0x80000000UL) ? (g_s16[1]) : (g_u32[1]))) & 3]))) || (((long)(a1) >> ((g_s32[0]) & 31)))));
        (*p_u8) = (unsigned char)(((long)((~(unsigned char)(((unsigned long)(a0) | (unsigned long)(t_s16[((-(unsigned long)(t_u8[(((a0) || (t_s32[(128) & 3]))) & 3]))) & 3]))))) < (unsigned char)(((short)(((a1) ? (a0) : (5)))))));
        a2 = (short)((unsigned short)a2 & (unsigned short)(a2));
    }
    return (long)(((unsigned long)(((unsigned short)(((short)(a1) >> ((t_s16[(((unsigned short)(1) ^ (unsigned short)(g_s16[0]))) & 3]) & 15))) ^ (unsigned short)(5))) << ((((unsigned short)(((unsigned long)(a0) < (unsigned short)((*p_u32)))) ^ (unsigned short)(((unsigned short)(a1) - (unsigned short)(0x80000000UL))))) & 31)));
}

static short f3(long a0, short a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)5;
    unsigned long v1 = (unsigned long)0x12345UL;
    long v2 = (long)127;
    unsigned char i1, i2, i3, i4;
    g_u32[0] |= (unsigned long)(((unsigned char)(f1(g_s32[2], (*p_u8), a1)) != (short)(((short)(g_u8[3]) == (short)(t_s32[(((unsigned short)(t_u8[((-(unsigned long)(a2))) & 3]) + (unsigned short)(v0))) & 3])))));
    g_u32[1] = (unsigned long)(((unsigned short)(((((short)(127))) ? (t_u32[(((unsigned short)(v1) ^ (unsigned short)(a2))) & 3]) : (((unsigned short)(g_u8[2]) * (unsigned short)(t_u32[(((signed char)((*p_u8)) > (signed char)(t_u8[(((unsigned char)(a1) - (unsigned char)(t_s16[(((unsigned long)(0xdeadbeefUL) << ((g_s16[3]) & 31))) & 3]))) & 3]))) & 3])))))));
    (*p_u16) = (unsigned short)(((unsigned char)(((long)(g_s32[3]) >= (short)(127))) | (unsigned char)(((signed char)(((unsigned short)((*p_u8)) ^ (unsigned short)(t_u16[(((0xffffU) && (g_s8[0]))) & 3]))) < (unsigned long)(((unsigned char)(v2) | (unsigned char)(0xdeadbeefUL)))))));
    if (((((unsigned char)(v0) - (unsigned char)(g_s16[1]))) || (g_s8[1]))) {
        g_s32[3] = (long)(((signed char)((*p_u8))));
    } else {
        t_u8[(((unsigned long)((*p_u16)) | (unsigned long)(v1))) & 3] = (unsigned char)(f1(((((unsigned short)(0) < (unsigned char)(a1))) || (g_u32[1])), t_s8[(((v0) ? (g_s32[1]) : (0))) & 3], ((unsigned char)(t_s32[(((unsigned long)(t_u8[(((unsigned long)(t_u16[((!(unsigned short)(g_u8[1]))) & 3]) - (unsigned long)(256))) & 3]))) & 3]) >> ((v2) & 7))));
        g_s32[2] = (long)((*p_u16));
    }
    t_s16[(((unsigned short)((*p_u32)) & (unsigned short)(1))) & 3] = (short)(((signed char)(((unsigned long)(((short)((*p_u8)))) | (unsigned long)(((signed char)(a2) >> ((v2) & 7))))) < (signed char)(((a1) ? (((unsigned short)(g_u16[1]) * (unsigned short)(g_u16[0]))) : (((7) ? (t_s32[((-(unsigned long)(g_s8[3]))) & 3]) : ((*p_u32))))))));
    for (i1 = 0; i1 < 2; i1++) {
        for (i2 = 0; i2 < 4; i2++) {
            g_u16[3] = (unsigned short)((*p_u8));
        }
        for (i2 = 0; i2 < 1; i2++) {
            g_u16[1] = (unsigned short)(((unsigned char)(((unsigned short)(((unsigned short)(t_u16[(((unsigned short)(v0) <= (unsigned long)(127))) & 3]) - (unsigned short)(v0))) != (unsigned char)(t_s8[(g_s32[3]) & 3]))) >> ((((unsigned long)(((short)(3))) < (short)(((0) && (a0))))) & 7)));
            t_s16[(((unsigned long)(a0))) & 3] = (short)(5);
        }
    }
    t_s16[(((unsigned short)(a0))) & 3] = (short)(((long)(((((long)(a2) >> ((t_s16[(((short)(5))) & 3]) & 31))) ? (((signed char)(v0) >> ((t_u32[(f2(g_s32[3], g_u16[1], a2)) & 3]) & 7))) : (((unsigned char)(0x7fffffffUL) - (unsigned char)(g_s32[1]))))) >= (unsigned long)((*p_u16))));
    return (short)(((unsigned char)(f1(f1(5, g_s16[0], v0), ((unsigned short)(t_u16[(((unsigned short)(0x80000000UL) >> (((*p_u32)) & 15))) & 3]) * (unsigned short)(t_u32[(((a0) ? (g_s16[3]) : ((*p_u8)))) & 3])), g_u16[2])) & (unsigned char)(((unsigned short)(((unsigned long)(7) | (unsigned long)(t_u32[(g_s32[0]) & 3]))) % ((unsigned short)(((g_s8[3]) && (g_s32[1]))) | 1)))));
}

static unsigned short f4(unsigned long a0, long a1, signed char a2)
{
    short v0 = (short)0x8000U;
    unsigned long v1 = (unsigned long)1;
    unsigned char i1, i2, i3, i4;
    t_u8[(((t_u8[((~(unsigned long)(a2))) & 3]) ? (t_u16[(((0x12345UL) ? (256) : (t_s8[(v1) & 3]))) & 3]) : (v1))) & 3] = (unsigned char)(((unsigned long)(((unsigned long)(t_u16[(((unsigned char)((*p_u8)) * (unsigned char)(0x7fffffffUL))) & 3]) == (unsigned long)(((unsigned char)(g_s8[1]))))) & (unsigned long)(g_s8[1])));
    if (0x10000UL) {
        a1 = (long)((unsigned long)a1 - (unsigned long)(f3(((unsigned long)(t_u8[(g_s32[3]) & 3]) ^ (unsigned long)(v1)), ((unsigned short)(g_u16[2]) * (unsigned short)(a1)), ((signed char)(0x12345UL) <= (unsigned char)(t_s32[(((short)(v1) >= (unsigned long)(g_u8[0]))) & 3])))));
        for (i2 = 0; i2 < 1; i2++) {
            g_s32[0] = (long)(((((unsigned long)(f2(t_u16[(((unsigned long)(v1) >> ((g_u32[3]) & 31))) & 3], 5, (*p_u32))) | (unsigned long)(((unsigned long)(t_u32[(((short)(v0) >> ((0xdeadbeefUL) & 15))) & 3]) ^ (unsigned long)(t_s8[(((signed char)(5) >> ((a0) & 7))) & 3]))))) ? (a2) : (((unsigned short)((-(unsigned long)(0x7fffffffUL))) & (unsigned short)(((unsigned long)(0xffffU) & (unsigned long)(0x8000U)))))));
            a2 = (signed char)(((unsigned long)(((unsigned short)(((signed char)(t_s16[(((unsigned short)(2) * (unsigned short)(g_s32[0]))) & 3]))) * (unsigned short)(((unsigned char)(g_s16[1]) - (unsigned char)(g_u16[3]))))) >> ((a0) & 31)));
        }
        (void)f0(((unsigned long)(a2) <= (unsigned short)(1)), ((unsigned long)((*p_u8)) & (unsigned long)(v0)), ((long)(v1) == (short)(a0)));
    } else {
        if (((unsigned char)(((unsigned char)(g_s8[3]) ^ (unsigned char)(t_u16[(((v1) ? (t_s32[(((unsigned char)((*p_u16)) != (unsigned long)(t_u8[(((unsigned char)(0xffffffffUL))) & 3]))) & 3]) : (t_u32[(((unsigned char)(t_s16[(((t_s32[(((unsigned long)(0xffffU) >> ((g_u16[3]) & 31))) & 3]) ? (t_s8[(f2(1, v0, a2)) & 3]) : (g_u32[0]))) & 3]))) & 3]))) & 3]))) + (unsigned char)(((unsigned char)(v1) + (unsigned char)(t_s16[(((unsigned char)(0xffffffffUL) * (unsigned char)(127))) & 3]))))) {
            g_s8[0] = (signed char)(((unsigned short)(((unsigned short)(((long)(3) <= (long)((*p_u8)))) - (unsigned short)(((unsigned long)(a1))))) | (unsigned short)(((unsigned long)(((unsigned long)(1) & (unsigned long)(128))) - (unsigned long)(t_u8[(((0x7fffffffUL) ? (a2) : (32767))) & 3])))));
        } else {
            v0 = (short)(((long)(a1)));
        }
    }
    (*p_u8) ^= (unsigned char)(((unsigned char)(((short)(2) >> ((128) & 15))) + (unsigned char)(2)));
    p_u32 = &t_u32[(((short)(5) >> ((a2) & 15))) & 3];
    (*p_u32) = (unsigned long)(((unsigned short)(((unsigned short)(((unsigned long)((*p_u16)))) == (unsigned long)(1))) % ((unsigned short)((*p_u16)) | 1)));
    return (unsigned short)((!(unsigned char)(((((unsigned char)(t_u16[(((unsigned long)((*p_u32)) - (unsigned long)(v0))) & 3]) ^ (unsigned char)(0))) || (5)))));
}

static signed char f5(short a0, unsigned short a1, short a2)
{
    signed char v0 = (signed char)256;
    unsigned char i1, i2, i3, i4;
    a2 = (short)(((unsigned short)((*p_u32)) << ((((unsigned char)(((unsigned short)(4660) / ((unsigned short)(g_s8[1]) | 1))) & (unsigned char)(g_u32[0]))) & 15)));
    g_u32[0] = (unsigned long)(((unsigned long)(((unsigned short)(t_u32[(a1) & 3]) < (unsigned char)(((unsigned char)(a1) + (unsigned char)((*p_u16))))))));
    return (signed char)(t_u16[(((unsigned long)(t_s32[(g_u32[1]) & 3]) | (unsigned long)(g_s8[1]))) & 3]);
}

static short f6(long a0, short a1, long a2)
{
    unsigned long v0 = (unsigned long)255;
    unsigned char i1, i2, i3, i4;
    v0 = (unsigned long)(((unsigned char)(((signed char)(0xdeadbeefUL) >> ((((signed char)(t_u8[(f4(a0, 7, 0x8000U)) & 3]) >> ((t_s8[(((unsigned long)(a2) - (unsigned long)(g_s8[3]))) & 3]) & 7))) & 7))) & (unsigned char)(((unsigned char)(((unsigned char)(t_u16[(t_s16[(((unsigned long)(a1) >> ((4660) & 31))) & 3]) & 3]) << ((a0) & 7))) % ((unsigned char)(((unsigned long)(0xffffffffUL) - (unsigned long)(g_u16[1]))) | 1)))));
    (void)f5(((a1) ? (g_u8[1]) : (t_s8[(a2) & 3])), ((unsigned short)(t_s16[(((unsigned short)((*p_u32)) >= (long)(a1))) & 3]) % ((unsigned short)(v0) | 1)), ((unsigned char)(t_s16[(((unsigned long)(5))) & 3]) < (unsigned short)((*p_u8))));
    a1 = (short)((unsigned short)a1 - (unsigned short)((-(unsigned long)(((unsigned long)(a0) >> (((*p_u8)) & 31))))));
    if (0x8000U) {
        a1 = (short)((unsigned short)a1 | (unsigned short)(((unsigned char)(((unsigned short)(g_u16[2]) % ((unsigned short)(0xffffU) | 1))) < (signed char)((-(unsigned short)(0xdeadbeefUL))))));
        a1 = (short)((unsigned short)a1 - (unsigned short)(1));
    } else {
        for (i2 = 0; i2 < 3; i2++) {
            (*p_u16) = (unsigned short)(t_s16[(a2) & 3]);
            t_s32[(((long)(t_s16[(((long)(4660))) & 3]))) & 3] = (long)(t_u8[(0xffffffffUL) & 3]);
            v0 = (unsigned long)(((short)(((0x80000000UL) ? (a1) : (f5(1, a0, t_u8[(((unsigned char)(t_s16[(((unsigned long)(a0) | (unsigned long)(255))) & 3]) & (unsigned char)(2))) & 3])))) >> ((((a1) || (((unsigned short)(1) / ((unsigned short)(g_s8[3]) | 1))))) & 15)));
        }
    }
    if (((((unsigned short)(g_u8[3]) == (short)((*p_u8)))) && (((unsigned char)(t_s32[(a2) & 3]) - (unsigned char)(a0))))) {
        for (i2 = 0; i2 < 5; i2++) {
            g_u32[1] = (unsigned long)(((unsigned char)(((unsigned long)(7) | (unsigned long)(v0))) | (unsigned char)((-(unsigned char)(((unsigned long)(5) - (unsigned long)((*p_u8))))))));
            g_s16[2] = (short)(a0);
        }
        a1 = (short)(((unsigned long)(((unsigned short)(((unsigned char)((*p_u32)) ^ (unsigned char)(g_s32[0]))) + (unsigned short)(t_u16[(((unsigned char)((*p_u16)) % ((unsigned char)(g_u8[0]) | 1))) & 3]))) << ((((unsigned char)(((unsigned short)(0x8000U) ^ (unsigned short)(a2))) * (unsigned char)(((unsigned short)(3) % ((unsigned short)(g_u32[3]) | 1))))) & 31)));
        v0 = (unsigned long)(f2(((unsigned char)(32767) != (unsigned char)(((unsigned long)(a1) << ((t_u8[(((unsigned long)(a0) - (unsigned long)(t_s32[(((unsigned long)(a1) + (unsigned long)(t_u32[(f0(g_s16[0], g_u16[1], v0)) & 3]))) & 3]))) & 3]) & 31)))), ((unsigned long)(((unsigned long)((*p_u8)) == (short)(t_s8[((*p_u8)) & 3]))) >= (unsigned long)(((unsigned short)(a2) / ((unsigned short)(g_s32[0]) | 1)))), ((unsigned char)(((unsigned char)(g_s32[2]))) << (((~(unsigned long)(t_u8[(((t_s8[(((unsigned char)(t_s8[(((0x12345UL) ? (g_s8[1]) : ((*p_u8)))) & 3]) * (unsigned char)(0x7fffffffUL))) & 3]) && (g_s32[2]))) & 3]))) & 7))));
    } else {
        if (((short)(t_u8[(t_u16[(0x7fffffffUL) & 3]) & 3]) > (unsigned short)(a1))) {
            g_s32[3] = (long)((*p_u8));
        } else {
            (*p_u32) = (unsigned long)(((unsigned char)(t_u8[(((unsigned short)(g_u16[3]) - (unsigned short)(0xffffffffUL))) & 3])));
            t_s16[(((g_s16[2]) ? (a1) : (7))) & 3] = (short)((*p_u8));
        }
        if (((signed char)(((unsigned short)(a2) + (unsigned short)(a1))) >= (unsigned long)(a1))) {
            v0 = (unsigned long)(((((unsigned short)(((v0) && (g_u32[2]))))) ? (0) : (f4(((short)(t_u16[(127) & 3]) >> (((*p_u32)) & 15)), ((unsigned long)(g_u8[0]) + (unsigned long)(0xdeadbeefUL)), ((unsigned char)(g_u32[2]) << ((0xdeadbeefUL) & 7))))));
            g_s32[2] = (long)(t_s8[(((unsigned short)(a0) <= (unsigned char)(t_s32[(((unsigned char)(a0) ^ (unsigned char)((*p_u32)))) & 3]))) & 3]);
        } else {
            v0 = (unsigned long)(f2(((unsigned long)(((signed char)(1))) >> ((f3(t_s8[(((long)(g_u8[1]) < (unsigned long)(v0))) & 3], t_s16[(((0x8000U) ? (a1) : (g_s32[0]))) & 3], 0xffffU)) & 31)), 2, 0x80000000UL));
            t_s16[(((unsigned char)(a0) ^ (unsigned char)((*p_u32)))) & 3] = (short)(((unsigned char)(t_u16[((*p_u32)) & 3]) / ((unsigned char)(f0(((unsigned char)((*p_u8)) - (unsigned char)(128)), (*p_u8), ((unsigned char)(256) ^ (unsigned char)(t_s8[(7) & 3])))) | 1)));
        }
    }
    return (short)(0xdeadbeefUL);
}

static unsigned char f7(unsigned char a0, long a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)0x12345UL;
    long v1 = (long)0xffffU;
    short v2 = (short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    g_s16[1] = (short)(((((unsigned short)(((unsigned short)(v2) ^ (unsigned short)(v2))) | (unsigned short)(2))) ? (((signed char)(f3(0x8000U, 1, v2)) >> ((((long)(255) >> ((v0) & 31))) & 7))) : (256)));
    t_u8[(f4(v0, t_s16[(((long)(0x12345UL) < (unsigned long)(0x7fffffffUL))) & 3], g_s16[3])) & 3] -= (unsigned char)(128);
    v2 = (short)(((unsigned long)(((unsigned short)(t_s16[((~(unsigned short)(t_s32[(((long)(0x10000UL) == (signed char)(5))) & 3]))) & 3])))));
    v2 = (short)(v1);
    if (f1(((unsigned long)(a1) + (unsigned long)((*p_u8))), ((unsigned char)(v1) | (unsigned char)((*p_u16))), (((*p_u8)) || (g_s8[1])))) {
        v2 = (short)(((((unsigned long)(((unsigned short)(g_s8[1]) >> (((*p_u8)) & 15))) ^ (unsigned long)(t_u16[(((unsigned long)((*p_u8)) - (unsigned long)(v0))) & 3]))) ? (((unsigned char)(v1) & (unsigned char)(a1))) : (((unsigned char)((!(unsigned long)(0x80000000UL))) / ((unsigned char)(((unsigned short)(g_s32[0]) >> ((g_u8[2]) & 15))) | 1)))));
        v0 = (unsigned char)(g_s16[0]);
    } else {
        g_s8[0] = (signed char)(((unsigned long)(((unsigned char)(((unsigned long)(a0) << ((127) & 31))))) >> ((((unsigned long)(((unsigned short)(a2) | (unsigned short)(5))) >> ((((unsigned long)(a2) ^ (unsigned long)(0x10000UL))) & 31))) & 31)));
        for (i2 = 0; i2 < 3; i2++) {
            g_s32[0] = (long)(((unsigned short)(((short)(((short)(0x8000U))) >> ((((short)(a2))) & 15))) * (unsigned short)(((unsigned long)(((a2) ? (t_s32[(((long)(g_u8[2]) >> ((0x8000U) & 31))) & 3]) : (a2))) & (unsigned long)(((unsigned char)(g_s32[3])))))));
        }
    }
    return (unsigned char)(((short)(((unsigned char)(v2) ^ (unsigned char)(((unsigned char)(a1) > (unsigned long)(v2)))))));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (short)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (unsigned char)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (unsigned short)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((long)fz_in[j][9], (short)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (long)fz_in[j][13], (signed char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte(); if (j == 0) break;
        fz_res[j * 8 + 5] = (unsigned long)f5((short)fz_in[j][15], (unsigned short)fz_in[j][16], (short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((long)fz_in[j][18], (short)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (long)fz_in[j][22], (unsigned long)fz_in[j][23]);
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

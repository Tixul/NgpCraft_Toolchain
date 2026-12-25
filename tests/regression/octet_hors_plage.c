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
    {0xab89UL, 0x86bbUL, 0x5898UL, 0xceb4UL, 0x68feUL, 0x1ca6UL, 0x1085UL, 0xdead0115UL, 0x27b2UL, 0x1ff4fUL, 0x8000ca6aUL, 0x5a44UL, 0xffff5198UL, 0xca67UL, 0x913dUL, 0xe005UL, 0x80006ca8UL, 0x2075UL, 0xffff2460UL, 0xc2b1UL, 0x9063UL, 0x231UL, 0x191cUL, 0xad8fUL, 0x97fbUL, 0x14a1aUL, 0xe000UL, 0x7fff28abUL, 0xdead3717UL, 0x5f26UL},
    {0x1135UL, 0xdaeaUL, 0x6da6UL, 0xa152UL, 0x5f3bUL, 0xffff7b26UL, 0xac83UL, 0x7fff9438UL, 0xd249UL, 0xe2c5UL, 0x30b3UL, 0x5d5aUL, 0x8000a3e9UL, 0xf3a1UL, 0xd6e8UL, 0xd7abUL, 0xa35eUL, 0x4b21UL, 0x41f0UL, 0x8000cfc3UL, 0x5dafUL, 0xa503UL, 0xdeadccabUL, 0xffffd034UL, 0xdead4d1cUL, 0x347bUL, 0xc5deUL, 0x19793UL, 0x6ff9UL, 0x7636UL},
    {0x1589eUL, 0xdb8dUL, 0xe87bUL, 0x800097c2UL, 0x3c2UL, 0x4831UL, 0xe070UL, 0x48f9UL, 0x1c2fUL, 0x4a3aUL, 0x8000b4cbUL, 0x9026UL, 0xab1dUL, 0x3441UL, 0xdeadacf2UL, 0x96b7UL, 0xd020UL, 0xdead2f0dUL, 0x59e5UL, 0xd534UL, 0x15a05UL, 0x38eUL, 0x1553bUL, 0x2bc9UL, 0x467eUL, 0x9a8bUL, 0x9593UL, 0x8addUL, 0xe4a6UL, 0x80008465UL},
    {0x1023cUL, 0x8000fed0UL, 0xea82UL, 0x3894UL, 0x5022UL, 0xdeade34fUL, 0xb64dUL, 0x16420UL, 0xd490UL, 0x52ccUL, 0x1df91UL, 0x751cUL, 0x7fff408fUL, 0x10e98UL, 0x38c8UL, 0x2e4cUL, 0x1af50UL, 0x3e4cUL, 0xc3ceUL, 0x800047bdUL, 0x7fffbfd7UL, 0x7fff4951UL, 0xf119UL, 0xfaefUL, 0x38eeUL, 0x1f72bUL, 0x420cUL, 0x5771UL, 0x2adcUL, 0x727aUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xda8282e6UL, 0x96c09db6UL, 0xa201766fUL, 0xb1ec7ca7UL, 0x88190a23UL, 0x3f3adcf9UL, 0xbd281f35UL, 0x675631afUL, 0x908debe3UL, 0xc1cd3d9aUL, 0xd252281fUL, 0xa6081f47UL, 0x43c259e4UL, 0x84127c2aUL, 0xc5e12e8fUL, 0x4b124ae2UL, 0xaa2316f1UL, 0x2d2f0d9cUL, 0xae3bf6e2UL, 0x904e8a1cUL, 0xcef56914UL, 0x843c4687UL, 0x13feb94aUL, 0x211bf769UL, 0x1aa62093UL, 0x59a3632dUL, 0x47761215UL, 0x85a8a0deUL, 0x8c8317a3UL, 0x29caa11fUL, 0xe7120abfUL, 0x34712c2eUL, 0xeb01e80cUL, 0xedec2d7dUL, 0xe63447bbUL, 0x727b20f7UL, 0xfca4ee0bUL, 0xf175a5eeUL, 0x21e04595UL, 0x5a22cd3bUL, 0xa74685e7UL, 0xc518eb78UL, 0xda183079UL, 0xd6c1c959UL, 0xc827812fUL, 0xffdd86fbUL, 0x96675f3UL, 0x6bc85cb6UL},
    {0x3cd5f8cdUL, 0x68275867UL, 0x34ad4188UL, 0x4aae2e65UL, 0x1eabba4UL, 0x5bca3456UL, 0x38de8abeUL, 0x593eb7a9UL, 0xee327884UL, 0x57b586fUL, 0x4e6f4e77UL, 0xa04e1edbUL, 0xe7d4a0e7UL, 0xeb035be9UL, 0x6e0c184fUL, 0xfa503ddaUL, 0x21c93e46UL, 0x3d83922bUL, 0x43a516f4UL, 0x123d032cUL, 0x2cef4671UL, 0x758fe90dUL, 0x158775c3UL, 0x3606f892UL, 0x1d189084UL, 0x32b8169aUL, 0x49be1eb3UL, 0x772a51edUL, 0x7c3b29e5UL, 0xc8a23348UL, 0xf84a5fc9UL, 0x588a266UL, 0xbd85d46aUL, 0xca97cf1bUL, 0xc8f18131UL, 0x626522a6UL, 0xc110eb0eUL, 0x53ae1bbdUL, 0x2ad0f99aUL, 0x450ea7b9UL, 0xcec6e32bUL, 0x984a9af1UL, 0x268eea62UL, 0x36db0414UL, 0xb4ef25e6UL, 0x9b3d0840UL, 0x65dd03daUL, 0xcec38fe1UL},
    {0xd4d8abd1UL, 0x5a2aa0baUL, 0x4baa17eeUL, 0x876f5751UL, 0x84c5dee5UL, 0xcaf6b3d5UL, 0xe8f5e385UL, 0x4db1dbc2UL, 0xbc2709d8UL, 0x3994538bUL, 0x67bf99f3UL, 0xeedacec0UL, 0x747a401bUL, 0x2cb65189UL, 0xcc46e0UL, 0xcf757626UL, 0x3640a4c8UL, 0x6f80ddd6UL, 0x7b801745UL, 0x4950a5d8UL, 0xe9b61d28UL, 0xa35d4866UL, 0xe5bd2f99UL, 0x3955039dUL, 0x607d0835UL, 0x89fc3cd5UL, 0xe7a1a706UL, 0x74b1f819UL, 0xa5d7ea4eUL, 0x56e0f9bbUL, 0x61952057UL, 0xa6225edfUL, 0x6a3a6937UL, 0xa988988aUL, 0xd85e394aUL, 0x8854e975UL, 0x14ca3da3UL, 0xce6c91cfUL, 0x587c6b52UL, 0xbd0ac0cdUL, 0x7c8f7eb8UL, 0xe2e7bde3UL, 0xdb73d4d5UL, 0x747564a9UL, 0x2064776cUL, 0xf3b0793bUL, 0x855ef219UL, 0xc782a2d7UL},
    {0x7b17de9cUL, 0xf82b6c95UL, 0xa2ee5e0UL, 0x3fa15ae7UL, 0x78e8b1e6UL, 0xd0d303cUL, 0xbc7a3e64UL, 0x16a88419UL, 0x5780f918UL, 0xa6a6957UL, 0xd8548b86UL, 0x5917a296UL, 0x695c142fUL, 0x552ed1d4UL, 0x74dd2b46UL, 0x4b83ddeeUL, 0xc5d7569eUL, 0x30bfb776UL, 0x6ac324d1UL, 0xbad1ae24UL, 0xdf880c3UL, 0x98db9055UL, 0xcf6b5993UL, 0x2f3179aUL, 0xf7b12efbUL, 0x2da8d8e2UL, 0x8e0e63c8UL, 0x1635d95dUL, 0x5782d790UL, 0x6e4eaf6aUL, 0xe8a0c616UL, 0xc98971b0UL, 0xebdab269UL, 0xe699832fUL, 0x19dc314dUL, 0x150e6c28UL, 0x720d4979UL, 0xfd864f51UL, 0x73a8eaf7UL, 0x46c0199dUL, 0xc20eb941UL, 0xcbea4b06UL, 0x631ae855UL, 0x79caa234UL, 0xbdbac97aUL, 0x1db59ca9UL, 0x458ab26bUL, 0xda3d82a5UL},
};

static short f0(unsigned char a0, long a1, short a2);
static unsigned long f1(short a0, long a1, long a2);
static signed char f2(short a0, unsigned char a1, long a2);
static signed char f3(signed char a0, long a1, long a2);
static signed char f4(short a0, long a1, long a2);
static unsigned char f5(unsigned short a0, long a1, long a2);
static signed char f6(short a0, short a1, long a2);
static short f7(short a0, unsigned short a1, long a2);
static unsigned char f8(unsigned long a0, unsigned long a1, long a2);
static long f9(signed char a0, unsigned long a1, short a2);

static short f0(unsigned char a0, long a1, short a2)
{
    unsigned char v0 = (unsigned char)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    (*p_u16) = (unsigned short)(((unsigned short)(0x7fffffffUL) > (short)(((long)((*p_u8))))));
    return (short)(g_u16[0]);
}

static unsigned long f1(short a0, long a1, long a2)
{
    unsigned long v0 = (unsigned long)256;
    unsigned char i1, i2, i3, i4;
    g_u8[0] = (unsigned char)(((unsigned char)(((long)(a0) > (unsigned char)(5))) * (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_u16[1]) ^ (unsigned char)(t_u16[(a2) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((g_u8[2]) ? (v0) : (0x8000U))) >> 2) & 255)])));
    a1 = (long)(t_s16[(t_s32[(v0) & 3]) & 3]);
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_u32[1]) ^ (unsigned short)((*p_u16)))) >> 2) & 15) << 8) + (((unsigned short)((~(unsigned short)(g_s32[2]))) >> 2) & 255)]) {
        (*p_u32) = (unsigned long)(((short)(t_u32[(((unsigned char)((*p_u8)) > (short)(v0))) & 3]) >> ((((unsigned long)(t_u16[(((unsigned short)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_s8[1]) % ((unsigned char)((*p_u32)) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(2) & (unsigned char)(g_u32[2]))) >> 2) & 255)]) & 3]) ^ (unsigned short)(g_u8[1]))) & 3]) << ((32767) & 31))) & 15)));
    } else {
        g_s16[0] = (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u16)) >> 2) & 15) << 8) + (((unsigned short)(t_u8[(((127) || (0xffffffffUL))) & 3]) >> 2) & 255)]);
    }
    return (unsigned long)(((unsigned char)(a1) >> ((1) & 7)));
}

static signed char f2(short a0, unsigned char a1, long a2)
{
    unsigned long v0 = (unsigned long)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (a2 == 2) return v0;
    t_s16[(((unsigned short)(2) & (unsigned short)(g_s16[3]))) & 3] = (short)(g_s8[3]);
    return (signed char)(((unsigned char)(g_u8[0]) + (unsigned char)(t_u32[(((unsigned char)(32767) ^ (unsigned char)(a1))) & 3])));
}

static signed char f3(signed char a0, long a1, long a2)
{
    unsigned long v0 = (unsigned long)256;
    unsigned char i1, i2, i3, i4;
    if (a1 == 1) return 0x8000U;
    g_s32[3] = (long)(((g_s16[0]) ? (((unsigned long)(v0) | (unsigned long)(a0))) : (((unsigned short)(v0) + (unsigned short)(0x12345UL)))));
    if (((unsigned short)(a0) % ((unsigned short)(v0) | 1))) {
        a0 = (signed char)(0x7fffffffUL);
    }
    return (signed char)(0xffffU);
}

static signed char f4(short a0, long a1, long a2)
{
    signed char v0 = (signed char)1;
    unsigned char i1, i2, i3, i4;
    if (a0 == 0) return (*p_u8);
    (*p_u8) = (unsigned char)((*p_u16));
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(2) | (unsigned short)(a1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)((*p_u16)) + (unsigned char)(0x12345UL))) >> 2) & 255)]) {
        (*p_u16) = (unsigned short)(((short)(((unsigned char)(5) & (unsigned char)(g_s8[3]))) == (long)(t_u32[(((unsigned char)((*p_u8)) % ((unsigned char)(0x10000UL) | 1))) & 3])));
    } else {
        g_s32[3] = (long)((~(unsigned char)(((unsigned long)(t_s8[(((unsigned short)((*p_u16)) - (unsigned short)(t_s16[(((unsigned short)(3))) & 3]))) & 3]) ^ (unsigned long)(2)))));
    }
    return (signed char)(((long)(0xdeadbeefUL) >> ((0x10000UL) & 31)));
}

static unsigned char f5(unsigned short a0, long a1, long a2)
{
    unsigned char i1, i2, i3, i4;
    if (((unsigned short)(4660) <= (unsigned char)(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)(0) + (((unsigned short)(0x7fffffffUL) >> 2) & 255)]) & 3]))) {
        g_u8[2] = (unsigned char)(0);
    } else {
    }
    return (unsigned char)(0);
}

static signed char f6(short a0, short a1, long a2)
{
    unsigned short v0 = (unsigned short)4660;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = (unsigned long)(((unsigned long)(0xffffU) & (unsigned long)(((unsigned char)((*p_u16)) << ((g_u16[2]) & 7)))));
    return (signed char)(((unsigned long)(t_u32[(127) & 3]) | (unsigned long)(g_u32[0])));
}

static short f7(short a0, unsigned short a1, long a2)
{
    unsigned short v0 = (unsigned short)3;
    short v1 = (short)0xdeadbeefUL;
    long v2 = (long)4660;
    unsigned char i1, i2, i3, i4;
    if (((unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(3) % ((unsigned char)(g_s32[3]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(v0) >> 2) & 255)]) & 3]) * (unsigned char)(2))) >> 2) & 15) << 8) + (((unsigned short)((*p_u8)) >> 2) & 255)]) + (unsigned long)(f4(((unsigned char)(t_u16[(((unsigned char)(t_u32[(((0x8000U) || (a1))) & 3]) ^ (unsigned char)(0xdeadbeefUL))) & 3]) << ((g_u16[0]) & 7)), ((unsigned char)(v1) != (unsigned char)(3)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a2) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(g_s8[2]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_u8[(((unsigned long)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((!(unsigned char)(t_u16[(g_s32[0]) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(5) % ((unsigned short)(a1) | 1))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(v0) * (unsigned char)(g_u16[1]))) >> 2) & 255)]) & 3]) + (unsigned long)(v0))) & 3]) != (signed char)(v0))) >> 2) & 255)]) >> 2) & 255)])))) {
        g_u16[0] = (unsigned short)(((unsigned char)(f3(((long)(v0)), 32768, ((unsigned char)(32767) % ((unsigned char)(t_u16[(((short)(g_u32[3]) >> ((t_u32[(((unsigned char)(2) << ((3) & 7))) & 3]) & 15))) & 3]) | 1)))) % ((unsigned char)(((3) ? (0x7fffffffUL) : (a0))) | 1)));
        t_s32[(((t_u8[(f6(3, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(t_u32[(((unsigned short)(7) * (unsigned short)(g_u16[0]))) & 3]) == (signed char)(v1))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s8[1]) >> 2) & 15) << 8) + (((unsigned short)(t_u8[(v2) & 3]) >> 2) & 255)]) >> 2) & 255)], g_u32[3])) & 3]) && (g_s8[1]))) & 3] = (long)(a2);
    } else {
        a1 ^= (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(g_u16[1]) > (unsigned short)(t_s32[(((a1) && (a0))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(a1) >> 2) & 255)]);
    }
    g_u32[0] = (unsigned long)(7);
    return (short)(((unsigned char)(((unsigned short)(0x7fffffffUL) | (unsigned short)(t_u8[(f1(300, 200, ((unsigned short)(t_s16[(((unsigned char)(t_s16[((*p_u16)) & 3]) + (unsigned char)(0x7fffffffUL))) & 3]) <= (long)(a0)))) & 3]))) / ((unsigned char)(f5(((a1) || ((*p_u16))), ((short)(v2) > (unsigned long)(t_u8[(t_s32[(((unsigned char)(a0) != (unsigned long)(v2))) & 3]) & 3])), ((g_u32[2]) || (a1)))) | 1)));
}

static unsigned char f8(unsigned long a0, unsigned long a1, long a2)
{
    signed char v0 = (signed char)0xffffU;
    unsigned short v1 = (unsigned short)0;
    signed char v2 = (signed char)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    g_u32[2] = (unsigned long)(a0);
    for (i1 = 0; i1 < 2; i1++) {
        a1 += (unsigned long)(f0(a0, 7, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s16[1]) >> 2) & 15) << 8) + (((unsigned short)((!(unsigned char)(0x7fffffffUL))) >> 2) & 255)]));
    }
    g_u16[2] += (unsigned short)(t_u32[(((signed char)(32767) >= (long)((*p_u32)))) & 3]);
    a2 = (long)((unsigned long)a2 ^ (unsigned long)(f6(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(v1) != (unsigned char)(0x12345UL))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(g_u32[3]) < (unsigned char)(a0))) >> 2) & 255)]) & 3], 200, 0)));
    if (f4(((long)(1) >> ((7) & 31)), 0, ((unsigned long)(a2) ^ (unsigned long)(v1)))) {
        v1 = (unsigned short)(f5(((g_s32[1]) ? (g_u16[2]) : (g_u16[0])), ((4660) ? (g_u8[3]) : ((*p_u32))), t_u32[(((g_u8[1]) || (g_u8[2]))) & 3]));
        p_u8 = &t_u8[(((t_u8[(f3((*p_u16), ((unsigned long)(g_u16[3]) != (long)(t_u32[(((unsigned short)(a2) - (unsigned short)(v0))) & 3])), ((signed char)(a1) != (unsigned short)(t_s32[(((long)(t_u8[(((short)(t_s16[(((unsigned char)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(4660) >> 2) & 15) << 8) + (((unsigned short)(5) >> 2) & 255)]) & 3]) & (unsigned char)((*p_u16)))) & 3]) != (short)((*p_u16)))) & 3]))) & 3])))) & 3]) ? (g_s8[0]) : (t_u32[(f2(0, ((unsigned char)(t_s16[(7) & 3]) ^ (unsigned char)(0x12345UL)), 3)) & 3]))) & 3];
        t_u32[(f5(100, 3, ((unsigned short)(g_u32[3]) * (unsigned short)(128)))) & 3] = (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(t_s16[(((unsigned short)(t_u32[(((unsigned char)((*p_u32)) ^ (unsigned char)(g_u16[3]))) & 3]) & (unsigned short)(5))) & 3]) >> ((127) & 31))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_s32[2]) / ((unsigned short)(0) | 1))) >> 2) & 255)]);
    } else {
        p_u32 = &t_u32[(f4(((unsigned short)(t_s8[(((v0) && (a2))) & 3]) << (((*p_u16)) & 15)), 32768, g_s8[3])) & 3];
        (void)f2(f2(((unsigned char)((*p_u8)) & (unsigned char)(0xdeadbeefUL)), ((unsigned char)(128) / ((unsigned char)(a1) | 1)), ((unsigned char)(t_s32[(((unsigned long)(g_s8[1]) + (unsigned long)(t_s32[(((unsigned short)(g_u8[0]) % ((unsigned short)(g_s16[2]) | 1))) & 3]))) & 3]) + (unsigned char)(127))), ((unsigned char)(127) - (unsigned char)(0x80000000UL)), t_s32[(((unsigned short)(t_u16[(((unsigned short)(g_u8[3]) - (unsigned short)(t_s16[(((unsigned char)((*p_u8)) & (unsigned char)(g_s8[0]))) & 3]))) & 3]) * (unsigned short)(256))) & 3]);
    }
    if ((*p_u16)) {
        if (g_s16[3]) {
            g_u32[1] = (unsigned long)(f0(32768, t_s8[(((unsigned long)(a0) - (unsigned long)((*p_u32)))) & 3], ((unsigned short)(a2) * (unsigned short)(t_s32[(((a0) ? (128) : (1))) & 3]))));
        } else {
            g_u16[2] = (unsigned short)(127);
            g_s8[3] = (signed char)(f2(7, ((g_s32[3]) && (255)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(a0) >= (signed char)(g_s32[3]))) >> 2) & 15) << 8) + (((unsigned short)(((v0) ? ((*p_u16)) : (4660))) >> 2) & 255)]));
        }
        (void)f0(((long)((*p_u16))), f0(0, ((long)(a2) >> ((0x8000U) & 31)), ((unsigned long)(1) & (unsigned long)((*p_u8)))), (*p_u16));
        v0 = (signed char)(f5(300, t_u8[(((signed char)(g_u32[3]) > (long)(a2))) & 3], (*p_u32)));
    } else {
        for (i2 = 0; i2 < 5; i2++) {
            g_s16[0] = (short)(f6(((unsigned short)((*p_u16)) ^ (unsigned short)(0x80000000UL)), 2, 3));
            t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0x10000UL) >> 2) & 15) << 8) + (((unsigned short)(g_s32[1]) >> 2) & 255)]) & 3] = (signed char)(((unsigned char)(((unsigned long)(a2) + (unsigned long)(g_s16[1]))) == (signed char)((-(unsigned char)(g_s8[2])))));
        }
    }
    return (unsigned char)(((unsigned long)(((4660) ? (0xffffU) : (t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0x8000U) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(256) / ((unsigned short)(g_u8[2]) | 1))) >> 2) & 255)]) & 3]))) | (unsigned long)(f5(v2, 3, ((v2) ? (g_u32[0]) : ((*p_u16)))))));
}

static long f9(signed char a0, unsigned long a1, short a2)
{
    long v0 = (long)256;
    long v1 = (long)4660;
    long v2 = (long)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    (void)f0(((unsigned long)(a0) & (unsigned long)(0xffffffffUL)), f3((~(unsigned char)(0xdeadbeefUL)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0x8000U) >> 2) & 15) << 8) + (((unsigned short)(a1) >> 2) & 255)], ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(g_s8[2]))) >> 2) & 15) << 8) + (((unsigned short)(((0) ? (g_s32[0]) : (127))) >> 2) & 255)]) & 3]) + (unsigned char)(3))) >> 2) & 15) << 8) + (((unsigned short)(t_u16[(a1) & 3]) >> 2) & 255)]), f0(300, 2, 2));
    (*p_u8) = (unsigned char)(127);
    g_u16[3] += (unsigned short)(a1);
    return (long)(t_s8[(a2) & 3]);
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
        fz_res[j * 10 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (long)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((short)fz_in[j][3], (long)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((short)fz_in[j][6], (unsigned char)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (long)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((short)fz_in[j][12], (long)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((unsigned short)fz_in[j][15], (long)fz_in[j][16], (long)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((short)fz_in[j][18], (short)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((short)fz_in[j][21], (unsigned short)fz_in[j][22], (long)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((unsigned long)fz_in[j][24], (unsigned long)fz_in[j][25], (long)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((signed char)fz_in[j][27], (unsigned long)fz_in[j][28], (short)fz_in[j][29]);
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

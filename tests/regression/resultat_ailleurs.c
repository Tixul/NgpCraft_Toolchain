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
    {0xf857UL, 0xa487UL, 0x7ffff8adUL, 0xea76UL, 0xabUL, 0x9facUL, 0x11508UL, 0x1d95UL, 0x1dd58UL, 0xdeadd4fdUL, 0x91cUL, 0xdeadfe5eUL, 0xa1f9UL, 0x18842UL, 0x7f3bUL, 0xc1c8UL, 0x128aUL, 0x4ec9UL, 0xb2e6UL, 0xa81cUL, 0x6e81UL, 0xffffde51UL, 0x512eUL, 0x616aUL, 0x1e4c4UL, 0x4fe7UL, 0xce5cUL, 0x3400UL, 0xdea8UL, 0x7d9UL},
    {0x527aUL, 0x1f50fUL, 0x2b04UL, 0x78edUL, 0xdab6UL, 0xdeadc76dUL, 0x78acUL, 0x16ea5UL, 0x1cae1UL, 0x7fff0892UL, 0x16770UL, 0xcddfUL, 0x7d9dUL, 0xffffc49cUL, 0xffff2866UL, 0xd754UL, 0x61eaUL, 0x5f20UL, 0x6855UL, 0x975cUL, 0xda3dUL, 0x1e0UL, 0x8db2UL, 0xbd87UL, 0x8ff0UL, 0xa863UL, 0x3163UL, 0x8000a103UL, 0x144cfUL, 0xae9bUL},
    {0x2c60UL, 0xe987UL, 0xaedUL, 0x34c3UL, 0xf8e9UL, 0xb1d7UL, 0xa213UL, 0xffff8ad2UL, 0x800035f0UL, 0x7fff0e43UL, 0xbec0UL, 0xe52cUL, 0x10b1UL, 0x894aUL, 0x563UL, 0x6902UL, 0xffff9020UL, 0x906aUL, 0x3457UL, 0x7fff733eUL, 0x1776UL, 0xf153UL, 0xffffd824UL, 0x1b25UL, 0xfb02UL, 0x929cUL, 0x70b5UL, 0xdead503bUL, 0x39c7UL, 0x7f2cUL},
    {0xdead7be7UL, 0xffff0d49UL, 0x72a3UL, 0xffff7d15UL, 0xb397UL, 0x8000cdddUL, 0x1f23aUL, 0xb86aUL, 0x3e77UL, 0x39c3UL, 0x96bfUL, 0x1b476UL, 0x8c50UL, 0x4e1cUL, 0x13c4bUL, 0x12ed5UL, 0xf6c6UL, 0xdeade421UL, 0x85e5UL, 0xffff46acUL, 0x7fff3c71UL, 0x4cf2UL, 0xcb70UL, 0x1ebcaUL, 0x25cbUL, 0x9946UL, 0xc385UL, 0xa06aUL, 0xb5a4UL, 0xe8a8UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xe0c80138UL, 0xdf21eac2UL, 0x3d061b8aUL, 0xcdeeb815UL, 0x24f033aeUL, 0x31e5732UL, 0x507f2b46UL, 0xa43c0c51UL, 0x464fcbe5UL, 0xce195034UL, 0xe4f3d50eUL, 0xd22b8976UL, 0xc6d67211UL, 0xb9514ae6UL, 0x87dff6e3UL, 0x60331d71UL, 0x1bb1099aUL, 0xac55205dUL, 0x73ec4bd8UL, 0xf9d4c03aUL, 0x2586d6bcUL, 0x7f6db8dUL, 0x5c514618UL, 0x76b725ecUL, 0x7302737UL, 0xb999059UL, 0x43a8911dUL, 0x4e3f610fUL, 0x5bbe0b40UL, 0xccb24312UL, 0x440ff98UL, 0xa941c6e5UL, 0xc0610f45UL, 0x91bd849fUL, 0x8938a108UL, 0x3fbafd7eUL, 0xea355cf0UL, 0xb92fe9ffUL, 0xdcd9501cUL, 0x97214fc3UL, 0xaa4dc350UL, 0xc71172c9UL, 0x8818ab97UL, 0x3a0fe3c8UL, 0x2ac3ca9dUL, 0x5960da8UL, 0xe3173703UL, 0xdedd0400UL},
    {0x6abf288dUL, 0xd9b1cb4eUL, 0x3b68e02eUL, 0x825619f5UL, 0xd44c16c1UL, 0xd34fcbb9UL, 0x4b58091cUL, 0x9193db51UL, 0x1af6bd90UL, 0x9ef6ba46UL, 0xb48e9d72UL, 0x8cc1518fUL, 0xca3d6abaUL, 0x8f83eb40UL, 0x93f50bceUL, 0xba7d1bb7UL, 0x886473d0UL, 0xac486b76UL, 0xb3c54e67UL, 0xe4949d10UL, 0xc1ee4306UL, 0xa47b75c2UL, 0xb6863c84UL, 0xfbb4637UL, 0x9f50622dUL, 0x52e9f4f3UL, 0x1907e0feUL, 0x4217971bUL, 0x9dfe75f8UL, 0x6fb0aa9dUL, 0xfd6063c7UL, 0x6aedd900UL, 0x25ed8b6dUL, 0x5241b60UL, 0x71934069UL, 0x3c8a9ea7UL, 0x7770cdb9UL, 0x1ef93948UL, 0xf72f62ddUL, 0x9d9ed588UL, 0xfa632ef4UL, 0x811dcd6UL, 0x479b3bdfUL, 0x36e4b5f9UL, 0x6eac90c7UL, 0xfa1cf8d1UL, 0xfd1e48fUL, 0x9c49cca3UL},
    {0xb1dc71dUL, 0x716acfcbUL, 0x58246b19UL, 0xbb2af8eeUL, 0x705b8585UL, 0x96189bf7UL, 0xfef2264aUL, 0xb4695957UL, 0x9ca14949UL, 0xbe176bdcUL, 0x34e88e42UL, 0xb215e2c9UL, 0x749cac01UL, 0x1a4eee0fUL, 0xd7db4430UL, 0xec49a41dUL, 0x51f9391fUL, 0xa245550bUL, 0xe9825397UL, 0x55618bffUL, 0xc56fb85dUL, 0x64e7e195UL, 0xa96074a5UL, 0xd7b88a7fUL, 0x8a3af735UL, 0x388d76e0UL, 0xabb66465UL, 0xe6adb81bUL, 0x9978dde6UL, 0x9eadb571UL, 0xd3b75cf8UL, 0xfef0ec96UL, 0x63f3c574UL, 0xf67fad5UL, 0xdc4aad3aUL, 0xb26fbfeUL, 0xbbbf1136UL, 0xff6183bUL, 0x2a9e9c5cUL, 0x12622924UL, 0x8bcd1c4bUL, 0xced7c6d1UL, 0xb91dfeacUL, 0xc24de776UL, 0x4127f3d0UL, 0x26b3b004UL, 0x74c1afbcUL, 0x3f33d1b4UL},
    {0x6ed61d20UL, 0x67bdb4b1UL, 0xd9795be9UL, 0x8b93cee9UL, 0xe2cdd728UL, 0xa14aad35UL, 0x6727c7edUL, 0x195ef825UL, 0x16c5c0a3UL, 0xf7ad468cUL, 0x23019198UL, 0x12724719UL, 0x98e31a06UL, 0x4aeae0afUL, 0x81802bd2UL, 0x5009280bUL, 0xf77732ddUL, 0xd2d7250cUL, 0x4e9b9382UL, 0xb385c51dUL, 0x8310db29UL, 0x639b802UL, 0x87e227eeUL, 0x6882ac6aUL, 0x86d198f8UL, 0xdbdbf61bUL, 0xc7e046ccUL, 0x23290f75UL, 0xb5330fb6UL, 0x2d5ea0eeUL, 0xbe0e01fUL, 0x12165226UL, 0x337a2e46UL, 0xe3b580c6UL, 0x4202f3e3UL, 0x46870245UL, 0x302c509fUL, 0x81c3b1cbUL, 0xcca9f499UL, 0x91dcbebUL, 0x6b5ac732UL, 0xf46cd5dcUL, 0x35828e2bUL, 0x10500dc5UL, 0x38e9d5c7UL, 0xcd4e0132UL, 0x9e99f3f9UL, 0xedf91cd3UL},
};

static unsigned long f0(long a0, long a1, unsigned char a2);
static unsigned long f1(long a0, long a1, signed char a2);
static long f2(signed char a0, unsigned long a1, unsigned long a2);
static short f3(unsigned long a0, long a1, unsigned char a2);
static unsigned char f4(short a0, unsigned long a1, short a2);
static short f5(short a0, long a1, long a2);
static unsigned char f6(unsigned long a0, unsigned long a1, short a2);
static unsigned char f7(long a0, unsigned char a1, long a2);
static unsigned short f8(unsigned char a0, short a1, signed char a2);
static unsigned short f9(unsigned short a0, unsigned long a1, short a2);

static unsigned long f0(long a0, long a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)1;
    unsigned char i1, i2, i3, i4;
    if (a2 == 0) return a1;
    return (unsigned long)(((unsigned char)(t_u32[(((unsigned short)(256) + (unsigned short)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((signed char)(0x8000U) >= (long)(t_s8[(((unsigned short)(g_u16[0]) % ((unsigned short)(0x10000UL) | 1))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a2) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(255) << ((g_u16[1]) & 31))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(a1) ^ (unsigned long)(a0))) >> 2) & 15) << 8) + (((unsigned short)(((long)(g_u32[3]) >> ((g_u16[3]) & 31))) >> 2) & 255)]) & 3]) >> ((2) & 15))) >> 2) & 255)]) & 3]) << ((t_s32[(t_u8[(((short)(a0) >= (unsigned long)(g_u32[1]))) & 3]) & 3]) & 15))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a2) % ((unsigned char)(a2) | 1))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(v0) - (unsigned long)(v0))) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 255)]) & 3]))) & 3]) * (unsigned char)(t_u16[((*p_u32)) & 3])));
}

static unsigned long f1(long a0, long a1, signed char a2)
{
    unsigned short v0 = (unsigned short)1;
    unsigned char i1, i2, i3, i4;
    a1 = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u8[3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_u32[(v0) & 3]) >> ((t_s32[(((unsigned short)(a0) - (unsigned short)(t_u8[(((unsigned long)(t_s16[(0x10000UL) & 3]) + (unsigned long)(g_u8[1]))) & 3]))) & 3]) & 15))) >> 2) & 255)]);
    if (((unsigned short)(t_u32[(((unsigned short)(128) >> ((a0) & 15))) & 3]) * (unsigned short)(t_s32[(((unsigned short)(a0) & (unsigned short)(a2))) & 3]))) {
        a2 = (signed char)((*p_u8));
    }
    return (unsigned long)(((unsigned char)(g_u8[1]) * (unsigned char)(t_u16[(((unsigned char)(4660) + (unsigned char)(v0))) & 3])));
}

static long f2(signed char a0, unsigned long a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)256;
    unsigned char i1, i2, i3, i4;
    g_s16[0] = (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(0x7fffffffUL) + (unsigned short)(0xdeadbeefUL))) >> 2) & 15) << 8) + (((unsigned short)(g_u16[0]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((a2) ? (a0) : (g_s8[0]))) >> 2) & 255)]);
    t_s8[(((unsigned char)(0x7fffffffUL) / ((unsigned char)((*p_u16)) | 1))) & 3] = (signed char)(g_s32[0]);
    return (long)((((*p_u8)) || (g_u32[2])));
}

static short f3(unsigned long a0, long a1, unsigned char a2)
{
    short v0 = (short)256;
    unsigned char i1, i2, i3, i4;
    if (a2 == 1) return 256;
    v0 = (short)(t_u8[(((unsigned char)(a2))) & 3]);
    return (short)(g_u8[1]);
}

static unsigned char f4(short a0, unsigned long a1, short a2)
{
    unsigned char v0 = (unsigned char)127;
    unsigned char i1, i2, i3, i4;
    if (a2 == 0) return t_u32[(((unsigned char)(2) & (unsigned char)(4660))) & 3];
    a1 = (unsigned long)(((unsigned short)(((unsigned char)(t_s16[(((unsigned long)(t_s16[(a2) & 3]) > (short)(t_u32[(((unsigned long)(t_u32[(((unsigned short)(g_s16[1]) ^ (unsigned short)(g_u16[2]))) & 3]) ^ (unsigned long)(t_u8[(g_u16[2]) & 3]))) & 3]))) & 3]) / ((unsigned char)(t_u16[(((unsigned char)(255) / ((unsigned char)(g_u16[2]) | 1))) & 3]) | 1))) & (unsigned short)(((unsigned short)(g_u8[2]) << ((a0) & 15)))));
    if (((unsigned char)(127) + (unsigned char)(g_s16[2]))) {
        t_s8[(((unsigned long)(0x80000000UL) << ((g_s8[3]) & 31))) & 3] = (signed char)(((unsigned long)(((unsigned short)(g_u16[3]))) >> ((((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(1) & (unsigned short)(0x12345UL))) >> 2) & 15) << 8) + (((unsigned short)(((short)(g_u32[0]))) >> 2) & 255)]) & 31)));
    }
    return (unsigned char)(((unsigned char)(g_s16[3]) >> (((*p_u8)) & 7)));
}

static short f5(short a0, long a1, long a2)
{
    unsigned long v0 = (unsigned long)1;
    unsigned char i1, i2, i3, i4;
    return (short)(t_u8[(((a0) ? (a1) : (2))) & 3]);
}

static unsigned char f6(unsigned long a0, unsigned long a1, short a2)
{
    long v0 = (long)0x8000U;
    unsigned char i1, i2, i3, i4;
    v0 = (long)(t_s8[(((short)(0xffffU))) & 3]);
    return (unsigned char)(2);
}

static unsigned char f7(long a0, unsigned char a1, long a2)
{
    short v0 = (short)2;
    long v1 = (long)127;
    long v2 = (long)128;
    unsigned char i1, i2, i3, i4;
    g_s8[3] = (signed char)((unsigned char)g_s8[3] | (unsigned char)(((unsigned char)(((1) && (t_u32[(((unsigned char)(127) >> ((32767) & 7))) & 3]))))));
    a1 = (unsigned char)(f5(((unsigned short)(127) * (unsigned short)(g_u16[3])), a1, ((signed char)((*p_u8)) >> (((*p_u8)) & 7))));
    g_u32[3] = (unsigned long)(((unsigned char)(f5(((unsigned char)(t_u32[(((unsigned long)(t_u32[(((unsigned short)(32767) - (unsigned short)(a0))) & 3]) << ((g_s8[2]) & 31))) & 3]) + (unsigned char)(t_u32[(((unsigned char)(32767) << ((g_u16[1]) & 7))) & 3])), 200, 32768)) / ((unsigned char)(((unsigned long)(0x10000UL))) | 1)));
    return (unsigned char)(((f1(((unsigned char)(a0) & (unsigned char)(g_s32[2])), v1, ((unsigned long)(g_u16[2]) != (unsigned short)(128)))) ? (v1) : (((unsigned short)(t_u16[(f2(1, 200, (~(unsigned char)((*p_u8))))) & 3]) * (unsigned short)(1)))));
}

static unsigned short f8(unsigned char a0, short a1, signed char a2)
{
    unsigned short v0 = (unsigned short)2;
    unsigned short v1 = (unsigned short)1;
    unsigned short v2 = (unsigned short)0x8000U;
    unsigned char i1, i2, i3, i4;
    g_s16[0] = (short)((unsigned short)g_s16[0] ^ (unsigned short)(f6(((unsigned short)(v2) + (unsigned short)(t_s16[(((signed char)(v0) == (short)(t_u32[(((unsigned long)(g_u8[3]) + (unsigned long)(g_u16[3]))) & 3]))) & 3])), v2, 32768)));
    v0 += (unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(128) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((v0) ? (g_u8[2]) : (v2))) >> 2) & 15) << 8) + (((unsigned short)(t_u32[(((unsigned short)(0xffffffffUL) * (unsigned short)(g_u8[3]))) & 3]) >> 2) & 255)]) >> 2) & 255)]);
    g_u32[3] = (unsigned long)(f5(200, ((v1) ? (g_s32[0]) : (0xdeadbeefUL)), ((long)(t_u32[(((unsigned long)(g_u16[3]) - (unsigned long)(128))) & 3]) >> ((g_u8[0]) & 31))));
    (*p_u16) += (unsigned short)(f4(1, ((unsigned short)(v1) * (unsigned short)(255)), 100));
    (*p_u32) = (unsigned long)(f4(((unsigned short)(255) & (unsigned short)(g_s32[3])), ((g_u8[1]) ? (7) : (0xffffU)), ((short)(v0))));
    return (unsigned short)(f0(((t_s8[(t_u16[(((unsigned long)(3) + (unsigned long)(g_s32[1]))) & 3]) & 3]) ? ((*p_u8)) : (t_u32[(a1) & 3])), ((unsigned char)(0xffffU) % ((unsigned char)(g_s8[0]) | 1)), ((unsigned long)(t_s8[(((unsigned char)(g_u32[2]) | (unsigned char)(v1))) & 3]) <= (unsigned long)(a2))));
}

static unsigned short f9(unsigned short a0, unsigned long a1, short a2)
{
    unsigned char v0 = (unsigned char)1;
    short v1 = (short)0xffffffffUL;
    unsigned long v2 = (unsigned long)7;
    unsigned char i1, i2, i3, i4;
    if (f6(((unsigned char)((*p_u32)) * (unsigned char)(0x12345UL)), f1(4660, 128, t_u32[(f3(((unsigned short)(v0) ^ (unsigned short)(a1)), ((unsigned long)(t_s16[(((unsigned long)(a0))) & 3]) | (unsigned long)(t_s16[(g_u16[0]) & 3])), ((signed char)(t_u8[(g_s16[3]) & 3]) > (unsigned char)(t_u16[(((unsigned short)(2) * (unsigned short)((*p_u16)))) & 3])))) & 3]), ((unsigned char)(g_s32[0]) >> ((0xdeadbeefUL) & 7)))) {
        (*p_u16) -= (unsigned short)(((((short)((*p_u32)))) ? (f5(7, ((t_s8[(((unsigned long)(0x8000U) | (unsigned long)((*p_u8)))) & 3]) ? (0x10000UL) : (t_u16[(((unsigned long)(1) + (unsigned long)((*p_u16)))) & 3])), ((256) || (a2)))) : (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u32)) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(a1) - (unsigned short)(g_u8[1]))) >> 2) & 255)])));
    } else {
        g_s32[3] = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((3) ? (v1) : (g_u32[0]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_u8[(((unsigned char)(g_u16[2]) >> ((1) & 7))) & 3]) / ((unsigned char)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((-(unsigned char)(0x8000U))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(a0) * (unsigned short)((*p_u8)))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_s16[0]) | (unsigned short)(v0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(g_s16[2]) - (unsigned long)(a1))) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(0xffffU) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 255)]) & 3]) | 1))) >> 2) & 255)]);
    }
    t_s8[(f5(100, 1, 200)) & 3] = (signed char)(((signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_u32[2]) == (unsigned long)(0x10000UL))) >> 2) & 15) << 8) + (((unsigned short)((~(unsigned long)(v0))) >> 2) & 255)])));
    g_u8[2] = (unsigned char)(((long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(0x10000UL) + (unsigned long)((*p_u16)))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((v0) ? (t_u32[(t_u8[(((unsigned long)(g_s8[1]) - (unsigned long)(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s16[(((short)(t_u8[(((signed char)(g_s16[0]) >> ((t_s8[(((a0) ? (g_u16[1]) : (0x12345UL))) & 3]) & 7))) & 3]) < (signed char)(v2))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((short)(a0))) >> 2) & 255)]) & 3]))) & 3]) & 3]) : (v1))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s16[(((unsigned char)(0x10000UL) * (unsigned char)(g_s16[0]))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a0))) >> 2) & 255)]) >> 2) & 255)]) & 3]) ^ (unsigned long)(t_u16[(((unsigned char)(v1) | (unsigned char)(g_s8[0]))) & 3]))) >> 2) & 255)]) >= (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((g_u32[3]) ? (a1) : (127))) >> 2) & 15) << 8) + (((unsigned short)(g_s8[2]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((short)(g_u16[0]))) >> 2) & 255)])));
    for (i1 = 0; i1 < 3; i1++) {
        g_u32[2] = (unsigned long)(f5(((t_u8[(((signed char)(g_s32[1]) >> ((t_u32[(((unsigned long)((*p_u32)) != (signed char)(v2))) & 3]) & 7))) & 3]) && (g_u16[3])), 200, ((unsigned char)((*p_u16)) << (((*p_u32)) & 7))));
    }
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(2) + (unsigned long)(t_s8[(1) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(g_u8[3]) >> 2) & 255)]) {
        (*p_u32) = (unsigned long)(f3(((unsigned long)(0xdeadbeefUL) - (unsigned long)(128)), ((unsigned long)((*p_u8))), ((unsigned char)(t_u32[(((unsigned long)(t_s16[(((unsigned short)(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((5) ? (127) : ((*p_u16)))) >> 2) & 15) << 8) + (((unsigned short)(((32767) ? (g_u32[0]) : (g_s16[0]))) >> 2) & 255)]) & 3]))) & 3]) - (unsigned long)(g_s32[0]))) & 3]) * (unsigned char)(0x8000U))));
    } else {
        g_s16[3] = (short)((unsigned short)g_s16[3] & (unsigned short)(f2(((v1) ? (a2) : (t_u32[(0xffffffffUL) & 3])), 0, ((unsigned short)(g_s16[2]) * (unsigned short)((*p_u8))))));
        for (i2 = 0; i2 < 4; i2++) {
            t_u8[(0x12345UL) & 3] = (unsigned char)(((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s8[(t_u8[(((unsigned long)(g_s16[2]) | (unsigned long)(v1))) & 3]) & 3]) >> 2) & 15) << 8) + (((unsigned short)(a0) >> 2) & 255)]) + (unsigned short)(((signed char)(g_u32[0]) >> ((t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u32[(((unsigned char)(t_u16[(((unsigned short)(g_s8[2]) - (unsigned short)(0x8000U))) & 3]) >> ((128) & 7))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_s32[((-(unsigned long)(a2))) & 3]) % ((unsigned char)(v1) | 1))) >> 2) & 255)]) & 3]) & 7)))));
            a0 = (unsigned short)(f6(f0(((short)(t_s32[(((short)(g_s16[1]))) & 3]) != (long)(a2)), a0, ((unsigned long)(t_s8[(((unsigned short)(t_s8[(v0) & 3]) ^ (unsigned short)(g_s16[2]))) & 3]))), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((g_s16[1]) || (a1))) >> 2) & 15) << 8) + (((unsigned short)(v0) >> 2) & 255)], ((unsigned char)(t_u8[(((unsigned long)(0x80000000UL) >> ((g_s16[1]) & 31))) & 3]) % ((unsigned char)(0x7fffffffUL) | 1))));
        }
    }
    return (unsigned short)(((unsigned long)(f1(0, 200, 0)) - (unsigned long)(f5(v2, (*p_u8), v2))));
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

static void fz_table(void)
{
    unsigned short k;
    for (k = 0; k < 4096; k++) ((unsigned char *)0x00A000)[k] = (unsigned char)(k * 7 + (k >> 8) * 13);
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
        fz_res[j * 10 + 0] = (unsigned long)f0((long)fz_in[j][0], (long)fz_in[j][1], (unsigned char)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((long)fz_in[j][3], (long)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (unsigned long)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (long)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((short)fz_in[j][12], (unsigned long)fz_in[j][13], (short)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((short)fz_in[j][15], (long)fz_in[j][16], (long)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((unsigned long)fz_in[j][18], (unsigned long)fz_in[j][19], (short)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((long)fz_in[j][21], (unsigned char)fz_in[j][22], (long)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((unsigned char)fz_in[j][24], (short)fz_in[j][25], (signed char)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((unsigned short)fz_in[j][27], (unsigned long)fz_in[j][28], (short)fz_in[j][29]);
        fz_emp[j * 10 + 9] = fz_empreinte();
    }
    fz_fait = 0x5A;
}

void ngc_game_init(void)
{
    fz_fait = 0;
    fz_table();
    fz_run();
}

void ngc_game_tick(void)
{
}

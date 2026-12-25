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
    {0x776fUL, 0x6102UL, 0xb506UL, 0x5ca8UL, 0x28edUL, 0x7ea1UL, 0xa53aUL, 0xffff275bUL, 0x7734UL, 0x31eeUL, 0x7fff3298UL, 0x2842UL, 0xdead06a9UL, 0x1d52UL, 0x13c51UL, 0x608aUL, 0x42edUL, 0xb804UL, 0x16308UL, 0xf37UL, 0xb9f5UL, 0x3230UL, 0x7fffd63fUL, 0xb43bUL, 0x32d3UL, 0x102b1UL, 0x35cfUL, 0x727eUL, 0xdead6edaUL, 0x30b2UL},
    {0x1150aUL, 0x2aacUL, 0x1c285UL, 0x7440UL, 0xb4d1UL, 0x517aUL, 0xd4bfUL, 0x12a5aUL, 0xbd51UL, 0x5e5eUL, 0x7fff6a23UL, 0x7333UL, 0xa996UL, 0xe9bcUL, 0xbb4UL, 0xb8d9UL, 0x1eacUL, 0x5985UL, 0x8a6aUL, 0x1cd22UL, 0x20f9UL, 0x361fUL, 0x3a71UL, 0xfcd1UL, 0xeed1UL, 0xbbd8UL, 0x3575UL, 0x5689UL, 0x1896cUL, 0xdead2c7fUL},
    {0x95faUL, 0xdead759eUL, 0x6940UL, 0x11023UL, 0x7ffff117UL, 0x7fff26ddUL, 0xcd52UL, 0xb67bUL, 0x4c0eUL, 0x7d78UL, 0x931UL, 0x3445UL, 0x79b0UL, 0xf177UL, 0xa808UL, 0x70cUL, 0x42aUL, 0x8734UL, 0x127e4UL, 0x3717UL, 0x7fff7edbUL, 0x23ecUL, 0xfb35UL, 0xe68UL, 0x650bUL, 0x3579UL, 0x64e1UL, 0xffffab5bUL, 0xf332UL, 0xffff076aUL},
    {0x2c54UL, 0xdead43b7UL, 0x6860UL, 0xdfdUL, 0xfa59UL, 0xfbdcUL, 0x5861UL, 0x803fUL, 0xc1ccUL, 0xffff72b9UL, 0xb4e1UL, 0x15cefUL, 0xbab4UL, 0x25e4UL, 0x9b2dUL, 0x2a46UL, 0xdeadac5fUL, 0x80004540UL, 0xb7d4UL, 0xc456UL, 0x1f0fUL, 0x808aUL, 0x7fffa93bUL, 0x8f6cUL, 0x1dcb0UL, 0xb2e1UL, 0x8000a990UL, 0x13187UL, 0xf551UL, 0xdead0156UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xbcaea1aaUL, 0x5d97babcUL, 0x2ca87606UL, 0xe2938d94UL, 0x3dd37aacUL, 0x2a89701cUL, 0xc0cefd93UL, 0xd2989611UL, 0xd39114f4UL, 0xb69cf3bdUL, 0x34c7f862UL, 0x421b54c3UL, 0xeb6ae1dfUL, 0xfa9001a4UL, 0x97480fe6UL, 0x7234d58eUL, 0x2c9a6c5eUL, 0xbadad5d2UL, 0x3492c3e8UL, 0x9dc7d27aUL, 0x7b22a89bUL, 0x8260cc6aUL, 0xc023502dUL, 0x56c9dddcUL, 0xf0dd93caUL, 0xf5a8060bUL, 0xd24d6282UL, 0x47137b2bUL, 0x88a6a214UL, 0xfc55a7c6UL, 0xaeebea93UL, 0xd2ac6b06UL, 0xbac60f1aUL, 0xd20a396aUL, 0x3fd1b119UL, 0x8553fbc1UL, 0x300aea3dUL, 0xc9109ec3UL, 0xaf47115cUL, 0xe2bd815cUL, 0xf3eabe2dUL, 0x213646baUL, 0xe2dd90e4UL, 0xd3df9cf0UL, 0x7c1fb7b0UL, 0x3aea10a9UL, 0x3bbe642eUL, 0x6bcb51e9UL},
    {0x3a94528UL, 0x736ee539UL, 0x1f7ffc97UL, 0x3feb66d9UL, 0x591aa6a1UL, 0x9340be5bUL, 0x3bafd8b3UL, 0xe7a48f61UL, 0x69d1537UL, 0xa200dd07UL, 0xae8ba4e2UL, 0x6c74cd18UL, 0xc831e0b7UL, 0x9b1c61ceUL, 0x348cdc73UL, 0x6e12d34aUL, 0xf075633eUL, 0xb9f53916UL, 0x27bd79c9UL, 0x22ce4269UL, 0xd08932e1UL, 0x879f582dUL, 0x6de0a00bUL, 0x60a31a4cUL, 0x34de7706UL, 0x4cbf83d1UL, 0x7a388693UL, 0xa1713a3UL, 0x5513e289UL, 0xbf9e57a0UL, 0x45da528fUL, 0x20d625d1UL, 0x72e8e807UL, 0xeb97b0e4UL, 0x285c1fa0UL, 0x3d0a5904UL, 0xdecfbe0UL, 0x3e2ea2deUL, 0x6a51b8b0UL, 0x4cc2349eUL, 0xaebbd143UL, 0xaf5efd90UL, 0x1240f39cUL, 0x1b269a3cUL, 0xd80b0cbdUL, 0x593ca40eUL, 0x3d2fa490UL, 0x9baa5710UL},
    {0x408bf7dcUL, 0x41e146baUL, 0x41172814UL, 0xaa285f6bUL, 0xc84e8ec0UL, 0x63cdf176UL, 0xdacc06beUL, 0xc3fc039aUL, 0x44876d5eUL, 0x6a381437UL, 0x67c34262UL, 0x4b4eb79dUL, 0x7c3a365fUL, 0x4b848decUL, 0x455b527fUL, 0xf525fd87UL, 0xa0e417aeUL, 0x1fcd45b4UL, 0x16992884UL, 0xc5de32a6UL, 0xe0b2443bUL, 0x5b35d2efUL, 0x75aa1439UL, 0x9e5bc3a0UL, 0x6c57a9daUL, 0xd39c1138UL, 0x9e1a2251UL, 0xb77b15bdUL, 0xe0a0f356UL, 0x794cf217UL, 0xc571f659UL, 0xe0b88772UL, 0xa4eec7UL, 0x1e374f97UL, 0xe93a43e6UL, 0x3f8e451aUL, 0x8a79c09fUL, 0x4f32b5e9UL, 0x6611752bUL, 0xa276345UL, 0xba2f2c9fUL, 0xc9edcc4UL, 0xf02adf4UL, 0x26bea554UL, 0x20adec87UL, 0xdff0f4ecUL, 0xb62797ddUL, 0xd77ea7d1UL},
    {0xb866aa5fUL, 0x3d1b9d20UL, 0xd3802590UL, 0x65210ee5UL, 0x72a358e0UL, 0xa092722cUL, 0x21a402e4UL, 0x7b5e6e3bUL, 0x94115386UL, 0x9274c19UL, 0x5093b940UL, 0x87ce63eeUL, 0x3aa0275bUL, 0xe9e4a0a8UL, 0x59111399UL, 0x66348095UL, 0x82280c9eUL, 0x3b2d1c02UL, 0xb3a5a971UL, 0x6363bbdbUL, 0xf96f11c6UL, 0x64d541fdUL, 0x3cb9df74UL, 0x24eeb98cUL, 0xd9eab1e8UL, 0x7bd1a7aUL, 0xf3709570UL, 0xe63ee137UL, 0x8b69abe9UL, 0x4b17a4eUL, 0xa34ab190UL, 0xd6051094UL, 0x861c89ecUL, 0xe25048bUL, 0xacdd3f2dUL, 0x4233039bUL, 0x30efa468UL, 0x154ce44aUL, 0xd5cf6296UL, 0x1405755aUL, 0xf991002bUL, 0xfbf80b1aUL, 0x4b65d298UL, 0x8834baebUL, 0x995c9273UL, 0x1c0a69e6UL, 0x38f10f0UL, 0x58bf98cUL},
};

static unsigned long f0(short a0, long a1, long a2);
static unsigned char f1(signed char a0, unsigned char a1, long a2);
static unsigned char f2(long a0, long a1, signed char a2);
static signed char f3(unsigned char a0, unsigned short a1, unsigned long a2);
static unsigned char f4(unsigned short a0, long a1, short a2);
static signed char f5(signed char a0, unsigned char a1, long a2);
static short f6(unsigned short a0, signed char a1, unsigned short a2);
static unsigned long f7(short a0, short a1, unsigned char a2);
static unsigned char f8(signed char a0, unsigned long a1, unsigned char a2);
static unsigned long f9(unsigned short a0, signed char a1, unsigned short a2);

static unsigned long f0(short a0, long a1, long a2)
{
    unsigned long v0 = (unsigned long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    return (unsigned long)(((short)((*p_u8)) == (unsigned long)(g_s8[2])));
}

static unsigned char f1(signed char a0, unsigned char a1, long a2)
{
    unsigned short v0 = (unsigned short)7;
    unsigned char i1, i2, i3, i4;
    g_u8[1] = (unsigned char)(1);
    return (unsigned char)(((unsigned char)(128) ^ (unsigned char)(g_u8[2])));
}

static unsigned char f2(long a0, long a1, signed char a2)
{
    signed char v0 = (signed char)0x8000U;
    unsigned char i1, i2, i3, i4;
    if (a1 == 1) return g_s8[3];
    g_u16[0] = (unsigned short)(((unsigned short)(((long)(g_s16[2]))) % ((unsigned short)(t_u8[(((unsigned char)(g_s8[2]) - (unsigned char)(t_u16[(((unsigned char)(127) + (unsigned char)(g_u8[2]))) & 3]))) & 3]) | 1)));
    return (unsigned char)(((unsigned short)(2) << ((a0) & 15)));
}

static signed char f3(unsigned char a0, unsigned short a1, unsigned long a2)
{
    signed char v0 = (signed char)127;
    unsigned char i1, i2, i3, i4;
    if (a2 == 0) return g_s16[0];
    v0 = (signed char)(((unsigned char)((*p_u16)) / ((unsigned char)(((unsigned long)((*p_u16)) - (unsigned long)((*p_u16)))) | 1)));
    if (t_u8[(((signed char)(t_u32[(v0) & 3]))) & 3]) {
        v0 = (signed char)(g_u8[1]);
    } else {
        g_s8[0] = (signed char)(((short)(((unsigned short)(t_u32[((-(unsigned short)((*p_u32)))) & 3]) | (unsigned short)(t_u32[(((unsigned long)(t_u8[(((unsigned char)(0x10000UL))) & 3]) == (signed char)(a1))) & 3]))) >> ((((signed char)((*p_u32)))) & 15)));
    }
    return (signed char)(((unsigned long)(t_s32[(((unsigned char)(0xffffU) ^ (unsigned char)(a2))) & 3]) >> ((g_u32[1]) & 31)));
}

static unsigned char f4(unsigned short a0, long a1, short a2)
{
    signed char v0 = (signed char)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    a2 = (short)(((short)(((signed char)(g_u8[3]) > (unsigned long)(t_s8[((-(unsigned char)(32767))) & 3]))) >= (signed char)(((unsigned char)(0x10000UL) * (unsigned char)(t_u8[(((unsigned char)(t_u32[(((unsigned long)(t_s32[(a1) & 3]) ^ (unsigned long)((*p_u32)))) & 3]) - (unsigned char)(0xffffU))) & 3])))));
    return (unsigned char)(((unsigned long)(t_u8[(((unsigned char)(a1))) & 3]) + (unsigned long)(g_u16[0])));
}

static signed char f5(signed char a0, unsigned char a1, long a2)
{
    unsigned long v0 = (unsigned long)0;
    unsigned char i1, i2, i3, i4;
    a0 = (signed char)(((unsigned char)(((unsigned char)(g_s32[3]) | (unsigned char)((*p_u32)))) | (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s16[(((signed char)((*p_u8)))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(0) + (unsigned long)(0x80000000UL))) >> 2) & 255)])));
    if (g_s32[2]) {
        t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(v0) >> 2) & 15) << 8) + (((unsigned short)(t_s16[(g_s16[1]) & 3]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((short)((*p_u32)) >> ((a1) & 15))) >> 2) & 255)]) & 3] = (unsigned long)(((unsigned long)(((v0) && (0x80000000UL))) ^ (unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(a1) | (unsigned short)(0x7fffffffUL))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(32767) | (unsigned short)(g_u16[0]))) >> 2) & 255)])));
    }
    return (signed char)(((unsigned short)(0x80000000UL) >> ((g_u32[0]) & 15)));
}

static short f6(unsigned short a0, signed char a1, unsigned short a2)
{
    short v0 = (short)256;
    unsigned char i1, i2, i3, i4;
    if (a0 == 1) return t_u16[(7) & 3];
    a1 = (signed char)(((unsigned char)(((unsigned short)(g_u8[1]) >> ((0x10000UL) & 15))) * (unsigned char)(128)));
    return (short)(((unsigned long)(t_u8[(((unsigned short)((*p_u32)) * (unsigned short)((*p_u16)))) & 3]) - (unsigned long)(a1)));
}

static unsigned long f7(short a0, short a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)7;
    long v1 = (long)256;
    unsigned long v2 = (unsigned long)255;
    unsigned char i1, i2, i3, i4;
    a1 = (short)((unsigned short)a1 | (unsigned short)(f1(300, 1, ((unsigned short)(g_u16[2]) * (unsigned short)(0x80000000UL)))));
    if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(0x8000U) >> ((a2) & 15))) >> 2) & 15) << 8) + (((unsigned short)((*p_u16)) >> 2) & 255)]) {
        a2 = (unsigned char)(((unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(0x8000U) + (unsigned char)(a0))) >> 2) & 15) << 8) + (((unsigned short)(255) >> 2) & 255)]) | (unsigned char)((*p_u32))));
        if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(a1) << ((v2) & 31))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(t_u32[(((unsigned long)(t_u8[(((unsigned char)(g_s8[0]) - (unsigned char)(v0))) & 3]) & (unsigned long)(t_s16[((((*p_u16)) && (t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a1) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)((*p_u8)) * (unsigned short)(a1))) >> 2) & 255)]) & 3]))) & 3]))) & 3]) >> (((*p_u16)) & 7))) >> 2) & 255)]) {
            g_u8[3] = (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_u8[0]) >> 2) & 15) << 8) + (((unsigned short)(3) >> 2) & 255)]);
        } else {
            v1 = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(0x7fffffffUL) << (((*p_u16)) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((long)(127))) >> 2) & 255)]);
            t_s16[(f0(t_s32[(((long)(g_u8[3]))) & 3], g_u16[1], (*p_u32))) & 3] = (short)(f3(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_u16[0]) / ((unsigned char)(t_u16[(0xffffU) & 3]) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(7) >> ((127) & 31))) >> 2) & 15) << 8) + (((unsigned short)(v0) >> 2) & 255)]) >> 2) & 255)], t_u32[((!(unsigned long)(3))) & 3], 1));
        }
    } else {
        v1 = (long)((unsigned long)v1 | (unsigned long)(((unsigned long)(((unsigned short)(a0) & (unsigned short)(g_u16[2]))) << ((((long)(t_u16[(((unsigned short)(t_s16[(((unsigned char)((*p_u8)))) & 3]))) & 3]) >> ((t_u32[(t_s8[(f3(0, 2, ((unsigned short)(0) * (unsigned short)((*p_u16))))) & 3]) & 3]) & 31))) & 31))));
        if (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(g_u32[1]) > (long)(g_u32[2]))) >> 2) & 15) << 8) + (((unsigned short)(0xdeadbeefUL) >> 2) & 255)]) {
            g_s32[2] = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_u8[(((unsigned char)(g_s8[0]) - (unsigned char)(t_s32[(((unsigned long)(v0) + (unsigned long)((*p_u16)))) & 3]))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(0) >> 2) & 255)]);
        } else {
            t_s16[(((unsigned short)(v2) / ((unsigned short)(v0) | 1))) & 3] = (short)(((unsigned char)(((short)((*p_u8)) <= (unsigned char)((*p_u16)))) - (unsigned char)(g_u8[1])));
            g_s32[3] = (long)(((short)(((g_u8[3]) && (2))) >> ((f3(((unsigned char)(g_s8[0]) ^ (unsigned char)(256)), 2, (-(unsigned long)(a1)))) & 15)));
        }
    }
    t_s32[(f1(7, ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)((*p_u32)) + (unsigned long)((*p_u8)))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(v2) + (unsigned char)(a0))) >> 2) & 255)], ((unsigned long)(255) << ((0) & 31)))) & 3] = (long)(((unsigned char)(f3(200, 2, ((unsigned short)(t_u32[(((signed char)(t_s16[((((*p_u16)) || (v0))) & 3]) >> ((g_s8[1]) & 7))) & 3]) / ((unsigned short)(v2) | 1)))) - (unsigned char)(f3(((signed char)(t_u32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_s32[0]) >> (((*p_u8)) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(a2))) >> 2) & 255)]) & 3]) != (signed char)(a1)), 300, ((t_s16[(((unsigned long)((*p_u8)) - (unsigned long)((*p_u8)))) & 3]) ? (1) : (128))))));
    g_s32[3] = (long)(f0(0, 2, 100));
    a1 = (short)(f4(7, ((unsigned char)(0x12345UL) << ((v1) & 7)), g_s8[2]));
    return (unsigned long)(f4(((unsigned char)(v0) << ((128) & 7)), 7, ((unsigned short)(a2) + (unsigned short)(0x10000UL))));
}

static unsigned char f8(signed char a0, unsigned long a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)0xdeadbeefUL;
    unsigned short v1 = (unsigned short)128;
    unsigned long v2 = (unsigned long)0x10000UL;
    unsigned char i1, i2, i3, i4;
    g_u8[3] += (unsigned char)(((unsigned long)(f6(((unsigned char)(g_u16[0]) << ((t_u16[(((long)(g_s8[3]))) & 3]) & 7)), ((unsigned char)(5) + (unsigned char)(g_s8[0])), 0)) - (unsigned long)(((short)(g_u32[3]) >> ((a1) & 15)))));
    return (unsigned char)(((long)(((g_s8[3]) || (a2)))));
}

static unsigned long f9(unsigned short a0, signed char a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)4660;
    signed char v1 = (signed char)5;
    signed char v2 = (signed char)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (f5(200, ((long)(t_s16[(t_s8[(((g_u32[0]) && (0x80000000UL))) & 3]) & 3])), ((unsigned short)(t_s32[(t_s8[(((unsigned char)(t_s32[((-(unsigned char)(t_s32[(((g_u32[1]) || (t_u8[(((t_s16[(((unsigned char)(t_u32[(((t_u8[(t_u8[(((0x12345UL) && (32767))) & 3]) & 3]) ? (0xffffU) : (7))) & 3]) ^ (unsigned char)(t_u16[(((unsigned char)(t_u8[(((unsigned char)(0xffffffffUL) << ((a0) & 7))) & 3]) / ((unsigned char)(a2) | 1))) & 3]))) & 3]) && (32767))) & 3]))) & 3]))) & 3]) & (unsigned char)(v1))) & 3]) & 3]) << ((t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((~(unsigned short)(g_u8[1]))) >> 2) & 15) << 8) + (((unsigned short)(((short)(v2) >> ((4660) & 15))) >> 2) & 255)]) & 3]) & 15)))) {
        if (1) {
            a1 = (signed char)(((unsigned long)(((unsigned short)(255) * (unsigned short)(a2))) << ((((long)(g_u16[2]))) & 31)));
            g_u16[0] = (unsigned short)(((((a0) || (v2))) ? (((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((g_u32[0]) ? (32767) : (256))) >> 2) & 15) << 8) + (((unsigned short)(g_u8[2]) >> 2) & 255)]) : (f3(((unsigned char)(a0) <= (unsigned char)(t_u8[((!(unsigned long)(32767))) & 3])), ((unsigned short)(t_s8[(((unsigned char)(v1))) & 3]) / ((unsigned short)(t_u8[(t_u8[(((long)(t_s16[(5) & 3]))) & 3]) & 3]) | 1)), 0))));
        } else {
            g_u8[2] = (unsigned char)(((unsigned short)(((short)(g_u32[1]) >> ((g_u16[3]) & 15))) >> ((f5(((a2) ? (a1) : (4660)), 2, ((unsigned short)(t_u16[(((unsigned char)(v1))) & 3]) - (unsigned short)(v1)))) & 15)));
            g_u16[2] = (unsigned short)(((unsigned char)(f6(32768, a0, ((unsigned char)(t_s16[(((unsigned char)(g_s8[1]) != (long)(g_s8[1]))) & 3]) << ((a0) & 7)))) | (unsigned char)(f6(((unsigned short)(v1) + (unsigned short)(v2)), 100, 1))));
        }
        p_u8 = &t_u8[(((unsigned long)(t_u16[(((unsigned short)(v1) == (unsigned char)(v1))) & 3]) << ((5) & 31))) & 3];
    } else {
        (*p_u16) = (unsigned short)(((unsigned short)(255) * (unsigned short)(g_s32[2])));
        a0 = (unsigned short)(f0(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(g_s32[0]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(g_u16[3]) >> ((v0) & 31))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(t_s16[(a0) & 3]) - (unsigned char)(0x10000UL))) >> 2) & 255)]) >> 2) & 255)], ((unsigned long)(255) ^ (unsigned long)(g_u16[0])), 7));
    }
    g_u32[0] = (unsigned long)(f6(((unsigned char)(t_u32[(((signed char)(2))) & 3]) - (unsigned char)((*p_u8))), ((v2) || ((*p_u16))), ((unsigned short)(0x12345UL) ^ (unsigned short)((*p_u16)))));
    (*p_u32) = (unsigned long)(((unsigned char)(((unsigned char)(g_s32[1]) | (unsigned char)(v0))) >> ((((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(a2) % ((unsigned short)(a0) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_s32[2]) != (short)(t_s32[(g_u8[0]) & 3]))) >> 2) & 255)]) & 7)));
    return (unsigned long)(((unsigned char)(f6(((unsigned short)(a0) << ((t_u8[(((g_u8[0]) || (v2))) & 3]) & 15)), t_u32[(((long)(t_s8[((((*p_u16)) ? (t_u8[(((unsigned short)(g_u32[0]) * (unsigned short)(3))) & 3]) : (t_s32[(a2) & 3]))) & 3]) < (unsigned long)(a2))) & 3], 100)) ^ (unsigned char)(v2)));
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
        fz_res[j * 10 + 0] = (unsigned long)f0((short)fz_in[j][0], (long)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (unsigned char)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((long)fz_in[j][6], (long)fz_in[j][7], (signed char)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((unsigned char)fz_in[j][9], (unsigned short)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned short)fz_in[j][12], (long)fz_in[j][13], (short)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (unsigned char)fz_in[j][16], (long)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (signed char)fz_in[j][19], (unsigned short)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((short)fz_in[j][21], (short)fz_in[j][22], (unsigned char)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((signed char)fz_in[j][24], (unsigned long)fz_in[j][25], (unsigned char)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((unsigned short)fz_in[j][27], (signed char)fz_in[j][28], (unsigned short)fz_in[j][29]);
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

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
    {0x18918UL, 0xb891UL, 0xdeada333UL, 0x141d9UL, 0x18329UL, 0xde0dUL, 0x4e23UL, 0x6f5fUL, 0xd036UL, 0xffff4461UL, 0x1637UL, 0xcc11UL, 0xc3f6UL, 0x5b61UL, 0xe4c7UL, 0x763cUL, 0x7b4fUL, 0xec05UL, 0xf133UL, 0x825eUL, 0x13f2cUL, 0xdead0b00UL, 0xe8c5UL, 0xe0dUL, 0x7fff7979UL, 0xa5b4UL, 0x7fffd396UL, 0x322UL, 0x7fff46e0UL, 0x84bdUL},
    {0x3ec4UL, 0x1efa4UL, 0x1c0e7UL, 0x7c6dUL, 0x12e7cUL, 0xdeadd1d5UL, 0x602UL, 0x11537UL, 0x7fff3caaUL, 0xf23dUL, 0x6289UL, 0xdead7ef6UL, 0x18bd8UL, 0x4fbdUL, 0x1e512UL, 0x501dUL, 0x99c0UL, 0x18ffbUL, 0xdf83UL, 0x2c4aUL, 0x7b64UL, 0x7fff9aecUL, 0x6175UL, 0xe010UL, 0x77a3UL, 0x7fff44e3UL, 0x8000bab0UL, 0x4761UL, 0x37bbUL, 0x22d1UL},
    {0xcf2bUL, 0x56a5UL, 0x964UL, 0xf2UL, 0x531UL, 0x1e178UL, 0xeb1cUL, 0x7fff6a64UL, 0x17672UL, 0xdeadd188UL, 0x5312UL, 0x247bUL, 0x7d5fUL, 0x6978UL, 0xbbedUL, 0x8ffaUL, 0x4ed0UL, 0x977bUL, 0x607dUL, 0xecbaUL, 0x8000b18fUL, 0xa2cUL, 0x1d48UL, 0xfa2UL, 0x69b1UL, 0xffff5df7UL, 0xf527UL, 0x22a5UL, 0x307aUL, 0x751cUL},
    {0x401eUL, 0xa294UL, 0x83afUL, 0xa869UL, 0x9151UL, 0x5e44UL, 0x10baaUL, 0x8ee8UL, 0x9a4cUL, 0xdead9ae6UL, 0x1cdaaUL, 0xac2UL, 0xbd2eUL, 0x53a2UL, 0x6106UL, 0x3987UL, 0x4735UL, 0xbd3cUL, 0xdead1d35UL, 0x49dbUL, 0x48ddUL, 0x965cUL, 0xa839UL, 0x12a25UL, 0xffffe3e3UL, 0x55f0UL, 0x3407UL, 0xd231UL, 0x93e1UL, 0x6a9bUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xec5af5d6UL, 0x4034a5b6UL, 0x5d69e01UL, 0x2a5fc93eUL, 0xdfc9da1UL, 0x1bddd455UL, 0xb745e800UL, 0x3d14a78aUL, 0xf205bc98UL, 0xb8d7c6baUL, 0x63d552d4UL, 0x56ffb428UL, 0xc2eeb1a3UL, 0x6b19ad97UL, 0x77ebee38UL, 0x4489d81dUL, 0x221b1ebdUL, 0xcbacd8a2UL, 0xe57e5207UL, 0xf74406e0UL, 0x82fcf70UL, 0xadaa9e19UL, 0xf8e2a6ceUL, 0x274c1f27UL, 0xb0d2a8e9UL, 0xf4816f8aUL, 0xb31cbbdeUL, 0xe3d6c308UL, 0xd28cc77bUL, 0x8e5f5c9aUL, 0x6ff22f39UL, 0xf4c75f11UL, 0xf1447930UL, 0x3cd94d2aUL, 0x10b7ad68UL, 0xa2b4e99UL, 0x1562870bUL, 0x20bd9f9aUL, 0xc2a991f0UL, 0x6be669bbUL, 0x1be96df2UL, 0x8dc0e5daUL, 0xd9f44203UL, 0xf555e2bdUL, 0xdea46871UL, 0xd6c218bbUL, 0x71eb82UL, 0x7728ee81UL},
    {0xbc85419UL, 0x28fa311eUL, 0x1962be14UL, 0xee335713UL, 0x953c6beUL, 0xb3519272UL, 0x7c585aeeUL, 0x74c7b1cbUL, 0xf029f669UL, 0x52de3725UL, 0x3e058cefUL, 0x53a6c844UL, 0x73d0d278UL, 0x1c0006c9UL, 0xf599dab4UL, 0x1c15556bUL, 0xaabe06c0UL, 0xa61037f8UL, 0xb694b7e8UL, 0x92ae69a4UL, 0x81535174UL, 0x908764e9UL, 0x2891abeUL, 0xd8230944UL, 0xf3d81b9bUL, 0x91a8ee8eUL, 0xdef84674UL, 0xe2936a25UL, 0xc611f6eUL, 0xa7e35161UL, 0x59e8923cUL, 0x1b6fdaccUL, 0xbece9314UL, 0x70ecbb47UL, 0x3f090e19UL, 0x773b345fUL, 0x80bb6234UL, 0x941b991bUL, 0xf34457a7UL, 0x352caf28UL, 0xa6edfab5UL, 0x3da348e2UL, 0xcad3cb47UL, 0x93a93ff5UL, 0x806425d3UL, 0x94155efaUL, 0x4741be8dUL, 0x3a001daeUL},
    {0x7f3cf1c6UL, 0x6f3384a0UL, 0xc18b892bUL, 0xc2db561fUL, 0xd0835d7dUL, 0xac75721fUL, 0x1735a07cUL, 0x4e11f3c0UL, 0x1731e6c1UL, 0x66246892UL, 0x5dd3193cUL, 0x25f69b37UL, 0x212f84f0UL, 0xeb6c6fcbUL, 0xf807ec4cUL, 0x48ba1b16UL, 0x379b0d80UL, 0x79c18d3eUL, 0x776cc7a9UL, 0x59b9864dUL, 0x445d539fUL, 0x1f211a1cUL, 0x9b1260d4UL, 0x2512b96dUL, 0x80cbf2e2UL, 0x33ea85cbUL, 0xe2a6d0bfUL, 0x93da882fUL, 0x71911628UL, 0x357d013fUL, 0x428412f0UL, 0xa3acbc88UL, 0x6e76adf2UL, 0xbe2a7833UL, 0xa2390a24UL, 0x92a652c7UL, 0x73cd7455UL, 0x11506ae7UL, 0x517cf940UL, 0x7758ce68UL, 0xa85d7112UL, 0x883718d4UL, 0x66b9c96eUL, 0xe0b039beUL, 0xb041bbbfUL, 0xf05f4d06UL, 0x518c2051UL, 0x6f6de270UL},
    {0xb9f9eda5UL, 0xd7c119f1UL, 0xf31d788cUL, 0xf377d949UL, 0xe7627e0bUL, 0xea978e80UL, 0x95d3c6feUL, 0xfcd260b5UL, 0x7bc8874bUL, 0xc094e6cUL, 0x4c591edUL, 0x4b3a493bUL, 0xa2930920UL, 0xa312d43dUL, 0x8566a5c8UL, 0x7de31102UL, 0xbe3e1f84UL, 0x41e68097UL, 0xaf098eb2UL, 0x2080f11dUL, 0xdcee23eeUL, 0x63bdf180UL, 0xc0ba23b1UL, 0x69d5bf1fUL, 0x96a0afc8UL, 0xe898b792UL, 0x7cb7b362UL, 0x4b44c902UL, 0x43335422UL, 0x3132df35UL, 0x96c0f6f0UL, 0x3d399b68UL, 0x6c54c4eeUL, 0x3f11057eUL, 0x6506314bUL, 0x90d78932UL, 0xf4e18387UL, 0xf36dd4e3UL, 0xc0ea2b95UL, 0x361fdc8fUL, 0x2b8db607UL, 0x5aa6fbf1UL, 0x8dc3cf14UL, 0x229ca0adUL, 0x4cdc6b94UL, 0xdc940290UL, 0xf7afc9ecUL, 0x52247a5bUL},
};

static signed char f0(short a0, unsigned char a1, unsigned long a2);
static unsigned char f1(short a0, unsigned short a1, short a2);
static unsigned short f2(unsigned short a0, short a1, unsigned long a2);
static short f3(unsigned short a0, unsigned char a1, long a2);
static signed char f4(unsigned char a0, unsigned long a1, long a2);
static short f5(unsigned char a0, signed char a1, short a2);
static long f6(signed char a0, unsigned short a1, long a2);
static unsigned char f7(short a0, long a1, unsigned short a2);
static signed char f8(unsigned short a0, unsigned short a1, unsigned short a2);
static long f9(signed char a0, signed char a1, signed char a2);

static signed char f0(short a0, unsigned char a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)1;
    unsigned char i1, i2, i3, i4;
    v0 = (unsigned long)(((unsigned long)((*p_u8)) ^ (unsigned long)(((unsigned char)(0x7fffffffUL) % ((unsigned char)(a0) | 1)))));
    if (((short)(a0) >= (unsigned long)(g_u16[1]))) {
        (*p_u16) = (unsigned short)(((unsigned char)(((unsigned char)(t_s32[(t_u8[(((unsigned short)(0) >> ((1) & 15))) & 3]) & 3]) & (unsigned char)(v0))) - (unsigned char)(((unsigned short)(g_s16[0]) + (unsigned short)(a2)))));
    }
    return (signed char)(((unsigned short)(4660) / ((unsigned short)(t_u8[(((unsigned short)((*p_u16)) < (long)(t_s16[((-(unsigned char)(2))) & 3]))) & 3]) | 1)));
}

static unsigned char f1(short a0, unsigned short a1, short a2)
{
    unsigned short v0 = (unsigned short)255;
    unsigned char i1, i2, i3, i4;
    if (a0 == 2) return a0;
    if (a1) {
        g_u8[1] = (unsigned char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a0) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(v0) - (unsigned long)(g_u16[0]))) >> 2) & 255)]);
    } else {
        a0 = (short)(((unsigned long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(t_s8[(((unsigned short)(a1) % ((unsigned short)(g_u8[1]) | 1))) & 3]) | (unsigned long)(0xffffffffUL))) >> 2) & 15) << 8) + (((unsigned short)(g_s16[3]) >> 2) & 255)]) >> ((t_u16[(g_s16[1]) & 3]) & 31)));
    }
    return (unsigned char)(g_u16[2]);
}

static unsigned short f2(unsigned short a0, short a1, unsigned long a2)
{
    unsigned short v0 = (unsigned short)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    g_s8[3] = (signed char)(((signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(a2) <= (unsigned long)(256))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((-(unsigned long)(v0))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(0x7fffffffUL) % ((unsigned char)(0x7fffffffUL) | 1))) >> 2) & 255)]) >> 2) & 255)]) & 3]) > (unsigned long)(0x10000UL))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((t_u16[(a1) & 3]) ? (a2) : (0xffffffffUL))) >> 2) & 15) << 8) + (((unsigned short)(((g_s32[3]) ? (g_u8[1]) : ((*p_u16)))) >> 2) & 255)]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)((*p_u32)) != (short)(g_u8[2]))) >> 2) & 255)])));
    v0 = (unsigned short)(((unsigned short)(((unsigned char)(a1) % ((unsigned char)(t_s16[(((unsigned long)(g_u16[1]) ^ (unsigned long)(a2))) & 3]) | 1))) << ((g_u16[0]) & 15)));
    return (unsigned short)(((unsigned short)(g_u8[3]) >> (((*p_u32)) & 15)));
}

static short f3(unsigned short a0, unsigned char a1, long a2)
{
    unsigned char v0 = (unsigned char)0;
    unsigned char i1, i2, i3, i4;
    if (((unsigned char)(t_u32[(((unsigned short)(v0) / ((unsigned short)(g_u8[2]) | 1))) & 3]) << ((0x8000U) & 7))) {
        a2 = (long)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_u16[2]) << ((g_u32[3]) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_s16[2]) / ((unsigned char)(g_u32[3]) | 1))) >> 2) & 255)]);
    }
    return (short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((!(unsigned short)(7))) >> 2) & 15) << 8) + (((unsigned short)(a0) >> 2) & 255)]);
}

static signed char f4(unsigned char a0, unsigned long a1, long a2)
{
    unsigned char v0 = (unsigned char)1;
    unsigned char i1, i2, i3, i4;
    if (a0 == 2) return v0;
    g_u8[3] = (unsigned char)(((unsigned short)(((unsigned short)(a0) / ((unsigned short)(a0) | 1))) - (unsigned short)(((unsigned char)(t_s16[(0) & 3]) % ((unsigned char)(t_u16[(((t_s8[(((long)((*p_u8)) >> ((g_s8[2]) & 31))) & 3]) ? (t_s16[(((unsigned short)(a2) ^ (unsigned short)(a1))) & 3]) : (a2))) & 3]) | 1)))));
    if (32767) {
        a2 = (long)(0);
    }
    return (signed char)(t_u32[(t_s8[(((unsigned long)(v0) + (unsigned long)(t_s8[(((unsigned short)(0) & (unsigned short)(a0))) & 3]))) & 3]) & 3]);
}

static short f5(unsigned char a0, signed char a1, short a2)
{
    long v0 = (long)0xffffU;
    unsigned char i1, i2, i3, i4;
    return (short)(((g_s16[2]) ? (2) : (t_u8[((*p_u32)) & 3])));
}

static long f6(signed char a0, unsigned short a1, long a2)
{
    short v0 = (short)256;
    unsigned char i1, i2, i3, i4;
    a2 = (long)(((((unsigned char)(t_s8[((-(unsigned char)(128))) & 3]))) ? (a2) : (((unsigned long)(0x10000UL) + (unsigned long)(g_s32[0])))));
    if (((unsigned short)((*p_u32)) / ((unsigned short)(a2) | 1))) {
        (*p_u8) = (unsigned char)(((unsigned short)(g_u8[2]) + (unsigned short)(((unsigned short)(a0) + (unsigned short)(32767)))));
    } else {
        t_u16[(t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a2) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(t_s8[(1) & 3]))) >> 2) & 255)]) & 3]) & 3] = (unsigned short)(((signed char)(((unsigned char)(g_s16[0]) % ((unsigned char)(g_u8[3]) | 1)))));
    }
    return (long)(((unsigned long)(g_u8[1])));
}

static unsigned char f7(short a0, long a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)3;
    unsigned char v1 = (unsigned char)32767;
    unsigned char v2 = (unsigned char)127;
    unsigned char i1, i2, i3, i4;
    v1 = (unsigned char)(((unsigned char)(f6(200, ((v1) && (v1)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s32[((-(unsigned long)(v2))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)(g_s8[1]) - (unsigned long)(g_s16[2]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(a0) - (unsigned char)(g_s16[2]))) >> 2) & 255)]) >> 2) & 255)])) + (unsigned char)(((unsigned char)(128) % ((unsigned char)(g_s16[3]) | 1)))));
    v0 = (unsigned short)(((long)(f6((-(unsigned long)(1)), ((long)(g_u32[2]) >> ((g_u8[0]) & 31)), 7)) >> ((((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(g_s16[2]) << ((3) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(4660) + (unsigned long)(0x7fffffffUL))) >> 2) & 255)]) & 31)));
    t_u16[(t_u16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(0x10000UL) >> 2) & 15) << 8) + (((unsigned short)(0x10000UL) >> 2) & 255)]) & 3]) & 3] = (unsigned short)(((long)(((signed char)(a2) >> ((g_u16[0]) & 7)))));
    return (unsigned char)(256);
}

static signed char f8(unsigned short a0, unsigned short a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)2;
    short v1 = (short)127;
    long v2 = (long)0;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        (void)f5(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(3) | (unsigned char)(a0))) >> 2) & 15) << 8) + (((unsigned short)(t_u8[((*p_u32)) & 3]) >> 2) & 255)], ((unsigned short)(t_u8[(((signed char)(4660) >> (((*p_u32)) & 7))) & 3]) ^ (unsigned short)(0x7fffffffUL)), ((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(v0) << ((t_s8[(((unsigned char)(a1))) & 3]) & 7))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a0) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(t_s8[(t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)((*p_u16)) >> 2) & 15) << 8) + (((unsigned short)(((t_s16[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned long)((*p_u32)) & (unsigned long)(3))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned char)(g_u32[2]) | (unsigned char)(t_s16[(t_s32[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(a1) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(t_s16[(((unsigned char)(0x12345UL))) & 3]) >> 2) & 15) << 8) + (((unsigned short)(((signed char)(t_u8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned char)(a0))) >> 2) & 15) << 8) + (((unsigned short)(t_s32[(((short)(t_u32[(((short)(t_s32[(((unsigned char)(g_s8[2]) - (unsigned char)(v1))) & 3]) > (long)(g_u16[1]))) & 3]) == (short)(t_s32[(v2) & 3]))) & 3]) >> 2) & 255)]) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((long)(g_s32[0]) <= (unsigned short)(g_s16[2]))) >> 2) & 15) << 8) + (((unsigned short)(((4660) || (t_s32[(((unsigned long)(t_u32[(((unsigned char)(v0) >> ((t_s8[(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((g_s32[3]) ? (t_s32[(g_u16[2]) & 3]) : (127))) >> 2) & 15) << 8) + (((unsigned short)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(0xdeadbeefUL) % ((unsigned short)(0x8000U) | 1))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned long)(0xdeadbeefUL) - (unsigned long)(v1))) >> 2) & 255)]) >> 2) & 255)]) & 3]) & 7))) & 3]) >= (short)(t_u32[(((signed char)(t_s8[(v1) & 3]) >> ((t_s16[(((unsigned long)(0x7fffffffUL) | (unsigned long)(g_s16[1]))) & 3]) & 7))) & 3]))) & 3]))) >> 2) & 255)]) >> 2) & 255)]) & 3]))) >> 2) & 255)]) >> 2) & 255)]) & 3]) & 3]))) >> 2) & 255)]) & 3]) ? (t_s32[(((signed char)(g_s16[3]) >= (unsigned long)(0x12345UL))) & 3]) : (a1))) >> 2) & 255)]) & 3]) & 3]))) >> 2) & 255)]) >> 2) & 255)]);
        p_u32 = &t_u32[(t_u8[(g_u32[3]) & 3]) & 3];
        t_u16[((*p_u8)) & 3] = (unsigned short)((*p_u16));
    }
    return (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((short)(0xdeadbeefUL) == (long)(t_s16[(t_u32[(((unsigned char)(a0))) & 3]) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((unsigned short)(g_s16[2]) * (unsigned short)(v2))) >> 2) & 255)]);
}

static long f9(signed char a0, signed char a1, signed char a2)
{
    short v0 = (short)5;
    unsigned char v1 = (unsigned char)2;
    unsigned short v2 = (unsigned short)127;
    unsigned char i1, i2, i3, i4;
    a1 = (signed char)(((const unsigned char *)0x00A000)[(unsigned short)((((unsigned short)(((unsigned short)(t_s16[(((unsigned char)(0x10000UL) | (unsigned char)(v1))) & 3]))) >> 2) & 15) << 8) + (((unsigned short)(((a1) ? (t_s16[(((unsigned char)(32767) | (unsigned char)(t_u16[(((unsigned char)(v1) / ((unsigned char)(g_s16[0]) | 1))) & 3]))) & 3]) : (t_u8[(127) & 3]))) >> 2) & 255)]);
    return (long)(0x8000U);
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
        fz_res[j * 10 + 0] = (unsigned long)f0((short)fz_in[j][0], (unsigned char)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 10 + 0] = fz_empreinte();
        fz_res[j * 10 + 1] = (unsigned long)f1((short)fz_in[j][3], (unsigned short)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 10 + 1] = fz_empreinte();
        fz_res[j * 10 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (short)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 10 + 2] = fz_empreinte();
        fz_res[j * 10 + 3] = (unsigned long)f3((unsigned short)fz_in[j][9], (unsigned char)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 10 + 3] = fz_empreinte();
        fz_res[j * 10 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (unsigned long)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 10 + 4] = fz_empreinte();
        fz_res[j * 10 + 5] = (unsigned long)f5((unsigned char)fz_in[j][15], (signed char)fz_in[j][16], (short)fz_in[j][17]);
        fz_emp[j * 10 + 5] = fz_empreinte();
        fz_res[j * 10 + 6] = (unsigned long)f6((signed char)fz_in[j][18], (unsigned short)fz_in[j][19], (long)fz_in[j][20]);
        fz_emp[j * 10 + 6] = fz_empreinte();
        fz_res[j * 10 + 7] = (unsigned long)f7((short)fz_in[j][21], (long)fz_in[j][22], (unsigned short)fz_in[j][23]);
        fz_emp[j * 10 + 7] = fz_empreinte();
        fz_res[j * 10 + 8] = (unsigned long)f8((unsigned short)fz_in[j][24], (unsigned short)fz_in[j][25], (unsigned short)fz_in[j][26]);
        fz_emp[j * 10 + 8] = fz_empreinte();
        fz_res[j * 10 + 9] = (unsigned long)f9((signed char)fz_in[j][27], (signed char)fz_in[j][28], (signed char)fz_in[j][29]);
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

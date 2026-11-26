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
    {0x1db0cUL, 0x1aeebUL, 0x8000e314UL, 0xd7b5UL, 0x1c7b0UL, 0xdaffUL, 0xa490UL, 0xe87aUL, 0x7fffcb53UL, 0x8000e81fUL, 0xdead7684UL, 0x1d15UL, 0x6e16UL, 0x1f465UL, 0xd2fbUL, 0x6f84UL, 0xa9caUL, 0x5363UL, 0xad9bUL, 0xc3b5UL, 0xecacUL, 0x27ddUL, 0x7fff2f08UL, 0xdead0e63UL},
    {0x19c73UL, 0x8b66UL, 0x268bUL, 0x389fUL, 0xbb89UL, 0x9eeaUL, 0x8000267eUL, 0x9258UL, 0x80005e91UL, 0x435eUL, 0x55aUL, 0x7259UL, 0x18b3dUL, 0x800011c4UL, 0x1119UL, 0xcf6bUL, 0xa8eaUL, 0x5f76UL, 0xfdc2UL, 0xdead8146UL, 0x1d2bcUL, 0xc256UL, 0x31f9UL, 0x46cbUL},
    {0xd6a6UL, 0x7ffff2e6UL, 0xc93bUL, 0x1addUL, 0xdeadc163UL, 0x966UL, 0x1ef20UL, 0x2d0aUL, 0x1fbb0UL, 0x80008a67UL, 0xffff5483UL, 0x1e8c2UL, 0x174f1UL, 0xea1cUL, 0x6ec3UL, 0x7ffff0c5UL, 0x63ddUL, 0x4e82UL, 0x8000a7b7UL, 0xdead7d6fUL, 0x3674UL, 0x2fd8UL, 0xdead6e8bUL, 0xc11aUL},
    {0xbb53UL, 0x9fe8UL, 0xb7d0UL, 0xafa9UL, 0xa207UL, 0xc001UL, 0x8000f998UL, 0x9973UL, 0x15d40UL, 0x2e0aUL, 0xdead9f37UL, 0x8000009fUL, 0xffff48cbUL, 0x795eUL, 0x5271UL, 0x30c5UL, 0x33c5UL, 0xa856UL, 0xd23eUL, 0xdead383eUL, 0x6bdfUL, 0x3160UL, 0xa807UL, 0x6e95UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xd857436aUL, 0xbf1447c9UL, 0x4e832b1dUL, 0xd81cbffbUL, 0x63e9e8e8UL, 0x7321760cUL, 0x561accbbUL, 0x96b79738UL, 0x36857ec9UL, 0xd7660e1eUL, 0xe060e2dbUL, 0xf3650d4aUL, 0x32707318UL, 0x644951a3UL, 0x61db39e0UL, 0x10e73b8aUL, 0xd17a54e3UL, 0xc4b83382UL, 0x80f676fdUL, 0xb29ea231UL, 0xa963c767UL, 0x2769bdd4UL, 0x8e561457UL, 0xb5c322f4UL, 0xbe701649UL, 0x2ad09e90UL, 0x4cfdfdadUL, 0x2660fe82UL, 0xc4cefb48UL, 0x35b82653UL, 0x37101bfeUL, 0x6ff0275cUL, 0xa89303f0UL, 0xec3759eaUL, 0x740875f8UL, 0x89df7ebaUL, 0x7013f049UL, 0x22b35877UL, 0x280a16a6UL, 0xb713a505UL, 0xc011881cUL, 0x965f27eeUL, 0xef916b0bUL, 0x319c474fUL, 0xb2217757UL, 0xa2b9f649UL, 0xd9c347b2UL, 0x55c35474UL},
    {0x89c1a92cUL, 0x3790ec47UL, 0xc3722e28UL, 0xf28ad2deUL, 0x865b1355UL, 0x46e84646UL, 0x48579247UL, 0x9c771b68UL, 0x808ca5edUL, 0x1444ef60UL, 0x3fcfba4aUL, 0x1dfd9f27UL, 0x276d9c5cUL, 0x4ed2d40bUL, 0x86f6bf4cUL, 0x6492e3d4UL, 0x7932b97bUL, 0x65e86624UL, 0xf8aa80ceUL, 0x64f7b097UL, 0xcd7a9fd6UL, 0x72cc202bUL, 0xee307c4cUL, 0x7abf7133UL, 0x7d925823UL, 0xc6a2be30UL, 0x67f79523UL, 0xa4ebf42UL, 0xbc1d0f5eUL, 0x99d47c08UL, 0xd47ed103UL, 0x557c169aUL, 0x1c439786UL, 0xdf9a99d8UL, 0x9ab84935UL, 0xe6766f46UL, 0x7d544baUL, 0x167f6481UL, 0xdcde2c72UL, 0x64da7208UL, 0x49a7d81aUL, 0xa96390a1UL, 0x2eb5c6bUL, 0x636627adUL, 0xe9af6b45UL, 0x74736236UL, 0xcfe83c0dUL, 0xdc2bed5dUL},
    {0x759b96bUL, 0x77f8854dUL, 0x6a165eb8UL, 0x2adaea29UL, 0xe6aaa897UL, 0xf5fee045UL, 0xa6585ad0UL, 0xb6b78b0fUL, 0x4283cc7fUL, 0xfc3d346eUL, 0xbb6c17c6UL, 0xc383a0d6UL, 0x746ce48fUL, 0xef1f685cUL, 0xd2a76fdaUL, 0xaa396ca5UL, 0xf43da8abUL, 0x7f9e324cUL, 0xd7b71c5dUL, 0x75eb5b54UL, 0x876ed43bUL, 0x8bd5caf3UL, 0x63675fa4UL, 0x35e81812UL, 0xc4aef71bUL, 0x1c91ccc5UL, 0x62ae215eUL, 0x6da5159dUL, 0x689c413UL, 0x311e38c9UL, 0x8e0e7212UL, 0x2d6b87d4UL, 0x55982082UL, 0xcde29549UL, 0xabf83dc3UL, 0x5474f96UL, 0x324c9e13UL, 0x27772bb3UL, 0x62a2a552UL, 0x1bf5966UL, 0xfc757462UL, 0x2d082f20UL, 0x1164fbf0UL, 0xe017a1eUL, 0x2e883d5UL, 0x4f04f9d5UL, 0xede297b4UL, 0xfef1f81eUL},
    {0x73de9102UL, 0xa086aa48UL, 0x775dde4dUL, 0x58a33604UL, 0x7bc4c57cUL, 0x90d94e8fUL, 0xde5e8d99UL, 0xc5a6b5efUL, 0x632e6a47UL, 0x83b9836eUL, 0x5a9c7317UL, 0x55bb72feUL, 0x976c2455UL, 0x5125221fUL, 0xd50ae34cUL, 0x38720f45UL, 0x58b63b94UL, 0x3f56d1ebUL, 0x82f2fba1UL, 0xd3e44014UL, 0xea2e86bfUL, 0x51aebc90UL, 0x438c4436UL, 0x1332b2afUL, 0x7e8a1e2cUL, 0xea55ae8dUL, 0xa60e1f18UL, 0xe510a62aUL, 0xaa34c154UL, 0xac43b8c2UL, 0x4ae06c3UL, 0x1df82c01UL, 0x7d55ed83UL, 0x6464cd36UL, 0x3b1efea3UL, 0x439f5792UL, 0x2673e95UL, 0xea922f31UL, 0xf2015804UL, 0x80678712UL, 0xdd1d3cb7UL, 0xe43464a6UL, 0xb67c9d7dUL, 0x60b5be11UL, 0x97c23ed7UL, 0x44c81d6dUL, 0x193f1400UL, 0x132f213dUL},
};

static signed char f0(short a0, unsigned long a1, unsigned short a2);
static unsigned long f1(unsigned long a0, unsigned char a1, short a2);
static unsigned char f2(unsigned long a0, short a1, short a2);
static signed char f3(short a0, unsigned char a1, long a2);
static unsigned short f4(short a0, signed char a1, unsigned char a2);
static unsigned char f6(unsigned short a0, signed char a1, unsigned char a2);

static signed char f0(short a0, unsigned long a1, unsigned short a2)
{
    short v0 = (short)7;
    unsigned char i1, i2, i3, i4;
    if (32767) {
        t_s16[0 & 3] = (short)(1 && (a2));
    } else {
        if (a1) {
        } else {
        }
    }
    for (i1 = 0; i1 < 4; i1++) {
        t_s32[((long)((*p_u16)) >> ((a2) & 31)) & 3] = (long)((unsigned short)(v0) >> 0);
    }
    if ((unsigned char)((*p_u16)) ^ 00) {
        v0 = (short)0;
        if (g_u16[2]) {
        } else {
        }
    } else {
    }
    return 00;
}

static unsigned long f1(unsigned long a0, unsigned char a1, short a2)
{
    unsigned long v0 = 01;
    signed char v1 = (signed char)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    g_s16[2] = (short)(f0(((long)(v1) >= (short)(v0)), t_s32[0 & 3], 1));
    for (i1 = 0; i1 < 1; i1++) {
        (*p_u16) = (unsigned short)(0);
    }
    return 00;
}

static unsigned char f2(unsigned long a0, short a1, short a2)
{
    unsigned char v0 = (unsigned char)0x12345UL;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = 00;
    v0 = (unsigned char)((unsigned char)((t_s16[(f1((*p_u32), g_s8[1], 127)) & 3]) & 15) | 1);
    return (unsigned char)0;
}

static signed char f3(short a0, unsigned char a1, long a2)
{
    short v0 = (short)128;
    signed char v1 = 03;
    unsigned long v2 = 0127;
    short v3 = (short)256;
    unsigned char i1, i2, i3, i4;
    v0 = (short)(f2(255, a0, 0));
    return 01;
}

static unsigned short f4(short a0, signed char a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)0xffffU;
    unsigned long v1 = 1128;
    unsigned short v2 = 05;
    unsigned char i1, i2, i3, i4;
    if (((unsigned short)((unsigned long)(g_s8[0]) & (unsigned long)(4660)) / ((unsigned short)(((unsigned char)(t_s32[((unsigned short)(v2) ^ (unsigned short)(g_s8[2])) & 3]) ^ (unsigned char)((*p_u16)))) | 1))) {
    } else {
        if (t_u32[0 & 3], 0x12345UL, 0x12345UL) {
            a2 = (unsigned char)(f0(0, g_u8[1], (!(unsigned long)(0x10000UL))));
        } else {
        }
    }
    if (255) {
        (*p_u16) = (unsigned short)(t_u8[0 & 3]);
    } else {
    }
    return 00;
}

static unsigned char f6(unsigned short a0, signed char a1, unsigned char a2)
{
    short v0 = (short)0xffffffffUL;
    unsigned char v1 = (unsigned char)0x7fffffffUL;
    signed char v2 = (signed char)3;
    unsigned char i1, i2, i3, i4;
    if (g_u32[3]) {
    } else {
        for (i2 = 0; i2 < 5; i2++) {
        }
    }
    p_u8 = &t_u8[(t_u16[(f4(t_s8[(f3(v0, v1, (*p_u16))) & 3], 0xffffU, g_s32[3])) & 3]) & 3];
    for (i1 = 0; i1 < 2; i1++) {
    }
    return 00;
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
        fz_res[j * 8 + 0] = (unsigned long)f0((short)fz_in[j][0], (unsigned long)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (unsigned char)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (short)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (unsigned char)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((short)fz_in[j][12], (signed char)fz_in[j][13], (unsigned char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (signed char)fz_in[j][19], (unsigned char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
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

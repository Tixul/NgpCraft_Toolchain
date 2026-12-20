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
    {0xffffd0a6UL, 0xb5abUL, 0x6ef2UL, 0x8000dc6aUL, 0x1cf4UL, 0xd8adUL, 0xf228UL, 0xe708UL, 0xa3ccUL, 0xcd6aUL, 0x8dbcUL, 0x1ed8bUL, 0x5ea8UL, 0xe162UL, 0x7fff3089UL, 0x7fff9786UL, 0x638eUL, 0x95e7UL, 0x1b88eUL, 0x5991UL, 0x931aUL, 0x1f238UL, 0x800021d0UL, 0x7fffeae5UL},
    {0x746bUL, 0x4e16UL, 0xdeadb251UL, 0x3d6UL, 0x8000ca00UL, 0xffffd215UL, 0xdc91UL, 0x8000deedUL, 0x1c1d1UL, 0xc933UL, 0x76e4UL, 0x7a6cUL, 0x69a2UL, 0xdead28f0UL, 0xd4dcUL, 0xe361UL, 0x1b12UL, 0xdeadaf87UL, 0xdead6f31UL, 0xdead1174UL, 0x2d9dUL, 0x7923UL, 0xa76UL, 0x8000ef3cUL},
    {0xffff4000UL, 0x7fff6088UL, 0x4dabUL, 0x1b3dUL, 0x13a4UL, 0xec59UL, 0x2814UL, 0x80007f66UL, 0x3e59UL, 0x8000149aUL, 0xbed6UL, 0x18984UL, 0xc23dUL, 0xf885UL, 0xdead3955UL, 0x902cUL, 0xbbeaUL, 0xe6adUL, 0x992aUL, 0x7fff48edUL, 0x80a5UL, 0xd762UL, 0x55f6UL, 0x16c1eUL},
    {0xdeaddd92UL, 0xd4d8UL, 0x561eUL, 0x81ecUL, 0x352bUL, 0x8635UL, 0xfa4dUL, 0xb06aUL, 0xa21dUL, 0x1bbaaUL, 0x120a4UL, 0x19927UL, 0x16768UL, 0x3948UL, 0x14ddbUL, 0xb8b5UL, 0xa028UL, 0x90d3UL, 0x47d1UL, 0x1c372UL, 0x697eUL, 0x5613UL, 0x1f9fUL, 0x9f4dUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x5133a90aUL, 0x6290e61aUL, 0x8dc3dd37UL, 0xa5137e81UL, 0x4a7df712UL, 0x384365d8UL, 0xdd926e05UL, 0x79b36bdaUL, 0xb8b0dc48UL, 0xde9d8e39UL, 0xa1f736e2UL, 0xfd07c44UL, 0xdccc452UL, 0xc2afd9b6UL, 0xcaf1a40eUL, 0x44624aa1UL, 0xef44fd56UL, 0x7e39256cUL, 0x6abefa96UL, 0x14b5a925UL, 0x53e04617UL, 0x8ee08259UL, 0xadaba505UL, 0x3ebd9c5UL, 0xca67961dUL, 0x89cd3c66UL, 0x2ea8d4d1UL, 0x268d7a95UL, 0x992e0539UL, 0x9d21d719UL, 0x265709f6UL, 0x3e8df26UL, 0x90a0694UL, 0x807a2700UL, 0x4e16c29bUL, 0x525a0123UL, 0xdab2a355UL, 0xdc24d359UL, 0x1d352e27UL, 0x444de665UL, 0x1ecd09c2UL, 0x84dd4678UL, 0xf7104e63UL, 0x91626493UL, 0x9cbba778UL, 0x9ffbe17aUL, 0xe9895258UL, 0xb951e1b7UL},
    {0xd2c32db0UL, 0x371d4522UL, 0xbd9fe6afUL, 0x965110bUL, 0xd261301cUL, 0x1cab2c8dUL, 0xa3dc73c3UL, 0x48cd5be6UL, 0x69e0f0c7UL, 0x589f48e1UL, 0x42b89ce4UL, 0xa77eacecUL, 0x45e2b449UL, 0x6c842bbeUL, 0xdfe04aa4UL, 0x8c01f497UL, 0xb0d1b3aaUL, 0x65fe29daUL, 0x7bbf06cfUL, 0xa61e1d67UL, 0xa4190b9eUL, 0x7ead0d5aUL, 0xb2a8d9edUL, 0xc5a26d4fUL, 0x66db27ebUL, 0x9781c0ffUL, 0xebddd01bUL, 0xa5a83085UL, 0x9b35b205UL, 0x248f8bdfUL, 0xb755252bUL, 0xd16f2b5eUL, 0x2e4f9102UL, 0x29da5f73UL, 0x8c27a366UL, 0xf7b68dd5UL, 0xf756f378UL, 0xd1fc3f43UL, 0x4bea4280UL, 0x61478666UL, 0x3b7c3cf1UL, 0x4cdc3cffUL, 0x4466953fUL, 0x4e9317d7UL, 0x3ebdfd24UL, 0x7062148UL, 0xd11d7800UL, 0xbbaaf222UL},
    {0xc23b81ecUL, 0xf2d17cdUL, 0x6f17411bUL, 0x3b1b82adUL, 0x1d818ffdUL, 0x4e20905UL, 0xf7e9f6f5UL, 0x23a6772dUL, 0xdfdc67abUL, 0x69d4c5b4UL, 0x72cb2e63UL, 0xdc96f8ecUL, 0x5f06ebc1UL, 0x158f0990UL, 0xc4b28e6cUL, 0x4ef403b0UL, 0xe364da4fUL, 0xd3521d5dUL, 0x96ab5370UL, 0xce7e50b6UL, 0x90515187UL, 0x91b98bcdUL, 0x43dad7e5UL, 0x2d6adeacUL, 0xea2e382dUL, 0xc8c3e787UL, 0x3168cb0dUL, 0x9c26861UL, 0x482d899dUL, 0x52f82c6UL, 0xa78e18c1UL, 0x216d1f33UL, 0xa6c71b0eUL, 0x5b58b14bUL, 0x516d4982UL, 0xce160a5bUL, 0x1e1ff805UL, 0xfc972ca6UL, 0x24951376UL, 0xe193828bUL, 0xc2c185bdUL, 0x19ce8062UL, 0x3b9c2ff3UL, 0x3811a28cUL, 0x8245cf44UL, 0xa6831a9bUL, 0xf76e4c22UL, 0xad05c9dfUL},
    {0x78df58f2UL, 0x179c40f9UL, 0xfd098ff6UL, 0xbf7d6e1dUL, 0xefae2bbaUL, 0x1834bc42UL, 0x9a134bbaUL, 0xb71bec76UL, 0xf07f8809UL, 0x98f5b316UL, 0xbf61fbUL, 0x69aa885fUL, 0x10a9cb54UL, 0x5d04476cUL, 0xd8fce523UL, 0x266f4351UL, 0xb3600a73UL, 0x7676a069UL, 0x3aeaac43UL, 0x7520449UL, 0xb8044b5bUL, 0x797a91bfUL, 0x739d0928UL, 0x60a8e010UL, 0x694245b8UL, 0xc801aa68UL, 0x747ca9b2UL, 0xb54b90efUL, 0xc93659c1UL, 0xf5d9d999UL, 0x583b8728UL, 0xf2df7cf2UL, 0xc16e9fd7UL, 0x47b7c95UL, 0x59ee50daUL, 0x19ddb72dUL, 0xe14f815cUL, 0x7f03a17aUL, 0x8b5caf51UL, 0xfcc262d2UL, 0x139c9634UL, 0xad617fc4UL, 0xfc4ba83fUL, 0xc9dde500UL, 0x53d24660UL, 0xfbde18a9UL, 0x763b1812UL, 0xf78766e3UL},
};

static short f0(unsigned short a0, unsigned char a1, short a2);
static long f1(unsigned long a0, unsigned short a1, short a2);
static short f2(unsigned short a0, unsigned char a1, signed char a2);
static unsigned short f3(unsigned char a0, short a1, unsigned char a2);
static unsigned char f5(long a0, unsigned long a1, unsigned char a2);
static long f7(signed char a0, unsigned short a1, unsigned char a2);

static short f0(unsigned short a0, unsigned char a1, short a2)
{
    short v0 = 01;
    unsigned char v1 = (unsigned char)0x8000U;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
    }
    return 00;
}

static long f1(unsigned long a0, unsigned short a1, short a2)
{
    unsigned short v0 = 00;
    unsigned short v1 = 0127;
    long v2 = (long)0xffffU;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static short f2(unsigned short a0, unsigned char a1, signed char a2)
{
    long v0 = 0127;
    unsigned char v1 = 04660;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned short f3(unsigned char a0, short a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)0x7fffffffUL;
    unsigned long v1 = 00;
    signed char v2 = 04660;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
    }
    return (unsigned short)0;
}

static unsigned char f5(long a0, unsigned long a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)0x10000UL;
    short v1 = 0256;
    unsigned char v2 = (unsigned char)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    if (1) {
        if (a2) {
        } else {
        }
    } else {
    }
    return 00;
}

static long f7(signed char a0, unsigned short a1, unsigned char a2)
{
    short v0 = (short)0xffffU;
    short v1 = 04660;
    unsigned char v2 = (unsigned char)0x80000000UL;
    unsigned short v3 = (unsigned short)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    p_u8 = &t_u8[((unsigned short)(t_u32[(((unsigned short)(*p_u16) ^ (unsigned short)0)) & 3]) * (unsigned short)(t_s32[(t_s8[0 & 3]) & 3])) & 3];
    t_s8[((unsigned short)(t_u32[0 & 3]) - (unsigned short)(a0)) & 3] = (signed char)((unsigned char)((unsigned char)((t_u32[(v0) & 3]) ? (t_s8[((unsigned short)(v2) == (unsigned long)(0xffffffffUL)) & 3]) : (v1)) * (unsigned char)(*p_u8)) / ((unsigned char)((short)(g_s32[2]) >> ((t_s32[0 & 3]) & 15)) | 1));
    if ((t_s32[((g_s8[0]) && 0) & 3]) & 15) {
        if (t_u8[((!(unsigned char)0)) & 3]) {
        } else {
            g_u8[2] = (unsigned char)(f5(0, ((((unsigned short)0 - (unsigned short)0)) && 0), ((t_u8[0 & 3]) & 31)));
        }
        if (g_u16[2]) {
            v0 = (short)((unsigned char)((unsigned short)(v2) >> 0) >> (((unsigned char)(t_s8[0 & 3]) >= (unsigned char)(v1)) & 7));
        } else {
        }
    } else {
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (unsigned char)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (unsigned short)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (unsigned char)fz_in[j][7], (signed char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned char)fz_in[j][9], (short)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((long)fz_in[j][15], (unsigned long)fz_in[j][16], (unsigned char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((signed char)fz_in[j][21], (unsigned short)fz_in[j][22], (unsigned char)fz_in[j][23]);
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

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
    {0x5cdfUL, 0xf87aUL, 0xb2ddUL, 0x8000c48bUL, 0x902bUL, 0x198eUL, 0x8c13UL, 0xaa8fUL, 0xc97dUL, 0x4db7UL, 0x7fffcd8eUL, 0x8beaUL, 0xb1b2UL, 0xabecUL, 0xe262UL, 0xd1a1UL, 0xf11bUL, 0x6ceUL, 0x13cfbUL, 0xffff4006UL, 0x7fffa321UL, 0x1730UL, 0xe876UL, 0xe4c3UL},
    {0x4db1UL, 0x4422UL, 0x776UL, 0x407aUL, 0x65a5UL, 0xb668UL, 0x62a9UL, 0xd6ecUL, 0x4fd2UL, 0xdb63UL, 0xffff131eUL, 0x1ea2aUL, 0x2dfaUL, 0x89a5UL, 0x73faUL, 0xfac0UL, 0xa994UL, 0x8590UL, 0x4aa0UL, 0xa3f2UL, 0x7fcbUL, 0xa021UL, 0xd796UL, 0xb00fUL},
    {0x84f1UL, 0xdeaddb3fUL, 0x673UL, 0x98d4UL, 0x8443UL, 0x84d4UL, 0xbdUL, 0x18c7UL, 0x7fffbde5UL, 0x2f68UL, 0x5787UL, 0xffff853cUL, 0xdeadb8e0UL, 0xdeadc988UL, 0xcd77UL, 0x83b3UL, 0x9e8aUL, 0x76e9UL, 0x5f0eUL, 0x87d4UL, 0x6e14UL, 0xdead3556UL, 0x384dUL, 0x13e39UL},
    {0xdead8c2dUL, 0x74e5UL, 0x5eebUL, 0x3d3dUL, 0x83deUL, 0x11ef5UL, 0x7fffe4a0UL, 0x49ebUL, 0x8000f11aUL, 0xdeadf81bUL, 0xdcc7UL, 0x8dd4UL, 0x30d3UL, 0x1839UL, 0xc854UL, 0x6e90UL, 0x9d1dUL, 0x5cb3UL, 0xd2d7UL, 0x5c4dUL, 0x606cUL, 0x408bUL, 0x715UL, 0x177fUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xb612c217UL, 0x459ed748UL, 0xbec8d0a8UL, 0x6274c45dUL, 0x14b82c56UL, 0xbd7cccfaUL, 0x1dc2e4deUL, 0x3ddc3052UL, 0xc23a3197UL, 0x76c2df44UL, 0x4de281d7UL, 0xde86cf6eUL, 0xa99b9fc8UL, 0xeb32aebUL, 0x83f51ab6UL, 0x39e804a0UL, 0x6e4effecUL, 0xe64e9fbaUL, 0xdcbbf3adUL, 0x7d690d7cUL, 0xfd912617UL, 0x9c031be1UL, 0xac20804UL, 0x1b7d3546UL, 0xc8c52659UL, 0x57639666UL, 0xcd3288ecUL, 0x412aa348UL, 0x4165072eUL, 0xbfd3f218UL, 0xe34680c4UL, 0xc8e63f96UL, 0xb2302f36UL, 0x797a09fdUL, 0x12d0bd23UL, 0xe69e7160UL, 0x969d8deaUL, 0x28ceea2cUL, 0x992a189UL, 0xee4578b6UL, 0x8ed8af0UL, 0x12cc092eUL, 0xe9c88927UL, 0x38f9c501UL, 0x76dd64a9UL, 0x8334ed6bUL, 0xc1002e41UL, 0xaf070b1cUL},
    {0x6867b458UL, 0x3c288946UL, 0x21d38fbUL, 0x1680b26dUL, 0x24904c2aUL, 0x8fc0e550UL, 0x8c12efa6UL, 0xded9955fUL, 0xbe53b6dbUL, 0x4b9a6cbUL, 0x6cbfacd5UL, 0x108437c0UL, 0xc8030d37UL, 0x823fd0e0UL, 0x57e5ff91UL, 0x844b5cdfUL, 0xbc16f1c2UL, 0x9e098a09UL, 0x8eb80f4dUL, 0x7d558131UL, 0x14470c30UL, 0x9dfca550UL, 0x67b706c2UL, 0x340829a3UL, 0x9005bb6eUL, 0xce6c5687UL, 0xd931afbfUL, 0x10729c0eUL, 0xce4e3901UL, 0xb01bee3eUL, 0xb2581842UL, 0xe14613c3UL, 0x68f93013UL, 0x5cc5a982UL, 0x3401a006UL, 0xb4d4280fUL, 0xd2adef99UL, 0xb866a455UL, 0xcd1fbb61UL, 0x5228f3f6UL, 0x2d02f8d1UL, 0x64ad9b78UL, 0xe9a236c6UL, 0x28f3dad5UL, 0xf7a59c5aUL, 0x4e6a54c9UL, 0xa12387ecUL, 0x8e4ef43dUL},
    {0xb445a2e7UL, 0x812cfbc6UL, 0xa2306a35UL, 0x25e11db1UL, 0x15677aeeUL, 0xb59997bdUL, 0xe256f76aUL, 0x8d809593UL, 0x7f55cffUL, 0x42cafd3cUL, 0x848f7d9cUL, 0xd88742e8UL, 0x6f90a33eUL, 0xdfbe3475UL, 0xcc3a4d8UL, 0x8d1d0b43UL, 0x8f48a1a7UL, 0x70118681UL, 0xd3d59d65UL, 0x8233924cUL, 0xd5592512UL, 0x92acd11aUL, 0xf1424d61UL, 0x74919852UL, 0x808c117bUL, 0x4529e89cUL, 0x5e45ed5aUL, 0x3f04591eUL, 0x3222ecf7UL, 0x1f7bfdbeUL, 0xf7edc8a7UL, 0x34a6920UL, 0x61f14199UL, 0x8584d345UL, 0x4b926e73UL, 0x4844b23UL, 0x15458ee3UL, 0x1b90b912UL, 0x33f87cfdUL, 0xbbab5eb6UL, 0x25f6e998UL, 0x7e4aaca9UL, 0x3cac95bcUL, 0x52856809UL, 0xb02e4480UL, 0x7c8ca56dUL, 0x77487b76UL, 0x5ab5c190UL},
    {0x724fd648UL, 0xcd5a1ac6UL, 0x960a7d2cUL, 0xebd1b4d8UL, 0xd5fc63b8UL, 0xeba0c960UL, 0x3223e8c4UL, 0xcdd6611bUL, 0x271499f7UL, 0xb8731f07UL, 0xa35c9712UL, 0xc09297d3UL, 0xa72750UL, 0x6f1c4e3UL, 0x6f8eb240UL, 0xa911733aUL, 0x4a40c006UL, 0x3febc8ddUL, 0xa68762adUL, 0xe56e1e07UL, 0x4d0f6b9dUL, 0x517f2876UL, 0x736e74e9UL, 0xa362fccfUL, 0xea23974dUL, 0x4a9e03d0UL, 0x82b32479UL, 0xb1670d55UL, 0xc18a042bUL, 0x241553e9UL, 0xb344bf99UL, 0x6427d3bcUL, 0x4e667067UL, 0x9371391cUL, 0x1b0df9a6UL, 0x161a5b7bUL, 0x4241c5f5UL, 0xa0c59296UL, 0x61d97adcUL, 0x69e5bf07UL, 0x992d7d78UL, 0xb38d29bbUL, 0xc021eaeaUL, 0xd09ab2b2UL, 0x1622fc50UL, 0xa7daf767UL, 0xa2bd04d5UL, 0x711a85aUL},
};

static signed char f0(short a0, long a1, unsigned short a2);
static unsigned char f1(unsigned long a0, signed char a1, unsigned short a2);
static long f2(signed char a0, short a1, short a2);

static signed char f0(short a0, long a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)0x10000UL;
    short v1 = (short)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if ((signed char)(3) == 00) {
    } else {
        g_s16[0] = (short)((unsigned short)g_s16[0] & (unsigned short)(a0));
    }
    return 00;
}

static unsigned char f1(unsigned long a0, signed char a1, unsigned short a2)
{
    long v0 = (long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 5; i1++) {
        if (00 ^ 01) {
            g_s16[0] = (short)1;
        } else {
        }
    }
    return 00;
}

static long f2(signed char a0, short a1, short a2)
{
    unsigned char v1 = (unsigned char)0x8000U;
    unsigned char i1, i2, i3, i4;
    (void)f0(((signed char)(t_u16[(f0(t_u32[0 & 3], t_u8[0 & 3], 0x8000U)) & 3]) >> ((f1(g_s16[2], g_u32[0], 255)) & 7)), 0, 0);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((short)fz_in[j][0], (long)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (signed char)fz_in[j][4], (unsigned short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (short)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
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

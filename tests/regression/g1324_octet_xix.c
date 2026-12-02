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
    {0x6ac3UL, 0x8727UL, 0xd109UL, 0x97bbUL, 0x69aUL, 0x2064UL, 0x9cf6UL, 0xe2a5UL, 0xbad4UL, 0xdead328dUL, 0x84efUL, 0x13be3UL, 0xe6deUL, 0xe176UL, 0xc3d5UL, 0xf179UL, 0xdc7fUL, 0x1f71bUL, 0x1596UL, 0x18d85UL, 0xffffb3afUL, 0xb868UL, 0x51ecUL, 0xdeadea08UL},
    {0xf43bUL, 0x5b3fUL, 0x8000d52dUL, 0x6776UL, 0x4b4cUL, 0x7fff3badUL, 0x97cdUL, 0x781eUL, 0x18f88UL, 0x830eUL, 0xdeaddd28UL, 0xde09UL, 0x8eb0UL, 0x146dUL, 0xe4d3UL, 0x5798UL, 0xffff0655UL, 0xdeadbf63UL, 0x221bUL, 0xa960UL, 0xc557UL, 0x39e2UL, 0x6c44UL, 0xdeade075UL},
    {0x12d85UL, 0x1c2a7UL, 0x283fUL, 0x41ecUL, 0x8d1UL, 0xd8e2UL, 0x1ba2aUL, 0xbd81UL, 0x8000d6b7UL, 0xdead9ffbUL, 0xffff87ebUL, 0xb1baUL, 0x62c5UL, 0xa253UL, 0x55c9UL, 0x1d218UL, 0xa81dUL, 0x7fff622cUL, 0x17e2UL, 0x57e2UL, 0xffff3a1bUL, 0x9d00UL, 0x8145UL, 0x10f3fUL},
    {0xc849UL, 0x64b1UL, 0x1e68dUL, 0x776eUL, 0xb25bUL, 0xebafUL, 0x82baUL, 0xdead7397UL, 0xdeadcf03UL, 0xc73bUL, 0xdd23UL, 0x7fffac70UL, 0xb4ffUL, 0xec18UL, 0xffff5f81UL, 0x42bbUL, 0x1288UL, 0xbe8fUL, 0x9d3eUL, 0x650aUL, 0x7fff4910UL, 0xdc06UL, 0xde90UL, 0x9b92UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x7f77e226UL, 0xd40608e4UL, 0x34e47a54UL, 0x955accffUL, 0x4c17b94bUL, 0xe80aafe6UL, 0xefff6715UL, 0xfed9985aUL, 0x5e10e2a3UL, 0x423995c4UL, 0xd971a0bfUL, 0xc951f4b9UL, 0xdfc17125UL, 0xb5c026f3UL, 0x390ced07UL, 0x3053b3f4UL, 0xde061d44UL, 0x25584bbUL, 0xdc72d234UL, 0xc300ab82UL, 0x5c18ef63UL, 0xb1210d75UL, 0xde738613UL, 0x1016f56dUL, 0x3c47fd9UL, 0xce52979bUL, 0x618528baUL, 0x1a81b28bUL, 0xc9d9677cUL, 0x7123f9dcUL, 0x371315fUL, 0xc48ad16fUL, 0x164be4c1UL, 0xd8c4c4b6UL, 0x7fc8177eUL, 0xfb0ea09dUL, 0x8feda204UL, 0x51fee38fUL, 0xc0da7f95UL, 0x1f666e8fUL, 0x74bc18c8UL, 0xaf2a820dUL, 0x4b05c405UL, 0x176328edUL, 0xa055694cUL, 0x169f4590UL, 0xbadb1bb6UL, 0xc3d7b434UL},
    {0xd086166fUL, 0x1596ea05UL, 0xec00d61dUL, 0xb4f2f60bUL, 0x4e72020UL, 0x9cde95aUL, 0xc769244aUL, 0xe9f98cUL, 0x6abb9b1fUL, 0x34bb6c8eUL, 0x8e0799c6UL, 0x6848c9afUL, 0x11120c42UL, 0x44d6ef33UL, 0x470d83fdUL, 0x3ba5af5UL, 0x18992983UL, 0xa63de7b4UL, 0x6f33eb7dUL, 0xeeba960eUL, 0xb60b23d6UL, 0x259a2a61UL, 0x502131a6UL, 0x6143e0e3UL, 0x9d06c111UL, 0x184f6126UL, 0x465f3da8UL, 0x813d3096UL, 0xb80a9258UL, 0x835acba2UL, 0xa04e1e50UL, 0x59675977UL, 0xd64f4488UL, 0x2a48149fUL, 0x22e236c8UL, 0xf14f4078UL, 0x9b09f677UL, 0xb45e551fUL, 0x1cc4cb87UL, 0xb27bca3UL, 0x12d5b1baUL, 0x595eb9ceUL, 0x1613bf2aUL, 0xcecc7ebbUL, 0xc8980ea3UL, 0x48ecd321UL, 0x95a2f3e8UL, 0x6db98592UL},
    {0xac1e084aUL, 0xdb0b2622UL, 0x84559074UL, 0xc5471256UL, 0x49be4ad5UL, 0xb5c30044UL, 0x41550ed8UL, 0xf567007aUL, 0xded03d3fUL, 0x3d8d7223UL, 0x11b760baUL, 0x971c0c2bUL, 0xc92980bfUL, 0xc168082eUL, 0x9389ab86UL, 0xbcf19821UL, 0xc3c88f99UL, 0x1bacdd19UL, 0xa7d47f15UL, 0x1e4dc556UL, 0x2c825bbfUL, 0x470fb386UL, 0xc177fd03UL, 0xcb28f70dUL, 0xcfebf2e3UL, 0x336d9fa2UL, 0x217f6d60UL, 0xd84deedfUL, 0xa3fc396cUL, 0x1553f74aUL, 0xa9012fb8UL, 0xcbe36087UL, 0xa393df2cUL, 0x4b78399UL, 0x1146a12bUL, 0x235ad05dUL, 0xb38e734bUL, 0x10a05575UL, 0x973c9eebUL, 0x512fba4UL, 0xe1c8529fUL, 0x6aa29d98UL, 0xfb7d5dbeUL, 0x1fe31c9UL, 0x2abb8bdbUL, 0xa183dfcaUL, 0x182c62f5UL, 0x12f4a64dUL},
    {0x4e49ca05UL, 0xcdcf6820UL, 0xedcee1e6UL, 0x18b00889UL, 0x9ef5642fUL, 0x688e442cUL, 0xed88f8e3UL, 0x35d6b3a4UL, 0xbad94101UL, 0xdafd8d79UL, 0x5f43b0abUL, 0x753ee20eUL, 0xe4ca46c4UL, 0x8ded9060UL, 0xc93c9508UL, 0xfbe27570UL, 0xbce92490UL, 0x9788f2dfUL, 0xe83a0980UL, 0x6d66da6UL, 0xd318185bUL, 0x77a00cffUL, 0x6627484bUL, 0xb35b3af3UL, 0xd461b46bUL, 0x41b1f7d6UL, 0x41dabbbUL, 0xce8e53a4UL, 0x8ef0bcc5UL, 0x5f31d975UL, 0x2bf0b6f3UL, 0x7ceec803UL, 0xd9128189UL, 0x2ebb28caUL, 0xef88e768UL, 0xf17f433fUL, 0x5eccf1b6UL, 0xfe682c59UL, 0x3fa80351UL, 0x33a46000UL, 0x60893831UL, 0xa7570ff0UL, 0xfed1de61UL, 0x72feda5fUL, 0xf42e2a35UL, 0xa777e0bfUL, 0xe24b61b4UL, 0x58f3a946UL},
};

static short f0(short a0, short a1, unsigned short a2);
static signed char f1(short a0, short a1, signed char a2);
static unsigned long f2(signed char a0, short a1, long a2);
static signed char f3(unsigned long a0, signed char a1, short a2);
static signed char f5(short a0, unsigned long a1, unsigned short a2);

static short f0(short a0, short a1, unsigned short a2)
{
    unsigned short v0 = 0127;
    signed char v1 = 0127;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
    }
    return 00;
}

static signed char f1(short a0, short a1, signed char a2)
{
    long v0 = 01;
    signed char v1 = 07;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned long f2(signed char a0, short a1, long a2)
{
    signed char v0 = 05;
    unsigned short v1 = 04660;
    unsigned long v2 = (unsigned long)0x7fffffffUL;
    unsigned long v3 = (unsigned long)0x12345UL;
    unsigned char i1, i2, i3, i4;
    return 10;
}

static signed char f3(unsigned long a0, signed char a1, short a2)
{
    signed char v0 = (signed char)0x8000U;
    unsigned short v1 = (unsigned short)0x12345UL;
    unsigned char v2 = (unsigned char)0x8000U;
    short v3 = 0255;
    unsigned char i1, i2, i3, i4;
    (void)f2(((unsigned char)(v1) * (unsigned char)0), ((signed char)(1)), 0);
    return 00;
}

static signed char f5(short a0, unsigned long a1, unsigned short a2)
{
    short v0 = (short)0x80000000UL;
    unsigned char v1 = 07;
    unsigned long v2 = 00;
    unsigned char i1, i2, i3, i4;
    t_s32[(a0) & 3] = (long)((unsigned long)t_s32[((unsigned long)(a0)) & 3] & (unsigned long)(~(unsigned short)(f3(128, g_u32[3], (*p_u32)))));
    g_s8[3] = (signed char)((unsigned char)g_s8[3] | (unsigned char)(t_u8[((t_u32[(a0) & 3]) ? (g_u16[2]) : (a1)) & 3]));
    a2 = (unsigned short)((unsigned short)((short)(v1)) | (unsigned short)(((unsigned char)(g_u8[2]) * 00)));
    (*p_u16) = (unsigned short)(f2(t_s16[0 & 3], (((unsigned char)(t_s16[((unsigned char)(0) >> ((a2) & 7)) & 3]) ^ (unsigned char)(2)) & 15), ((unsigned long)(1) - (unsigned long)(g_u8[0]))));
    g_s8[0] = (signed char)((unsigned long)((unsigned short)(a2) / ((unsigned short)(*p_u32) | 1)) - (unsigned long)((long)(v1) >> ((t_s32[((long)(t_u16[0 & 3]) >> ((t_s32[((unsigned long)0 - (unsigned long)(g_u8[0])) & 3]) & 31)) & 3]) & 31)));
    for (i1 = 0; i1 < 5; i1++) {
        for (i2 = 0; i2 < 3; i2++) {
        }
        v0 = (short)(00 / ((unsigned char)((unsigned short)(v2) + (unsigned short)(a2)) | 1));
    }
    return (signed char)((00 - (unsigned short)((unsigned long)(v1) > (long)(4660))));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((short)fz_in[j][0], (short)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((short)fz_in[j][3], (short)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (short)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (signed char)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((short)fz_in[j][15], (unsigned long)fz_in[j][16], (unsigned short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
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

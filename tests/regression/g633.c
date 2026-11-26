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
    {0xf4c4UL, 0xac59UL, 0x1bd73UL, 0x255bUL, 0xddabUL, 0x8959UL, 0x7c01UL, 0x87c1UL, 0x5098UL, 0x3da2UL, 0xb9f6UL, 0x80008a3aUL, 0xd6c3UL, 0x11e0eUL, 0xf1b1UL, 0x9189UL, 0x9197UL, 0x714dUL, 0x14e20UL, 0x9ea4UL, 0xa943UL, 0xdead0081UL, 0xdead5d08UL, 0xf47eUL},
    {0x3095UL, 0xffffaec2UL, 0x80006f43UL, 0x30b8UL, 0x193aaUL, 0x9b2cUL, 0x9e4aUL, 0xb00UL, 0x2249UL, 0xfffffd65UL, 0x7a99UL, 0xdd89UL, 0x3bb4UL, 0xeb9eUL, 0xcedbUL, 0x66c0UL, 0xdaf5UL, 0x10937UL, 0x830aUL, 0x6606UL, 0x127dUL, 0x2645UL, 0x6d49UL, 0x1df3fUL},
    {0xd224UL, 0x6d21UL, 0x831dUL, 0xbb34UL, 0xffff733aUL, 0x38f0UL, 0xf614UL, 0xdead5fa0UL, 0x3191UL, 0xb7dfUL, 0xb2cdUL, 0xb376UL, 0x270bUL, 0x405fUL, 0xb3dcUL, 0x23caUL, 0x93d6UL, 0xba00UL, 0x452bUL, 0xcba0UL, 0xffff3cd5UL, 0xd62UL, 0xb13eUL, 0x30faUL},
    {0x17c98UL, 0xdeaaUL, 0x1fcf2UL, 0x6cf3UL, 0x1a1cUL, 0x3c3eUL, 0x15bdUL, 0x7fff3b78UL, 0x7ffff8c9UL, 0x8beaUL, 0x1b0acUL, 0x4b2fUL, 0x99ebUL, 0x67dbUL, 0xfd3dUL, 0xb4ccUL, 0x7bbfUL, 0x3937UL, 0x2d74UL, 0xe069UL, 0x12ff4UL, 0x2232UL, 0x800063a7UL, 0x8912UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x79606ef0UL, 0xa10bec98UL, 0x47afa5f4UL, 0xa82eab82UL, 0x697636d4UL, 0x6736317bUL, 0x14bb68ccUL, 0xfc410911UL, 0x3e39dc5dUL, 0xb4122a37UL, 0x9da89600UL, 0x2a01595eUL, 0x166e0521UL, 0x99571b78UL, 0xcb6e0649UL, 0x18a38fe5UL, 0x584685adUL, 0x32ee185UL, 0x174d054aUL, 0xd4bf7402UL, 0x3f1e2bd4UL, 0xe73b7fa4UL, 0x85c7700cUL, 0xd4bedd8dUL, 0xcac56e24UL, 0x889ba678UL, 0xd534f77dUL, 0x8d041624UL, 0x13a820bUL, 0x75a2c3d5UL, 0x60a0abc1UL, 0xd41aebefUL, 0x46041d9cUL, 0x7b368a36UL, 0xfff30b59UL, 0x2d95bb0fUL, 0x7d32b537UL, 0xcf7dbd52UL, 0x2ae86a43UL, 0x83563849UL, 0xb8f58dcUL, 0x3c8e31dUL, 0xc9892a2aUL, 0x93676358UL, 0x5ff929c9UL, 0x7496d45aUL, 0xdf20c2eUL, 0x3c98b95aUL},
    {0x7ede0b89UL, 0x64ce0ddbUL, 0x5ebf1112UL, 0xed9fbe29UL, 0xaf8b9cb4UL, 0x5ce8fc32UL, 0xca98cedbUL, 0x453a2e1dUL, 0xba664cdbUL, 0x53e67a1UL, 0x23fb7cb0UL, 0xe46c6aefUL, 0xd3596455UL, 0x6f7f27d5UL, 0x5d4b803aUL, 0x2b75bf64UL, 0x2370919aUL, 0x619edb5dUL, 0x61ac02eaUL, 0xa6b41e12UL, 0x611c729aUL, 0x10b8d4deUL, 0xadb153dbUL, 0xf7a1343fUL, 0x2cc8027UL, 0xb1b704a4UL, 0x1f0bd30bUL, 0x4b49bUL, 0x266b1186UL, 0xacaae171UL, 0x596c217cUL, 0x5d946fdcUL, 0x98342c48UL, 0x128df1bbUL, 0x919765d5UL, 0xe71bc3a4UL, 0x6c9492a7UL, 0x4e26aa01UL, 0x6741083UL, 0x328b8449UL, 0x8f12c203UL, 0x77e349d2UL, 0x96fc8a9cUL, 0xc9e7acffUL, 0x62fa7108UL, 0xc8ec76ccUL, 0x6d4d49eUL, 0xd655c79UL},
    {0x26fb8e3fUL, 0x4d69e34dUL, 0xc95edba4UL, 0xf5b4565UL, 0x7a41e56UL, 0xbf9356b7UL, 0xe781c479UL, 0x7c8c6c96UL, 0xe5f9062fUL, 0xc28083eaUL, 0x62ce0848UL, 0x1bb5c3e7UL, 0xf2d8f253UL, 0x33b39c56UL, 0xd12be955UL, 0x3764c51cUL, 0x1fbec307UL, 0x9a02625fUL, 0x57c1d2e0UL, 0x1e4b724cUL, 0x4d94cf5aUL, 0xe68a1274UL, 0x61564678UL, 0x71a9f465UL, 0x86b315b7UL, 0xe0496b6aUL, 0xbca213daUL, 0xc87b45acUL, 0x7556dfa7UL, 0x61c2177bUL, 0xed8ce25cUL, 0x9ae6d211UL, 0x1bf7d138UL, 0x26dbe5fUL, 0xb0e3ec24UL, 0x34947134UL, 0xd98b8770UL, 0x942d583fUL, 0x4da207d7UL, 0x79e66157UL, 0x1b4abbb2UL, 0x4e43e982UL, 0x764acd05UL, 0x8742ad90UL, 0x9c350ca6UL, 0x5f369766UL, 0xb737417eUL, 0xb7ab19daUL},
    {0xafd84574UL, 0x63b95bc3UL, 0xc0152f41UL, 0x3da30f71UL, 0xdcfc3b47UL, 0x6f48d4b5UL, 0xa7ae3f39UL, 0x388459dcUL, 0xba235652UL, 0xb54b7332UL, 0x8ae2734bUL, 0x3013b5d1UL, 0x6b9ac207UL, 0xabe0ccecUL, 0xf1d9a486UL, 0xe4c118adUL, 0xdf571b79UL, 0x645ed3aUL, 0xb08a3439UL, 0xc425b803UL, 0xfb3c1097UL, 0xed8fdbf5UL, 0xfe6c29f4UL, 0xd8ea4fe4UL, 0x9dc32427UL, 0x7f7d1fc8UL, 0x925ce9fdUL, 0xd93f248eUL, 0xdc047349UL, 0x9ff4e680UL, 0xaade3ecaUL, 0xacc4f2f9UL, 0xee1e0da1UL, 0x93f6efcfUL, 0xc1be1846UL, 0xc0e111b9UL, 0xe7f2b0e6UL, 0x50593a14UL, 0x23530f0dUL, 0xd9e64a8UL, 0x9cbb61b0UL, 0x71f96d6bUL, 0xb86b1639UL, 0xbc8cecafUL, 0x7e0dd614UL, 0x50eda411UL, 0xb99960a6UL, 0x6f94c2b9UL},
};

static short f2(unsigned char a0, long a1, short a2);

static short f2(unsigned char a0, long a1, short a2)
{
    unsigned short v1 = (unsigned short)0x8000U;
    long v2 = (long)0x10000UL;
    unsigned short v3 = (unsigned short)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        if (g_s8[2]) {
            t_u32[(0) & 3] = (unsigned long)((unsigned char)(255) * (unsigned char)(0xffffU));
        } else {
        }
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
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (long)fz_in[j][7], (short)fz_in[j][8]);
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

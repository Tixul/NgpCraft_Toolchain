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
    {0xffffc1cbUL, 0x1000UL, 0x80bbUL, 0xd5faUL, 0x6971UL, 0x800042ceUL, 0x12d7dUL, 0x8c07UL, 0x7a52UL, 0x1365UL, 0x5b3cUL, 0xffffec19UL, 0x7facUL, 0xdead4b5cUL, 0xecc9UL, 0x39b8UL, 0xb37cUL, 0xffff5857UL, 0x7d97UL, 0x6f50UL, 0x18398UL, 0xf384UL, 0xdead566cUL, 0xac2UL},
    {0x2cccUL, 0x4114UL, 0x4a26UL, 0x9e22UL, 0xffff990fUL, 0x2be8UL, 0x1bbeUL, 0x1c0f1UL, 0xdead913cUL, 0x668dUL, 0x7fff8b7fUL, 0x10eUL, 0x1deecUL, 0xffff605bUL, 0x5a0aUL, 0x1252dUL, 0x4788UL, 0x7fff91c2UL, 0x1962UL, 0x85e9UL, 0xc03dUL, 0xffffcd72UL, 0x563bUL, 0xd6a0UL},
    {0x78a1UL, 0x3e77UL, 0x7849UL, 0xffffac42UL, 0xdead5205UL, 0x599cUL, 0xdfcUL, 0x800024a9UL, 0x1e6fUL, 0xe300UL, 0xc1b7UL, 0x77efUL, 0x7a74UL, 0x4dd4UL, 0x4d6aUL, 0xb848UL, 0x1323UL, 0x436fUL, 0xf064UL, 0xfcb8UL, 0x468dUL, 0x1ebdUL, 0x5ef7UL, 0x10f55UL},
    {0x15bd0UL, 0xbef3UL, 0xcb64UL, 0x1a18aUL, 0x555aUL, 0x5ab6UL, 0xebd4UL, 0x1153aUL, 0x1d44UL, 0x15012UL, 0x5749UL, 0x1dba3UL, 0x1845UL, 0x7fffd260UL, 0x7fffdc60UL, 0x7ef4UL, 0x268UL, 0x1f68fUL, 0x7fff996dUL, 0x7fff828cUL, 0xc213UL, 0x106e9UL, 0x2627UL, 0x6f4aUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xa879db9fUL, 0xcdc36509UL, 0x6e70bcceUL, 0xcc303a2bUL, 0xc7d9d6cdUL, 0xc37ed83fUL, 0x8e0ad41cUL, 0xb0115ba8UL, 0x3b4b43bUL, 0xe98e27eaUL, 0x439161a1UL, 0x54e33951UL, 0xc40f69fdUL, 0x79434f71UL, 0x4fbcbb68UL, 0x1a370e18UL, 0x3eedf37UL, 0xedee1707UL, 0x42b49c3aUL, 0x69f3a7d8UL, 0x1814740eUL, 0x3bcd5267UL, 0xea479147UL, 0xee3a6f65UL, 0x6b8ce64eUL, 0xf3aed1a3UL, 0x3858d030UL, 0xf1708a13UL, 0xbc21d7fcUL, 0x87b2520UL, 0xe0f575abUL, 0x2c9c1981UL, 0x2127f442UL, 0x3248c6bdUL, 0x804416f2UL, 0x602a09dUL, 0x8f2d1f9UL, 0xd1cfff1eUL, 0xac10fcabUL, 0x79a81474UL, 0xb3e3dd1bUL, 0x308f8bf4UL, 0xb49915d7UL, 0x4781d6ecUL, 0xa9c1fe61UL, 0x51188111UL, 0x2bf3cfe0UL, 0x3d15d381UL},
    {0x4222b29fUL, 0xf4f8cb9bUL, 0xef72877fUL, 0xa12c691eUL, 0x7f3883d7UL, 0xeb3f1c17UL, 0x934a5768UL, 0x188ccd63UL, 0xa94dd2d5UL, 0x12e475c2UL, 0x5db0d454UL, 0xc0f6f6d5UL, 0xaa3a804UL, 0x50dcfa6eUL, 0x4e2a1577UL, 0xf3ab085aUL, 0xfeb24c06UL, 0xaebd350cUL, 0xb1f2d929UL, 0xd269563fUL, 0x144cc86dUL, 0x45791b0eUL, 0xbdec6fc5UL, 0x5384effdUL, 0x84c70759UL, 0xb285b2aaUL, 0x107e10a2UL, 0xb7dd17f8UL, 0xf2e5383UL, 0x3f36a6a1UL, 0x66db4ac8UL, 0x4a867f8UL, 0x2182d894UL, 0x44b150dbUL, 0x4f2e5b68UL, 0xd86c6aadUL, 0xd3682dc4UL, 0x2dc4c39eUL, 0x26e72880UL, 0x64151415UL, 0xa5c64da6UL, 0xfe0acccbUL, 0x66f8fe80UL, 0xeccee99UL, 0xcc4b1fb9UL, 0xc7f41ed2UL, 0x9479f3a1UL, 0x3eb7a373UL},
    {0xb0cea147UL, 0x8ee193b3UL, 0x2a5fdb9eUL, 0xc0211930UL, 0xe5ad1e70UL, 0x3b070927UL, 0x30d7e4ddUL, 0x169dd106UL, 0x60f3c6edUL, 0x90c4bf86UL, 0xb5527142UL, 0x5d190e0fUL, 0xe0091c85UL, 0x8067d57dUL, 0xe012c144UL, 0xc2be3ce1UL, 0xd5782189UL, 0xb9f3fceeUL, 0xf83b1540UL, 0x800aade7UL, 0x35dd7541UL, 0x7fa3f511UL, 0x88acb16dUL, 0xf00259caUL, 0x7af3a30UL, 0xd4959d93UL, 0x4ff63c8bUL, 0x2439c25UL, 0xcf9b900bUL, 0x45a6abc5UL, 0xecc23ac6UL, 0x5605a17cUL, 0x7b33198dUL, 0x1b2645d6UL, 0x4df275f5UL, 0x1a45613aUL, 0xb8d2cf1bUL, 0x58ba6490UL, 0x3f69ec4eUL, 0xb6958079UL, 0x4d297bdcUL, 0xc132863dUL, 0xf6e9080dUL, 0x9998baaUL, 0xf3a8e2cfUL, 0x1961f7c1UL, 0x59b12ef8UL, 0xd83739e2UL},
    {0x62e1f141UL, 0x1329e91fUL, 0x9597cafdUL, 0x4694273cUL, 0x28fe4e6UL, 0xbd7fafb9UL, 0x94f4b02fUL, 0x7f96b73aUL, 0xc0e10519UL, 0xe362c15UL, 0x4ee3df14UL, 0xa378d955UL, 0x9947aa3cUL, 0x601686dfUL, 0x66b56868UL, 0xaf66866fUL, 0x6d04644aUL, 0x42a1d6c9UL, 0xad110e68UL, 0x63b834c9UL, 0x167aee81UL, 0x40b2ad13UL, 0x4e27041aUL, 0x8775b550UL, 0xacc91c90UL, 0xb0ea1a3bUL, 0x2f10d2dcUL, 0x222b72e1UL, 0x9372fcbfUL, 0x8d1168fbUL, 0xe5087148UL, 0x51112b6fUL, 0xb55dd478UL, 0x659c7f1dUL, 0xd7bc26adUL, 0x50cabf7bUL, 0xfee5c95eUL, 0x814cde53UL, 0x62ef74f6UL, 0xa4f25180UL, 0x1562dadfUL, 0x122df6d0UL, 0x1a96f13dUL, 0x6b794e2eUL, 0x62a9ba7dUL, 0x2cc1eff0UL, 0x17bd69ccUL, 0x3d5843ebUL},
};

static unsigned char f0(short a0, unsigned long a1, unsigned short a2);
static short f1(unsigned long a0, long a1, unsigned long a2);
static unsigned short f2(unsigned short a0, long a1, unsigned long a2);
static unsigned long f3(unsigned short a0, short a1, unsigned long a2);
static unsigned char f4(unsigned short a0, short a1, short a2);
static unsigned short f5(unsigned short a0, unsigned char a1, unsigned char a2);

static unsigned char f0(short a0, unsigned long a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)2;
    unsigned char i1, i2, i3, i4;
    (*p_u8) = (unsigned char)(g_u32[3]);
    if (((*p_u32)) ? 0 : 0) {
    } else {
        p_u16 = &t_u16[1 & 3];
    }
    (*p_u16) = (unsigned short)(a1);
    return (unsigned char)(0);
}

static short f1(unsigned long a0, long a1, unsigned long a2)
{
    long v0 = (long)0x10000UL;
    long v1 = (long)32767;
    unsigned char i1, i2, i3, i4;
    g_u8[2] = (unsigned char)(((a0) ? ((*p_u32)) : (t_s32[(~(unsigned char)(g_s8[3])) & 3])) ? ((unsigned char)((unsigned char)(v1) << ((t_s32[(0) & 3]) & 7)) % ((unsigned char)(t_s8[((signed char)(g_s8[0]) == (unsigned short)(a0)) & 3]) | 1)) : ((short)(g_u32[2]) >> ((((unsigned short)(0x8000U) << ((v1) & 15))) & 15)));
    t_s8[((unsigned short)((*p_u16)) - (unsigned short)(t_s16[((short)(255)) & 3])) & 3] = (signed char)((unsigned char)t_s8[((unsigned short)((*p_u16)) - (unsigned short)(t_s16[((short)(255)) & 3])) & 3] & (unsigned char)((t_u8[((unsigned short)(7) >> ((v1) & 15)) & 3]) && ((((*p_u16)) ? (t_u16[((unsigned long)(t_u16[(g_u32[0]) & 3]) & (unsigned long)(a0)) & 3]) : ((*p_u16))))));
    (void)f0(0, 1, 0);
    t_u16[0 & 3] = 01;
    return (short)((unsigned char)(((unsigned short)(v0) & (unsigned short)(g_u8[3])) ? (v1) : (a2)) * (unsigned char)0);
}

static unsigned short f2(unsigned short a0, long a1, unsigned long a2)
{
    unsigned short v0 = 0255;
    unsigned char i1, i2, i3, i4;
    if ((*p_u32)) {
    } else {
    }
    return (unsigned short)(0xffffU);
}

static unsigned long f3(unsigned short a0, short a1, unsigned long a2)
{
    long v0 = (long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    return (unsigned long)1;
}

static unsigned char f4(unsigned short a0, short a1, short a2)
{
    unsigned char v0 = (unsigned char)0xffffU;
    unsigned long v1 = (unsigned long)0x10000UL;
    unsigned long v2 = (unsigned long)0xffffU;
    short v3 = (short)7;
    unsigned char i1, i2, i3, i4;
    g_u32[0] = (unsigned long)(f3(0, 0, 0));
    if ((v1) & 31) {
    } else {
    }
    v0 = (unsigned char)((unsigned long)0 - (unsigned long)(f1(g_s16[3], 32767, 0xdeadbeefUL)));
    for (i1 = 0; i1 < 1; i1++) {
    }
    t_u16[0 & 3] &= 00;
    return (unsigned char)0;
}

static unsigned short f5(unsigned short a0, unsigned char a1, unsigned char a2)
{
    short v0 = (short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (t_s32[0 & 3]) {
        for (i2 = 0; i2 < 2; i2++) {
        }
        a2 = (unsigned char)((unsigned short)((f0(a0, g_u16[0], a1)) & 7) << 0);
    } else {
    }
    (void)f4(0, ((unsigned long)(7) + (unsigned long)((*p_u8))), 0);
    return (unsigned short)(t_s8[1 & 3]);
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
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (long)fz_in[j][4], (unsigned long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (long)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned short)fz_in[j][9], (short)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned short)fz_in[j][12], (short)fz_in[j][13], (short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned short)fz_in[j][15], (unsigned char)fz_in[j][16], (unsigned char)fz_in[j][17]);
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

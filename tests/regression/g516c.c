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
    {0xc4a9UL, 0xffff1fb4UL, 0xd3e4UL, 0xedacUL, 0x973bUL, 0x2e08UL, 0x7fff86eaUL, 0xa5d0UL, 0xfec0UL, 0xafe6UL, 0x8000e930UL, 0x2c24UL, 0x2474UL, 0x25ecUL, 0xeccUL, 0xffff829eUL, 0x19516UL, 0x14f7eUL, 0xc3b0UL, 0x1768UL, 0x6d7aUL, 0x2433UL, 0xf7d5UL, 0xdead5306UL},
    {0x1bb00UL, 0xffff00f5UL, 0x800021deUL, 0xffff46e0UL, 0x1fedaUL, 0xee09UL, 0x93caUL, 0xffff1ceaUL, 0x8b04UL, 0x7fff304bUL, 0x8b96UL, 0x7de1UL, 0xd46fUL, 0xd6bUL, 0x800081a3UL, 0x3240UL, 0x5126UL, 0xa242UL, 0x1ab75UL, 0x53f3UL, 0x15d3cUL, 0x2c29UL, 0x8424UL, 0x95e4UL},
    {0xcc16UL, 0x1f011UL, 0x2474UL, 0x8aefUL, 0x9328UL, 0x8903UL, 0x2664UL, 0x4edfUL, 0xba3cUL, 0x8000f9d6UL, 0xcec3UL, 0xb69eUL, 0xfbe1UL, 0xe480UL, 0x1b59bUL, 0x52bdUL, 0x32a5UL, 0x7b72UL, 0x75a5UL, 0x6867UL, 0x516UL, 0x7fff9f00UL, 0x8000470aUL, 0x80007588UL},
    {0xdead2683UL, 0x1d5eUL, 0x7fff70d1UL, 0x9460UL, 0xeeccUL, 0x9dccUL, 0x3acaUL, 0x8ff9UL, 0x4ae0UL, 0x695dUL, 0xd2d9UL, 0xffff9542UL, 0x2192UL, 0x3153UL, 0x6b36UL, 0x114b3UL, 0xe70eUL, 0x80000bc9UL, 0x80004a8eUL, 0xfUL, 0xfdd2UL, 0x12bfbUL, 0xbd77UL, 0xe0ceUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x10c64d13UL, 0x7564cbf3UL, 0x986ec61UL, 0x369ff904UL, 0xbc9e6cdbUL, 0xa992633cUL, 0xd2a00bb7UL, 0x7ae4d466UL, 0xc75a47cbUL, 0x78cfeea4UL, 0x3c413f0dUL, 0xc2307a9eUL, 0xa9b4c5e9UL, 0x1a7dd596UL, 0xf9e3ade0UL, 0xd907b71UL, 0x6e1828eaUL, 0x1d4e1d29UL, 0xf6f10c86UL, 0xfa122ccbUL, 0xf8a75afaUL, 0x4249a6c5UL, 0xb0c47309UL, 0xfe1615f9UL, 0xf50ea2b7UL, 0x5f454eb8UL, 0x4be527bUL, 0x6f4fcdb1UL, 0xbbd04b74UL, 0x98bb3b9eUL, 0x941a2290UL, 0x291b4c2bUL, 0x85b40b2bUL, 0xa5edf8bcUL, 0xf2e56d51UL, 0xf1312d73UL, 0xf594b5ddUL, 0x9c267903UL, 0x625c8562UL, 0xdf1453b0UL, 0x45761e41UL, 0x330f870dUL, 0x53e14bc5UL, 0xcd902cafUL, 0x93a8867aUL, 0xc50b2856UL, 0x69a43b59UL, 0xee43cb2eUL},
    {0x7c1401b0UL, 0x2d298694UL, 0xc2eebbe8UL, 0x2b075316UL, 0xf8eb746cUL, 0x53aa956bUL, 0xf63dc458UL, 0x75a4f227UL, 0x431005d0UL, 0xa1ac0d49UL, 0xa71bd60dUL, 0x964f1096UL, 0xd612bb7cUL, 0x5badbac5UL, 0xeea5947cUL, 0xee8ae696UL, 0xfb1b3eceUL, 0x8fc182a1UL, 0x38f2ae00UL, 0xc7088fe3UL, 0x60dcfc1cUL, 0xb7c8fba3UL, 0xae6b24bdUL, 0x3d948637UL, 0xb5e98ccbUL, 0xc5bcab09UL, 0x982b48e2UL, 0xa67fb1cUL, 0x3533f1b6UL, 0x44357c03UL, 0xe87245d0UL, 0xc93f3d96UL, 0x44ec8b5cUL, 0x2bcec185UL, 0x2f828dcaUL, 0x5ca03731UL, 0x263cdd65UL, 0x3b5a5fe6UL, 0x8b945dfaUL, 0x4c807d41UL, 0x674c479aUL, 0x823dcc88UL, 0x690dd4dcUL, 0x63d55cafUL, 0x4121875eUL, 0xba3cdcd8UL, 0xf22aa3c3UL, 0x4ba654afUL},
    {0x1b9a18f2UL, 0xf8a14c13UL, 0x6025c3d4UL, 0xb220e8c2UL, 0xa5e9e2f5UL, 0x5011a5dUL, 0x6982b814UL, 0x3877c1caUL, 0x51bf9c62UL, 0x3bd1ee81UL, 0xbd8ce58eUL, 0xb1d4958UL, 0x88e32a2fUL, 0xccae8770UL, 0xe86ec0e3UL, 0xa95bba5fUL, 0x45c4f1fcUL, 0xdf80192dUL, 0x146198a3UL, 0x331b61f4UL, 0x7c1b327eUL, 0x20ef87c2UL, 0xc9aa946fUL, 0x6b3cd01aUL, 0xe6387a63UL, 0xddf996dfUL, 0xa74ba9a4UL, 0xf8128dc8UL, 0xe4287709UL, 0x27f50f98UL, 0x16bd4489UL, 0xeaf65ff4UL, 0x6b260b7aUL, 0xa7db0b5fUL, 0x259dd658UL, 0x23f9d806UL, 0x59e3cf3dUL, 0x80c89db5UL, 0xfeeabf0eUL, 0xad1d706eUL, 0x3e03c198UL, 0xe48d6c4UL, 0xf8d679e9UL, 0x911b6826UL, 0x2cac8c36UL, 0xdb82a62UL, 0x36a3ac98UL, 0xe5ee3f37UL},
    {0x15022991UL, 0xdf6b2cd5UL, 0xdcb2b50fUL, 0x5f4325fcUL, 0x26034411UL, 0xeeedb522UL, 0x7dbc6fa3UL, 0xab750ff9UL, 0xb2adc8c2UL, 0xdb67859aUL, 0x3a78d9d0UL, 0xfd7e5bb8UL, 0xb983fbc7UL, 0x383fe503UL, 0xa4afb8f6UL, 0x2444b78dUL, 0xad1e8bd2UL, 0xdb3b0945UL, 0xb31dddceUL, 0x387c7c40UL, 0x788bcd1dUL, 0x9b48fb11UL, 0x49b25fceUL, 0xf047df28UL, 0x29fa2125UL, 0x8a9a1854UL, 0x4f81c84fUL, 0x81b44971UL, 0x6c9c2c50UL, 0x9fc80c63UL, 0x1efbf34aUL, 0xe2b910f8UL, 0x8084129fUL, 0xa8541e2eUL, 0xafc7e000UL, 0xd49e5715UL, 0xd4a74a01UL, 0x34ea598UL, 0x38de9f87UL, 0x65a8e8f5UL, 0xd8ccd50aUL, 0x793e2cb0UL, 0x92a53868UL, 0x477d1447UL, 0x7b7e4068UL, 0x3a064c2eUL, 0xb6e0daeaUL, 0x6cd92293UL},
};

static short f1(unsigned short a0, unsigned char a1, long a2);
static unsigned long f6(unsigned char a0, unsigned short a1, signed char a2);

static short f1(unsigned short a0, unsigned char a1, long a2)
{
    signed char v0 = (signed char)0xffffffffUL;
    unsigned char v2 = (unsigned char)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    if (t_u32[0 & 3]) {
        t_s32[0 & 3] = 00;
    } else {
    }
    return 00;
}

static unsigned long f6(unsigned char a0, unsigned short a1, signed char a2)
{
    unsigned long v0 = 00;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        for (i2 = 0; i2 < 1; i2++) {
            (*p_u8) = (unsigned char)((long)((unsigned long)((long)(g_s16[2]) >> ((t_s8[(t_s32[(a1) & 3]) & 3]) & 31)) + (unsigned long)((long)(v0) >> 0)) >> (((*p_u16) ? (a1) : (g_s8[0])) & 31));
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
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (unsigned char)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned char)fz_in[j][18], (unsigned short)fz_in[j][19], (signed char)fz_in[j][20]);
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

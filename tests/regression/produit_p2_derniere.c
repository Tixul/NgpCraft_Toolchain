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
    {0x19921UL, 0x830cUL, 0xa1bbUL, 0xad57UL, 0xffff1a5fUL, 0x23e4UL, 0x7fc2UL, 0x65fdUL, 0xc855UL, 0xbff3UL, 0xdead1879UL, 0x7c25UL, 0x13e04UL, 0xdead124cUL, 0xdead09caUL, 0xa898UL, 0x900cUL, 0x80001374UL, 0x3467UL, 0x4fa2UL, 0xf824UL, 0xeb73UL, 0x5e57UL, 0xf134UL},
    {0x2db4UL, 0xfc5dUL, 0x98afUL, 0xcec5UL, 0xdba0UL, 0x9080UL, 0x6edbUL, 0xdead7604UL, 0x91beUL, 0x1b5a6UL, 0xfffffb2aUL, 0xb3a1UL, 0xc3dcUL, 0xc910UL, 0xffffce95UL, 0xffff2d46UL, 0x49d8UL, 0x165a3UL, 0x7b33UL, 0x5cfcUL, 0xff88UL, 0xde48UL, 0x315UL, 0x1782UL},
    {0xdc9cUL, 0x43d9UL, 0xa40bUL, 0x80004462UL, 0xe983UL, 0x47a2UL, 0x136acUL, 0x3f62UL, 0xdeadb9f5UL, 0x5ccUL, 0xffff5fd0UL, 0xdead4fbaUL, 0x6a33UL, 0xb5ceUL, 0x1477fUL, 0xf799UL, 0xea49UL, 0x1163UL, 0xc844UL, 0x667fUL, 0x5e35UL, 0x44b0UL, 0x1104dUL, 0xa60aUL},
    {0x8000d199UL, 0xb133UL, 0x80004344UL, 0x161c7UL, 0x7fff131fUL, 0xffffc800UL, 0x20b7UL, 0x13007UL, 0xce57UL, 0x854eUL, 0xffffcdd5UL, 0x7fffd691UL, 0xdfebUL, 0x7fff52e4UL, 0x7fff31d1UL, 0x80008b31UL, 0xa36eUL, 0xab00UL, 0xccafUL, 0x82e8UL, 0xce15UL, 0x122d3UL, 0x4d46UL, 0x6c36UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xa574f522UL, 0x40fcdfb9UL, 0x52c14732UL, 0xe619f307UL, 0xefaec456UL, 0x8adc93a8UL, 0x9ff2daeaUL, 0xfd1c9887UL, 0xe188eb30UL, 0xe6f9418UL, 0x55c45bddUL, 0x869a03f0UL, 0xc7f38491UL, 0x509ca3f9UL, 0x7cad28b2UL, 0xf680c696UL, 0x8a433c8eUL, 0x468e3bf9UL, 0x8c95a9f5UL, 0x23fedd5fUL, 0x3288990eUL, 0xa6d7d33UL, 0xf64f1119UL, 0xc8358405UL, 0x7d302e3cUL, 0x925b492bUL, 0xc87085faUL, 0x7204f1cUL, 0x2c10a3a8UL, 0xc4821f18UL, 0x8e83e9cUL, 0x5b281677UL, 0xa9a4b244UL, 0x5dd5af62UL, 0x5ccb181bUL, 0x674e59e7UL, 0xd83877c5UL, 0xdff60123UL, 0xed8cd4cfUL, 0x3eaa9fa2UL, 0xef784585UL, 0x514daeeeUL, 0x2f62049cUL, 0x1afba6eeUL, 0x55e27525UL, 0x9c1259adUL, 0x39dd0c2UL, 0xd07ce7dfUL},
    {0x978d032eUL, 0x4b9edd94UL, 0x3ebbcb56UL, 0x426e27acUL, 0x2cc6114aUL, 0xcd9781c5UL, 0xd6d46316UL, 0xcdb705f8UL, 0x3bd217beUL, 0xdb6aee47UL, 0xb29713a7UL, 0x11cace20UL, 0xc1bb4914UL, 0x37959ce3UL, 0x1fcb5594UL, 0x136f3453UL, 0xa43c0ad4UL, 0xcb0c95a4UL, 0xb42f0e0UL, 0x8fa87e41UL, 0xaa90686aUL, 0x88d696bfUL, 0x5171c1e8UL, 0x309724caUL, 0xdee7a182UL, 0xc51a17ffUL, 0x68295a1eUL, 0xf7aedc0dUL, 0x169ab92UL, 0x898edaa8UL, 0xb25cec0dUL, 0x3df4fe50UL, 0xd5c13a1fUL, 0xfba3255dUL, 0xe187f2d7UL, 0x2d6751a9UL, 0xb3ed1131UL, 0xb0ab8047UL, 0x776e3b6eUL, 0x2b8b8576UL, 0xef484caaUL, 0xcc6aa59fUL, 0x4e458db7UL, 0xdcd43bacUL, 0x2e3c1ef0UL, 0x4238bad8UL, 0x5191a28aUL, 0x2530b5ccUL},
    {0x8af1e4aUL, 0xd5df093dUL, 0xa4bc5ae7UL, 0xf35c06bUL, 0xef1bdcccUL, 0x928cbc1bUL, 0xf2898073UL, 0x9d5cdfdbUL, 0xbf70bdd6UL, 0x2196732UL, 0xc518c0b7UL, 0x4a2718d5UL, 0xf855fa56UL, 0x896233c4UL, 0x597d2d60UL, 0x673dca14UL, 0x2ec78e64UL, 0x1a28fcd0UL, 0xa8a5fde1UL, 0x8611e0f2UL, 0xa606c6b2UL, 0x93af5d89UL, 0xb9c5349bUL, 0x87a3ae6dUL, 0xcf1018e2UL, 0x14f6f649UL, 0xa458167fUL, 0xaf8cc2b7UL, 0x862e2202UL, 0xaaf49cceUL, 0x83d343feUL, 0x7a98e9e3UL, 0x493f6f0UL, 0xc054c85fUL, 0x64aa070aUL, 0xc3a9b3b0UL, 0xbcef4babUL, 0xfa53e1afUL, 0x1c285696UL, 0x683089f3UL, 0xf585e803UL, 0x6cf11c7UL, 0xf292e59fUL, 0xec0326deUL, 0x6edd91dUL, 0x584c7304UL, 0xe5e05bdfUL, 0x78091106UL},
    {0x25206350UL, 0x49e56aaaUL, 0x827e8c3cUL, 0x5f8b53b3UL, 0xe0c2a00bUL, 0xc0261708UL, 0xa74008b5UL, 0x49fbedc8UL, 0xed5c681dUL, 0x3f33e237UL, 0x4367a5faUL, 0x27454c23UL, 0x4ecb2960UL, 0x138b113aUL, 0xeaa7b983UL, 0x92b3ea82UL, 0x73f452b8UL, 0x49d1ea8eUL, 0x93f5a7f2UL, 0x20545aebUL, 0xd26d2506UL, 0x8b6f6480UL, 0xb1c0bd6fUL, 0x238b0949UL, 0x308cc80fUL, 0xe7478225UL, 0xc682a69eUL, 0x8d056c30UL, 0x58a44792UL, 0x6f405785UL, 0x5b04e93cUL, 0x7414b9e2UL, 0xdd49bb38UL, 0x94f2fd51UL, 0x858a3c97UL, 0x4c2228aUL, 0xd78c594dUL, 0xd834204UL, 0x47332b44UL, 0x483a571UL, 0xbb74945aUL, 0x60623332UL, 0x6a9f0136UL, 0x31cc852eUL, 0x55d09275UL, 0x20ac71e8UL, 0x4b1be752UL, 0xe3bf750fUL},
};

static unsigned short f2(unsigned short a0, long a1, unsigned long a2);
static short f3(signed char a0, short a1, unsigned short a2);
static signed char f4(short a0, unsigned char a1, signed char a2);
static unsigned char f6(unsigned short a0, short a1, unsigned char a2);

static unsigned short f2(unsigned short a0, long a1, unsigned long a2)
{
    unsigned char i1, i2, i3, i4;
    return (unsigned short)(0);
}

static short f3(signed char a0, short a1, unsigned short a2)
{
    unsigned short v0 = 0256;
    unsigned char i1, i2, i3, i4;
    if ((unsigned long)0 - (unsigned long)0) {
    } else {
    }
    v0 = (unsigned short)(128);
    a1 = (short)((unsigned short)(g_s32[1]) << ((7) & 15));
    if ((signed char)(0xdeadbeefUL) >= 00) {
    } else {
        if ((unsigned short)((unsigned char)(v0) * (unsigned char)(a1)) / ((unsigned short)(t_s16[(0xffffU) & 3]) | 1)) {
            g_s16[2] = 00;
        } else {
        }
    }
    for (i1 = 0; i1 < 1; i1++) {
    }
    return 00;
}

static signed char f4(short a0, unsigned char a1, signed char a2)
{
    signed char v2 = (signed char)0xffffU;
    long v3 = 0256;
    unsigned char i1, i2, i3, i4;
    t_s16[(01 ^ (unsigned long)(a0)) & 3] = 00;
    v3 = (long)(f3(v2, 0xffffU, a0));
    return 00;
}

static unsigned char f6(unsigned short a0, short a1, unsigned char a2)
{
    unsigned long v2 = (unsigned long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    if (t_u32[0 & 3]) {
        (void)f2(0, 0, f4(t_s8[0 & 3], a0, t_s8[0 & 3]));
    } else {
    }
    return (unsigned char)0;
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
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (long)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (short)fz_in[j][10], (unsigned short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((short)fz_in[j][12], (unsigned char)fz_in[j][13], (signed char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (short)fz_in[j][19], (unsigned char)fz_in[j][20]);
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

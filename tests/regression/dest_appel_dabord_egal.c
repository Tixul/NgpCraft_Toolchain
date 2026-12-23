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
    {0xbdd3UL, 0xffe1UL, 0x80008dc3UL, 0x21c8UL, 0xc5b6UL, 0xeffbUL, 0x19cceUL, 0x6217UL, 0xb97eUL, 0x7d22UL, 0xdcd9UL, 0xc2dfUL, 0x6adcUL, 0xc9f5UL, 0x8dfUL, 0x69c6UL, 0x2518UL, 0x7550UL, 0x3258UL, 0x7fffbc02UL, 0xceddUL, 0x1c9fUL, 0x8000c012UL, 0x19b97UL},
    {0x3c7cUL, 0x8f79UL, 0x8da5UL, 0xafe5UL, 0x7fffa82bUL, 0xe707UL, 0x3a0dUL, 0x17f16UL, 0xdead4719UL, 0xd429UL, 0xd8d4UL, 0xffff732dUL, 0x28aaUL, 0xffff4809UL, 0x7fff920dUL, 0x513eUL, 0x9429UL, 0x8000250bUL, 0xe084UL, 0xa62cUL, 0xd59bUL, 0x2b4bUL, 0x7fffaf31UL, 0xac87UL},
    {0x2c77UL, 0x7fff36dcUL, 0xf524UL, 0x404bUL, 0x6f21UL, 0xffff00a1UL, 0x2baaUL, 0x72e5UL, 0xaa35UL, 0xd08aUL, 0x6934UL, 0x46ddUL, 0x16b0UL, 0x25d4UL, 0x60d4UL, 0x73b0UL, 0x4e82UL, 0xf8b0UL, 0x7fffcd99UL, 0x9440UL, 0x8764UL, 0xc26aUL, 0x3293UL, 0xffffa918UL},
    {0x7fff5bdfUL, 0x16d20UL, 0xffff78daUL, 0x7fff5ceeUL, 0x1753UL, 0x7538UL, 0xabe0UL, 0xb9e8UL, 0xb143UL, 0x9e4eUL, 0xdead7e17UL, 0xf8feUL, 0xc36UL, 0x9051UL, 0xdead8a1cUL, 0x1886aUL, 0xae80UL, 0xb933UL, 0x709aUL, 0xd991UL, 0xc3a5UL, 0xa240UL, 0xdead694eUL, 0x8000721eUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xbfe81f8aUL, 0x7cf917c3UL, 0xe35f2fd4UL, 0x30da4870UL, 0x7a0ede7eUL, 0x68c8d85aUL, 0x514415ddUL, 0xc0b8c2efUL, 0x7247fef1UL, 0x8282da2UL, 0xdc19d2c0UL, 0x2b86dbb9UL, 0xdad44d6fUL, 0xa04940c2UL, 0x25176f81UL, 0x9dcefac3UL, 0x29828b09UL, 0x6b02b613UL, 0x32ec1478UL, 0xe810824dUL, 0x94bf4eb9UL, 0x7fc13ebaUL, 0xe20b2a94UL, 0x1a9e9cefUL, 0x2d2583c4UL, 0xe49ed3fcUL, 0x805398efUL, 0xcdd67f14UL, 0x2c997968UL, 0x9f93e6caUL, 0xe0e7e691UL, 0x33cc6dc8UL, 0xdc19c91fUL, 0x4c8b0db0UL, 0xd863ebd0UL, 0xb3c6c9dcUL, 0x772b524UL, 0x1ef0579cUL, 0x8875942cUL, 0xc33ccd89UL, 0xa4a0d6c7UL, 0x80643feeUL, 0x1cd0a81aUL, 0xeb8a6b6aUL, 0xc194531aUL, 0x835eb39fUL, 0x1fb2bcdUL, 0xa3b7dc82UL},
    {0x9a8c9542UL, 0x708aaf2aUL, 0x62383806UL, 0xa2c5485UL, 0xbf02e732UL, 0x627c86f6UL, 0xaf88115cUL, 0x7f663474UL, 0xd884f64cUL, 0x69a5e6a3UL, 0x838e62e7UL, 0xbfd209d7UL, 0x39218257UL, 0xe45c858bUL, 0xc94840b1UL, 0xc59bef5bUL, 0x27c6b120UL, 0xac05ba6bUL, 0x447ba685UL, 0xedf57602UL, 0x8ca2d1f8UL, 0x354b30e5UL, 0xbca48ffaUL, 0xb3aa207bUL, 0xd1a78ca9UL, 0x44ab5dd5UL, 0xbfcf0937UL, 0x22aa913UL, 0x4658e1c4UL, 0x3f8d46deUL, 0xb7eca2efUL, 0x7fe87ed9UL, 0xb3b3a7e3UL, 0x8672eaacUL, 0xdee4d229UL, 0xba163101UL, 0x5593607aUL, 0xa1da18b1UL, 0x8116e767UL, 0x70e1d801UL, 0x306ba91dUL, 0x2f076f6fUL, 0xef8ef641UL, 0x64bdad82UL, 0x35f2bd93UL, 0x253c06cUL, 0x6bdb201cUL, 0x34fce0b2UL},
    {0xa795d730UL, 0xa2dc4ad8UL, 0xfb02bc3eUL, 0x2598da8dUL, 0xb837a85eUL, 0xdf906f41UL, 0xdc3f4d36UL, 0x2a51392dUL, 0x764de1b4UL, 0xc26138cfUL, 0x79a19117UL, 0x172a0495UL, 0xf3ca7eddUL, 0x7efddd2fUL, 0xfa15d15aUL, 0x530794dbUL, 0x6b6cbfd3UL, 0xbd5318bfUL, 0x1a29ba46UL, 0x6ead5baeUL, 0x323e6422UL, 0xff560775UL, 0xf563a028UL, 0x5cce449cUL, 0x1436b9bcUL, 0x4dd57cf6UL, 0x878ff80fUL, 0x4105921fUL, 0x1d962c23UL, 0x9101401UL, 0x8e37cd56UL, 0x90d11e3cUL, 0xa07f628bUL, 0xab9519bbUL, 0xe068c5daUL, 0x51b4c1a4UL, 0xa644aab4UL, 0x66dff6fUL, 0x6a08ae99UL, 0xa7d9b4ceUL, 0x9815ca15UL, 0x841b0ef9UL, 0xcbae39ddUL, 0x4c7ae68bUL, 0x96ee0a38UL, 0xdc9b8e8bUL, 0x18fa470fUL, 0x5d5d9de9UL},
    {0x41aaadc3UL, 0xbc4ac291UL, 0x70846adfUL, 0xc181f47cUL, 0xe07b8346UL, 0x84c90f8UL, 0x31c41cbeUL, 0xc15057f2UL, 0xd94fdac3UL, 0xc4ddac63UL, 0xb4cc71efUL, 0x9e5ef46aUL, 0x3c0d20daUL, 0x44782f6aUL, 0xf33c30b3UL, 0xcccd58a2UL, 0xa72434dcUL, 0x7196825fUL, 0xc37c5d90UL, 0xfc9f7adeUL, 0x2a819685UL, 0xe00fc989UL, 0xfe71a489UL, 0x1808f814UL, 0x73c11c66UL, 0x14761db8UL, 0xa1d9e579UL, 0xcbf76e59UL, 0x7a7acfe2UL, 0x964af8e2UL, 0x88c1e1adUL, 0xa8420f0bUL, 0x25a51896UL, 0x93157ddbUL, 0xc33ff28cUL, 0x87fe619bUL, 0xe9b77557UL, 0x4a1bf4eUL, 0xce3a14d7UL, 0x27f836acUL, 0xc4b5cb8bUL, 0xb7403d5eUL, 0xcce5d5f1UL, 0xd61ae403UL, 0x73ee5240UL, 0x36af734dUL, 0xff7aae13UL, 0x995d14b9UL},
};

static unsigned char f0(long a0, short a1, short a2);
static unsigned short f1(signed char a0, unsigned long a1, signed char a2);
static short f2(short a0, unsigned short a1, unsigned char a2);

static unsigned char f0(long a0, short a1, short a2)
{
    unsigned short v1 = (unsigned short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    p_u16 = &t_u16[0 & 3];
    return 00;
}

static unsigned short f1(signed char a0, unsigned long a1, signed char a2)
{
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        t_s16[0 & 3] = (short)((t_u16[(t_u32[(*p_u16) & 3]) & 3]) & 31);
    }
    for (i1 = 0; i1 < 5; i1++) {
        p_u16 = &t_u16[1 & 3];
    }
    return 00;
}

static short f2(short a0, unsigned short a1, unsigned char a2)
{
    unsigned short v0 = 0127;
    signed char v1 = 0255;
    unsigned long v2 = 07;
    unsigned char i1, i2, i3, i4;
    t_s16[((f0(t_s8[0 & 3], v1, t_u8[0 & 3])) ? 0 : 0) & 3] = (short)((a1) ? (f1(v0, 0x7fffffffUL, 3)) : (0));
    v0 -= (unsigned short)(f1(v2, t_s8[0 & 3], t_u16[0 & 3]));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (short)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (unsigned long)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((short)fz_in[j][6], (unsigned short)fz_in[j][7], (unsigned char)fz_in[j][8]);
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

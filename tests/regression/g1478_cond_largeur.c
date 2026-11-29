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
    {0x5f21UL, 0xdeadba35UL, 0x1c3bUL, 0x7b23UL, 0xdead63f9UL, 0x7fff285cUL, 0xe6fdUL, 0x2d96UL, 0x30c8UL, 0x171c9UL, 0x16ddbUL, 0xa4a7UL, 0x69dfUL, 0x3dbUL, 0xdeadd4b2UL, 0x91faUL, 0x7fff67c7UL, 0x8fe4UL, 0xdeadc425UL, 0x7fffb716UL, 0x7fffa214UL, 0xf351UL, 0x6805UL, 0x4783UL},
    {0x1662eUL, 0xb614UL, 0x25b0UL, 0xdead1954UL, 0x8000dd43UL, 0x1732fUL, 0xc2ffUL, 0x1716eUL, 0x60b7UL, 0x6528UL, 0xac29UL, 0x144cUL, 0x9588UL, 0x18a68UL, 0x945bUL, 0x80f3UL, 0x80003b57UL, 0x8000a149UL, 0xffff3820UL, 0x6dd8UL, 0x5ef4UL, 0x47b5UL, 0x15acfUL, 0xcc41UL},
    {0x532bUL, 0x7fffc0acUL, 0x1f1a7UL, 0x3739UL, 0x1f94eUL, 0x18ac6UL, 0xdead1d1fUL, 0xba8UL, 0x2a6eUL, 0x10167UL, 0x64f7UL, 0x18832UL, 0x1117eUL, 0x1786fUL, 0x8000c945UL, 0x484aUL, 0xbc41UL, 0x988bUL, 0xdead86b3UL, 0x18981UL, 0x424dUL, 0xd7cUL, 0xd087UL, 0xa7f9UL},
    {0x14837UL, 0xacffUL, 0x1685UL, 0xdeaddab5UL, 0x634UL, 0xc57UL, 0xbe1cUL, 0x14392UL, 0x4c3bUL, 0x2968UL, 0xffffb16dUL, 0x9fedUL, 0x8000690bUL, 0xa821UL, 0x6136UL, 0xe770UL, 0x7fff8bbaUL, 0x716aUL, 0x7656UL, 0x2a1bUL, 0xdeadfa05UL, 0xd10dUL, 0xe02aUL, 0x8000f0d9UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xde99b95eUL, 0x9a1ef4b9UL, 0xcfa20632UL, 0xe7a94c84UL, 0xa8b7bc74UL, 0x819acb34UL, 0x2c380362UL, 0x6a726362UL, 0x5e44e6ddUL, 0x1d485618UL, 0x445d286dUL, 0x7ee1e27aUL, 0xe722c9faUL, 0xc14ef687UL, 0x57676b9bUL, 0xc4ff5cd8UL, 0xb3b6e83fUL, 0xe44332bcUL, 0xab59963cUL, 0x62576c5aUL, 0x26cf609dUL, 0x5fb95dcbUL, 0x99f1a77eUL, 0x7dbcea70UL, 0x16c3eff0UL, 0xafe83f06UL, 0xe9e0192cUL, 0x3189672bUL, 0x25252e7UL, 0xf228b60UL, 0xf1a77fb1UL, 0x7da5272UL, 0xb76b2b43UL, 0xa128ea58UL, 0x22ed4ae7UL, 0x404d126eUL, 0xbc9660d2UL, 0xb81d2ecbUL, 0x3ec02a56UL, 0xed66aab3UL, 0x43c2ed0cUL, 0x82751880UL, 0x79c038ebUL, 0xb13c4cd3UL, 0x87860088UL, 0x339b28e2UL, 0xb9bebdf1UL, 0xd843a55UL},
    {0x25065781UL, 0x161e1a09UL, 0x331ea37UL, 0xccba0840UL, 0xaf63c157UL, 0xcbd04f31UL, 0xbe2fdee3UL, 0x1798cfaaUL, 0x7a5cd53cUL, 0x2440b2e1UL, 0xbf289b25UL, 0xde4da1edUL, 0xc1f470a7UL, 0x560ea324UL, 0xff592e7dUL, 0xd371cbacUL, 0xf5528324UL, 0x97234d92UL, 0xf339dfadUL, 0x887c8102UL, 0xd96188fUL, 0xa316ce8aUL, 0x49d8b2dcUL, 0xef0e0403UL, 0xea2d7df2UL, 0xab77d2f9UL, 0x4342d2b2UL, 0x39b1da7fUL, 0x46250d5eUL, 0x23bdbe8cUL, 0x6b44917eUL, 0xe846cac2UL, 0xdca70c88UL, 0xd8cf3242UL, 0x6103501bUL, 0x629c3a1dUL, 0x3b66c02dUL, 0xe3668648UL, 0xddbb80cfUL, 0x954ad603UL, 0xb85023b4UL, 0x355d254UL, 0x2bad29e2UL, 0xabcb5293UL, 0x21fd17f1UL, 0x898d824cUL, 0x630f3b21UL, 0x4abe1536UL},
    {0xd03c647UL, 0xf5bf7559UL, 0x5ba6ad5eUL, 0x49d8203fUL, 0xa8ad83ecUL, 0xfe3ca4b7UL, 0xf8d0e8a7UL, 0xffa460eaUL, 0x760f3c3eUL, 0xdfaaddd6UL, 0xe53d8cbUL, 0xa67e646aUL, 0x209c8fabUL, 0x9ca161bdUL, 0xdfab2aa4UL, 0xbd31dd31UL, 0xcdf31c05UL, 0x77e76be3UL, 0xb14221baUL, 0x18589c00UL, 0x6babbe14UL, 0xc6801496UL, 0xbbd836c2UL, 0x628f8bc4UL, 0x2ea73b9fUL, 0x4de6d64cUL, 0xdf2c0965UL, 0xa60d0e25UL, 0xde525cb2UL, 0x52a3683aUL, 0xf698dfc8UL, 0x2bf0c5f7UL, 0x3e0ac4UL, 0x5d4b4cc7UL, 0x322e213cUL, 0x1541b2caUL, 0x8b7bef7cUL, 0xa8fb6a77UL, 0x50cd754UL, 0x29e92047UL, 0x860045d2UL, 0xa89c5ad0UL, 0xda6c08c9UL, 0xf52b1e46UL, 0x42612f84UL, 0x2740d753UL, 0x910cc95cUL, 0xf4c56daaUL},
    {0x92e32279UL, 0x237d2152UL, 0xffa0e30UL, 0x3cc9e4f1UL, 0xd657950UL, 0xa8d26504UL, 0x1179f736UL, 0x7f769cfdUL, 0xc2c5facUL, 0x99a89752UL, 0xaccf37a8UL, 0x903fa491UL, 0x795b7df4UL, 0x27c4884UL, 0x9f110151UL, 0x4089342bUL, 0x3ffd2227UL, 0xee82681aUL, 0x9ce87e3bUL, 0xb3b0c360UL, 0xe55490caUL, 0x94f4b287UL, 0x4c6ad086UL, 0x6b12ec49UL, 0x379bd7c4UL, 0xfb2e6dfeUL, 0x6571f35eUL, 0x2b1e5ac9UL, 0xad803730UL, 0x760886f8UL, 0xfefa7064UL, 0x2c4fb181UL, 0x516e247dUL, 0x76e92261UL, 0xfcbb6d47UL, 0xb2976deeUL, 0xfafd5fb7UL, 0x7d60e831UL, 0x5cf48927UL, 0x44f5e6f5UL, 0x43eaaf79UL, 0xde0c44c2UL, 0x62f6d7daUL, 0x47ecd836UL, 0x61f4e1e3UL, 0x309b7522UL, 0xe552c738UL, 0x61d43534UL},
};

static unsigned long f0(long a0, signed char a1, signed char a2);

static unsigned long f0(long a0, signed char a1, signed char a2)
{
    signed char v0 = (signed char)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    if (1 & 15) {
        if (01 + (unsigned long)(0xffffffffUL)) {
        } else {
            a2 = 00;
        }
    } else {
    }
    g_s8[1] = (signed char)((unsigned char)(a2) | 1);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (signed char)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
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

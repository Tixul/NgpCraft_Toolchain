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
    {0x8000753bUL, 0xabdUL, 0xdead903dUL, 0xe47dUL, 0xdeadc51aUL, 0xdead5100UL, 0x5792UL, 0x963fUL, 0xae1aUL, 0x7a6dUL, 0x1a08UL, 0xfe05UL, 0xcd29UL, 0xa707UL, 0x65f9UL, 0xd7bbUL, 0x4059UL, 0x704dUL, 0x6ef2UL, 0x4d53UL, 0xc7efUL, 0x3605UL, 0x2294UL, 0x3d4cUL},
    {0x7fffe133UL, 0xe5bbUL, 0xb680UL, 0xdead8f77UL, 0x931eUL, 0xe915UL, 0x740bUL, 0xdead6733UL, 0x30cdUL, 0xb13cUL, 0x9911UL, 0xbf63UL, 0x1159UL, 0xa7a1UL, 0xe2d3UL, 0x20e0UL, 0x7fffc4eeUL, 0x13622UL, 0x7fff76ccUL, 0x1e4c2UL, 0xffffc855UL, 0xecdfUL, 0x1fc99UL, 0x3d85UL},
    {0x16a7UL, 0xdead120dUL, 0x9ebUL, 0x9602UL, 0x15c9UL, 0x1b7e3UL, 0x144eUL, 0x8facUL, 0xbec6UL, 0xfffffd39UL, 0x7fffe8daUL, 0xd643UL, 0x2b7aUL, 0xffffdcceUL, 0x133f4UL, 0x6909UL, 0x6e5fUL, 0xffff4974UL, 0xa378UL, 0x4b54UL, 0xd71eUL, 0x68a1UL, 0x189dUL, 0xf336UL},
    {0x8000c00bUL, 0xd63dUL, 0x2e41UL, 0x3a88UL, 0x1439UL, 0xdeadc61cUL, 0x7d83UL, 0x206dUL, 0x5306UL, 0xb824UL, 0xdead0045UL, 0x80008af0UL, 0xa002UL, 0x80003a5eUL, 0x33a7UL, 0x4482UL, 0xb6e0UL, 0xa32eUL, 0x129fcUL, 0xffff9d2dUL, 0xdeadc529UL, 0x3feUL, 0x7fff84c1UL, 0x5641UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xfa3c2dc9UL, 0x6e39aadUL, 0x82c2916bUL, 0x5993f444UL, 0xcf7cf463UL, 0xc7f5a5b0UL, 0xdef480f6UL, 0xab749849UL, 0xf6a8ac20UL, 0x8d078ba1UL, 0xa499f345UL, 0x295a670eUL, 0x3f897c85UL, 0x214baa1fUL, 0x93950915UL, 0xe3de5350UL, 0x84102636UL, 0x26da7ba3UL, 0x9f89d69cUL, 0xbf91266dUL, 0x500b2aeaUL, 0x42a964bbUL, 0xa290de45UL, 0x90ad8aabUL, 0x80693bacUL, 0x8c4494f0UL, 0x108d7726UL, 0xa3e4a799UL, 0x1e34b756UL, 0x3884bbdUL, 0xc5375d0dUL, 0xabd2240cUL, 0x3009a1d9UL, 0xae71d060UL, 0xa7d7ddc6UL, 0x7f1ffe2dUL, 0x2fc42145UL, 0xb578c1b3UL, 0x963336afUL, 0x76e77ce0UL, 0x270d70beUL, 0xce198ae7UL, 0x9ca27aadUL, 0xcf5c35b6UL, 0xaeb4b387UL, 0xb191bacfUL, 0x14759ebcUL, 0x8036e928UL},
    {0xd5e58b25UL, 0x9dad7e4fUL, 0x3270f40eUL, 0x8b1e27e6UL, 0xb513536cUL, 0xa26c80ecUL, 0xd82ea3d2UL, 0xf1cf9581UL, 0x84abb1baUL, 0x285f7fe7UL, 0xb4ee32a1UL, 0x58b7908dUL, 0x5abe3227UL, 0xb1a89ee2UL, 0x3072a3ffUL, 0x66cb5d25UL, 0xbc9b0fdbUL, 0xc2094a87UL, 0x16edd9f6UL, 0xbffb2c4aUL, 0xee0768abUL, 0x951386e5UL, 0x986a8d98UL, 0x582d1d28UL, 0x92a6fa47UL, 0x16768253UL, 0x15b7bd66UL, 0x5073fb31UL, 0xab124212UL, 0x6ba70625UL, 0x5b386f68UL, 0x170a99fUL, 0xb64d4ba0UL, 0xa6fc587bUL, 0x3ceba988UL, 0x728fe0f0UL, 0x3dfc421UL, 0x6e2325a6UL, 0x482e60eUL, 0xbe245533UL, 0x533ef3dcUL, 0xdb996cdUL, 0x9b19c9aUL, 0xaf58d53fUL, 0x1157b060UL, 0xc2a2d5daUL, 0x4fbd948dUL, 0x65eadd8dUL},
    {0x5c500020UL, 0xc023a3dbUL, 0x9782efafUL, 0xadffd423UL, 0x215f3e89UL, 0x2bece40fUL, 0xcb03d21eUL, 0xee314cfdUL, 0x133da45dUL, 0x48f1ab7dUL, 0xaacf0604UL, 0x194b3aa2UL, 0x9774874aUL, 0xa518fa47UL, 0xc094b0b5UL, 0xff940c2aUL, 0x372e38d9UL, 0xf760a18bUL, 0xc9584455UL, 0x63d85342UL, 0x42bac346UL, 0xbb3f6454UL, 0xca48e0c2UL, 0xd2b1d9fbUL, 0x46e2057aUL, 0x77eccedUL, 0x7820dc2cUL, 0xb042953eUL, 0xb04bbf7eUL, 0xb30ed424UL, 0xc5d5e0f4UL, 0x599c5ad3UL, 0xf4fd0336UL, 0x1ad52517UL, 0x65a457cUL, 0xe8f4f993UL, 0xbee521e8UL, 0xde9ec93dUL, 0xbc9db15UL, 0xb85c8b85UL, 0xc66622fbUL, 0x74a583bcUL, 0x39571b62UL, 0x4a047473UL, 0x153324cUL, 0xb1ec8c34UL, 0xc87cb689UL, 0xc3ccfbf3UL},
    {0x3526fcebUL, 0x8d61da94UL, 0x90391342UL, 0xe53852d8UL, 0xd3132b36UL, 0xd5e6eb7cUL, 0x166c5d14UL, 0x6b7da338UL, 0x4f296a89UL, 0x6b5484cdUL, 0x4cda8842UL, 0x6a7e0256UL, 0x9f44a9aUL, 0xe28e62dbUL, 0x8620b8b5UL, 0xe637232UL, 0x5f9bac27UL, 0x8ccdd46bUL, 0x29cb6cf0UL, 0x377f3fa3UL, 0x10021e9aUL, 0x5b2e8bdcUL, 0x96246559UL, 0xe22846f3UL, 0xad4af153UL, 0x533909daUL, 0x4efa0ffbUL, 0x5fc19a56UL, 0xa976250fUL, 0xaff4ecd9UL, 0xdb724851UL, 0xdbdecf7fUL, 0x94ba23c0UL, 0xf8ed9c68UL, 0x50de1d0aUL, 0x74d021beUL, 0x93b86d0bUL, 0x5531f2a1UL, 0x4b7629e9UL, 0x9433ccb2UL, 0x6901ce4fUL, 0x36f46aa7UL, 0xc376202cUL, 0xeff7d6e8UL, 0x6dc08c60UL, 0xf845f641UL, 0xf1744b0aUL, 0xad40a4b3UL},
};

static signed char f0(long a0, unsigned short a1, short a2);
static unsigned long f2(short a0, unsigned char a1, unsigned short a2);

static signed char f0(long a0, unsigned short a1, short a2)
{
    signed char v1 = (signed char)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned long f2(short a0, unsigned char a1, unsigned short a2)
{
    short v0 = (short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if ((unsigned char)(g_u16[2]) >> (((f0(a1, 0, a1)) & 15) & 7)) {
        t_u32[((g_u32[3]) & 31) & 3] &= 00;
        g_u32[0] = (unsigned long)((unsigned long)((long)(g_u8[1]) >> (((unsigned short)(g_u16[1]) - (unsigned short)(t_u8[(00 >> ((v0) & 7)) & 3])) & 31)) & (unsigned long)((g_u16[3]) ? ((unsigned long)(v0) >= (signed char)(g_u32[1])) : ((unsigned short)(a1) <= (unsigned long)0)));
    } else {
    }
    t_u16[(g_s16[3]) & 3] = 00;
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (unsigned short)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((short)fz_in[j][6], (unsigned char)fz_in[j][7], (unsigned short)fz_in[j][8]);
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

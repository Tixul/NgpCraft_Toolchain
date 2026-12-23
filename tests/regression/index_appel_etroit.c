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
    {0x118e5UL, 0x9345UL, 0xfff4UL, 0x800006b3UL, 0x71f5UL, 0x1976UL, 0x821dUL, 0xffffff49UL, 0x22b4UL, 0xf69dUL, 0x1cbdUL, 0xfb42UL, 0xfd8cUL, 0x86f8UL, 0x16785UL, 0x7fffbf2cUL, 0xd66fUL, 0x233bUL, 0x812dUL, 0x51f2UL, 0xdead5dadUL, 0xea39UL, 0x7fff21a0UL, 0x752aUL},
    {0xdeadaf46UL, 0xffffb6d2UL, 0x1af2UL, 0x10035UL, 0x7346UL, 0xdead9287UL, 0xdead2d9bUL, 0x3943UL, 0x15590UL, 0xdead2d8dUL, 0x99f1UL, 0xa8d1UL, 0xd5baUL, 0xffff571aUL, 0x6b0aUL, 0xe59cUL, 0xc3b3UL, 0x18fe0UL, 0xffff774fUL, 0xf55dUL, 0x7fff50c7UL, 0x4c38UL, 0xffff5b05UL, 0x1bed0UL},
    {0x194dUL, 0x1f9aeUL, 0xbc02UL, 0x846fUL, 0xa6edUL, 0x1baf4UL, 0x7fffa368UL, 0xffff7297UL, 0x1503UL, 0x7c29UL, 0x133a1UL, 0xf622UL, 0xdb80UL, 0xba82UL, 0x186eeUL, 0xc070UL, 0x1ab20UL, 0x8000fa3bUL, 0x34adUL, 0x3d74UL, 0xffff91f6UL, 0xe0a9UL, 0x1027UL, 0xa0f1UL},
    {0xdead4950UL, 0xa02aUL, 0xdd4eUL, 0xffff0e41UL, 0x9aeUL, 0x1b7UL, 0xdeadc5d0UL, 0x3e8eUL, 0x4673UL, 0x7fffe63fUL, 0x31bUL, 0x73e1UL, 0x7fffdc2bUL, 0xd19dUL, 0x5af9UL, 0x2a01UL, 0x7fffebbeUL, 0xffff93a2UL, 0x8b92UL, 0x1d02UL, 0x193e7UL, 0xdead28dbUL, 0x3594UL, 0x800018ceUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xc1f5730dUL, 0x6cf4ad99UL, 0xa6106a88UL, 0x7b165bc8UL, 0xd628bc9eUL, 0x69a53f5dUL, 0xaca6e843UL, 0xebc3a37cUL, 0x837f2acUL, 0xcf8dc544UL, 0x3ae796a0UL, 0xfb202dc1UL, 0x56ee71c3UL, 0xa1789fc1UL, 0x82e4e38dUL, 0xb91398e9UL, 0x20a745caUL, 0xc1d3381aUL, 0xf625c213UL, 0x5a26202fUL, 0xc360a4d9UL, 0x2aea58b6UL, 0x9a58a2e6UL, 0xd290fcb7UL, 0xa3512b9eUL, 0x564deedUL, 0xb5a17538UL, 0x6cf0c80eUL, 0x1cd31640UL, 0xccea02eaUL, 0x65fac422UL, 0x1587ca03UL, 0x655d31dUL, 0x4505f4ebUL, 0x2a0b5e6dUL, 0x8dd9f644UL, 0x8a6736d6UL, 0x912523c2UL, 0x1949ec92UL, 0x998eb8a8UL, 0x41811708UL, 0xde1ea8dUL, 0x1fe60538UL, 0xd96c43b8UL, 0xfa2f233UL, 0xdf34c02fUL, 0xb323dcf0UL, 0x4282443cUL},
    {0x2399a990UL, 0x5cbf7d40UL, 0x4160b7b1UL, 0x2a911b84UL, 0x780614ecUL, 0x2a9a8536UL, 0x704b2b43UL, 0xe54c79b2UL, 0xb178c911UL, 0x27fdbc90UL, 0x546cf7deUL, 0xfb38f365UL, 0x2ec98e06UL, 0x5b7c4d44UL, 0xcad11ff6UL, 0x4b64ac7aUL, 0x52c7d8c9UL, 0x6e5e4bbcUL, 0xfdb120abUL, 0x4bcaac2UL, 0x8922061UL, 0xe07881d3UL, 0x8aaa677aUL, 0xf7e37ef1UL, 0x3e1adf0dUL, 0xb4fcd81fUL, 0x2270d8dfUL, 0x9335dd50UL, 0xcaba58baUL, 0x76722eddUL, 0x18796cc9UL, 0x395f017dUL, 0xea1736bfUL, 0x967daf96UL, 0x5493c921UL, 0x7e3945f1UL, 0xf7f7f9cUL, 0x5c5e596fUL, 0x76d32475UL, 0x94999f2aUL, 0xfb1208d0UL, 0xee2b8129UL, 0xfbfad2faUL, 0x600bba2bUL, 0xa72fb127UL, 0x563cdf9bUL, 0x26172550UL, 0xd35444cdUL},
    {0x592eea9eUL, 0xfd1f0b71UL, 0x46a198faUL, 0xbee29f82UL, 0x24598841UL, 0xc502074fUL, 0x1d502254UL, 0x6118277dUL, 0x774005eeUL, 0x21bb6bd7UL, 0xbf2088adUL, 0x8d88286aUL, 0x8d570925UL, 0x7edfab76UL, 0x9d711fabUL, 0x49ef1e5aUL, 0x9ff1b9f0UL, 0x57b1ae66UL, 0xfc0a196dUL, 0x7422722fUL, 0x4d1ecd6UL, 0xe84daf09UL, 0x36a4d8d0UL, 0x4e7f616aUL, 0x38377ba0UL, 0xb8d33985UL, 0xaa45815dUL, 0xf5aa1041UL, 0xf6a881e7UL, 0x6f5f0ffaUL, 0x498a515dUL, 0x81ae12cfUL, 0x79a7796aUL, 0xf0b4d229UL, 0xb7d230deUL, 0x358c258fUL, 0x332aaaa4UL, 0xad769e58UL, 0xc46f154dUL, 0xac0b767fUL, 0x847a6151UL, 0x40818a25UL, 0x6121961UL, 0x867742a7UL, 0x579a8646UL, 0xfcb10f45UL, 0xefa4d078UL, 0x10672d98UL},
    {0x4ef72b4bUL, 0x6164c885UL, 0x2520bc43UL, 0xcc0de190UL, 0x924c4ac4UL, 0x47a50494UL, 0x40743279UL, 0x256fbdUL, 0x56f1ff76UL, 0xc436dd6cUL, 0x1181e6cfUL, 0xa3969756UL, 0x1f910f7eUL, 0x5c476d77UL, 0xfdfcd744UL, 0xda594893UL, 0x86e1aab8UL, 0x2c6916f9UL, 0x7d8197c1UL, 0x9a21f4f2UL, 0xef13f630UL, 0x990c58b0UL, 0x4b2c840eUL, 0x94993671UL, 0x1b44cd12UL, 0x30ca8314UL, 0xd4425cb9UL, 0xaa5ab049UL, 0xf01cef7cUL, 0x45930de1UL, 0x7f7debdeUL, 0xc3afef4fUL, 0xbae11f23UL, 0xb95aab74UL, 0x273a97b5UL, 0x236ebd0fUL, 0xe34a9fc0UL, 0x5cfbfbcdUL, 0xaa801646UL, 0xd054d4d1UL, 0xfeffbee6UL, 0x51396df1UL, 0xda0e7df5UL, 0x4e674608UL, 0xc83837bUL, 0x2a0ff782UL, 0x97f1b2ecUL, 0xbbd34aa5UL},
};

static unsigned long f0(unsigned char a0, unsigned short a1, unsigned long a2);
static long f1(unsigned short a0, signed char a1, short a2);

static unsigned long f0(unsigned char a0, unsigned short a1, unsigned long a2)
{
    unsigned char i1, i2, i3, i4;
    g_u32[0] = 00;
    g_u32[0] -= (unsigned long)(a0);
    return 00;
}

static long f1(unsigned short a0, signed char a1, short a2)
{
    long v1 = (long)0xdeadbeefUL;
    long v2 = (long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    return (long)(((unsigned short)(t_u16[(f0(0, 0xdeadbeefUL, a2)) & 3]) - (unsigned short)(f0(g_u8[0], a1, 0))) & 15);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (unsigned short)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (signed char)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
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

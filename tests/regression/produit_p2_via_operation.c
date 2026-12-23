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
    {0x7fffdda0UL, 0x6615UL, 0x5c9bUL, 0x8000b4ccUL, 0x12e50UL, 0x1c65UL, 0x25a7UL, 0xdead3fc1UL, 0x3c4aUL, 0x6262UL, 0xb788UL, 0xa775UL, 0x7fff6975UL, 0xfba2UL, 0x3bd0UL, 0xc030UL, 0x9c92UL, 0x697fUL, 0x7fffb48fUL, 0x1a93UL, 0x4b73UL, 0x2f1UL, 0x2d45UL, 0x3cd1UL},
    {0x37eeUL, 0xa4eUL, 0x7fffdf1fUL, 0xffff6081UL, 0x4e5dUL, 0xba54UL, 0xe945UL, 0xe965UL, 0xa7b6UL, 0xe68cUL, 0xa91bUL, 0x2d56UL, 0xeb90UL, 0x45f0UL, 0xebaUL, 0x5852UL, 0xf089UL, 0x6d90UL, 0xe766UL, 0x420dUL, 0x2412UL, 0xdead4157UL, 0x17981UL, 0x87e0UL},
    {0x8a59UL, 0xdeade499UL, 0x5354UL, 0x68a7UL, 0xf075UL, 0x6d60UL, 0x800031a0UL, 0x7b0bUL, 0x1f17eUL, 0x5202UL, 0x80006c07UL, 0x80000cbcUL, 0xd45bUL, 0x8a11UL, 0x80008da2UL, 0x5108UL, 0xd12bUL, 0x9733UL, 0x10cf7UL, 0x783cUL, 0x10baUL, 0x7cfeUL, 0xff37UL, 0x80002b2bUL},
    {0xdead0987UL, 0x80000b13UL, 0x2a62UL, 0x80003a40UL, 0x9b16UL, 0xee12UL, 0x14083UL, 0xffff0b47UL, 0x2682UL, 0x12ac6UL, 0xacdcUL, 0x8000ee99UL, 0x5009UL, 0x7fff392cUL, 0xb9f0UL, 0x18371UL, 0x1468UL, 0x7ffff56cUL, 0x3902UL, 0x2372UL, 0xd10UL, 0xa502UL, 0x648dUL, 0xbaafUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x2e5d37aeUL, 0x492c26ccUL, 0x1355cb2cUL, 0xce3ac73dUL, 0x50cc4a47UL, 0xed03ba7aUL, 0x954b9ddbUL, 0xbdbb65e1UL, 0x104aa0d4UL, 0xbfb665a9UL, 0x4686bb6aUL, 0x3bf8ea6UL, 0xbc79383cUL, 0x238e4921UL, 0x8af52110UL, 0x14b769fbUL, 0x5cb44e3eUL, 0xd34cdcfUL, 0x63a70f41UL, 0x4fff607eUL, 0xe93661f6UL, 0x1e1bafdaUL, 0x9408d98bUL, 0x9c8bf1eaUL, 0x1e9e97bdUL, 0xf69edbfdUL, 0x496cf9afUL, 0x8b3d97d4UL, 0xf5245312UL, 0x537fd3c6UL, 0x8bf2c81dUL, 0xcc7aae2dUL, 0x1de83c60UL, 0xa0e23f33UL, 0xdb4d1c37UL, 0x1bf8c120UL, 0x795d2398UL, 0x77ffa972UL, 0x4b7fa815UL, 0xc01317e0UL, 0x2b768eb4UL, 0x18bc97a2UL, 0x11469355UL, 0xa64a526dUL, 0x31954939UL, 0x556b4182UL, 0x62ca3ec5UL, 0xb497f188UL},
    {0x42537b85UL, 0xa8ebee9cUL, 0x8dc799c9UL, 0x71aaddcbUL, 0x6260e031UL, 0x8efd3716UL, 0x6e0c9ae0UL, 0xf237ccb5UL, 0xdcb3ce0cUL, 0xbcbab8bcUL, 0xe034ce5bUL, 0x23e1015cUL, 0x8ac30128UL, 0x35cd05fbUL, 0x6afffd81UL, 0x29c85ccaUL, 0x21ffc2a1UL, 0xe8148bb5UL, 0xb983f4d2UL, 0xfe7dfccaUL, 0x88dca637UL, 0xb69fa88eUL, 0xe6a28e12UL, 0x2f822b50UL, 0x3615e59bUL, 0xd5eb22dcUL, 0x69b38f1fUL, 0x9b56410dUL, 0x78ce0922UL, 0x36ed34edUL, 0x60f66b9eUL, 0x24718408UL, 0x324ff8b7UL, 0xb755584cUL, 0x44232b25UL, 0x8b99f9bbUL, 0x668df48cUL, 0xe22a1ec7UL, 0xfeb43822UL, 0xffc5dbe0UL, 0x9961ebeeUL, 0x56518d2aUL, 0xa64a5d6bUL, 0xb4ff8426UL, 0xd751df25UL, 0x120f52d8UL, 0x70f0644UL, 0x9cbd5167UL},
    {0x2dd4968aUL, 0x5f4f37ffUL, 0xfca0cef7UL, 0xed651409UL, 0xa7a11b27UL, 0xb7187f36UL, 0xc3bf0f10UL, 0x51b85417UL, 0xe1483cfeUL, 0xc3b114f5UL, 0x180e409bUL, 0xf5491455UL, 0xe881185cUL, 0x132638beUL, 0xa07052afUL, 0xb50dcb56UL, 0xbd819950UL, 0xe88b3b1cUL, 0x111e1bd9UL, 0x972c3bb7UL, 0x23cd24b0UL, 0xcc5d466bUL, 0xea61a3c1UL, 0xd8311ddbUL, 0x6580b6f2UL, 0xcfc71a8bUL, 0xeec55723UL, 0xfef4726fUL, 0x1fbaff77UL, 0xe585f9eUL, 0xc1096f93UL, 0x2fd42a88UL, 0x7898bfd0UL, 0x5409c630UL, 0x5af5e43eUL, 0x766ced36UL, 0xdae95832UL, 0xe4393b77UL, 0xfbe06640UL, 0xf23bd137UL, 0xf1a93a9UL, 0x8e4cd281UL, 0xa0153368UL, 0x1bb5ff16UL, 0xb5d38541UL, 0x2076828bUL, 0xc800b731UL, 0x5888feecUL},
    {0xfb6d5bbaUL, 0x8ceb49a7UL, 0x6ad7911UL, 0x5baf12fbUL, 0xbca3f285UL, 0xf4d1dd8UL, 0x2908c8abUL, 0x2aaa2965UL, 0x2bcb5176UL, 0xba3bd037UL, 0x921ec2e8UL, 0x698a26f3UL, 0x80812f8UL, 0x5db68c8eUL, 0xd3d8297UL, 0x7e6afd11UL, 0xd78817adUL, 0x2b7d9b69UL, 0x8c693b3UL, 0x1dc5b1deUL, 0x1f4c99b8UL, 0x8fbdd01aUL, 0xe52d53d7UL, 0xd2c3e0bbUL, 0x28af0cd3UL, 0x5da1dc24UL, 0x9a2df9cbUL, 0xee897c67UL, 0x60c08444UL, 0x1d3e2872UL, 0xc78b4755UL, 0x2d5f9a38UL, 0x3a1e9f7eUL, 0xae0267aaUL, 0xeb6e0f83UL, 0xd3778871UL, 0xa4273021UL, 0x7c4334d1UL, 0xb47f0b3dUL, 0xf891dd1eUL, 0x9d8f7564UL, 0xcd639f7aUL, 0x264bd7ceUL, 0x1eedc04eUL, 0xa2a09d66UL, 0x5b2ed3dfUL, 0xd9e316d7UL, 0x49de1ea6UL},
};

static short f4(unsigned long a0, unsigned char a1, signed char a2);

static short f4(unsigned long a0, unsigned char a1, signed char a2)
{
    unsigned char v1 = 00;
    short v3 = (short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    return (short)(00 - (unsigned short)((unsigned char)(a2) * (unsigned char)((unsigned char)(v1) ^ (unsigned char)(128))));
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
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (unsigned char)fz_in[j][13], (signed char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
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

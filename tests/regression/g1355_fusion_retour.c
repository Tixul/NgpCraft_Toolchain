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
    {0x3589UL, 0xdead80f6UL, 0x604dUL, 0x1f85cUL, 0x7fff72a5UL, 0x1605UL, 0xfe93UL, 0x8000e304UL, 0xedffUL, 0x1aa92UL, 0x80007174UL, 0x1e2a4UL, 0xf917UL, 0xdeadf50bUL, 0xa905UL, 0xe7bbUL, 0xffffe0d5UL, 0x1b87fUL, 0x80000511UL, 0x7bb3UL, 0x800007edUL, 0xf7bUL, 0x50a6UL, 0xa449UL},
    {0x80009e97UL, 0xabdfUL, 0xd167UL, 0x6f7cUL, 0xffff5ce0UL, 0xc096UL, 0xd98cUL, 0xee1eUL, 0x4334UL, 0x1c892UL, 0xffff33d5UL, 0x51adUL, 0x1e179UL, 0x111ecUL, 0xffff1273UL, 0xcadUL, 0x576bUL, 0xe100UL, 0xa03bUL, 0x5b9cUL, 0x2ee6UL, 0xdead22acUL, 0x8000d71fUL, 0xdd5fUL},
    {0x80000ffaUL, 0xa84eUL, 0x1fce3UL, 0xb21eUL, 0x1f30UL, 0x7598UL, 0x7866UL, 0xc616UL, 0x2d46UL, 0xf754UL, 0xa068UL, 0x9f5cUL, 0xc883UL, 0x8000ca19UL, 0x60d7UL, 0x1adc5UL, 0x800000c8UL, 0x6db4UL, 0x93dcUL, 0xffff7ad4UL, 0xdeadd303UL, 0xaf43UL, 0x78abUL, 0x729fUL},
    {0x1ddcUL, 0x5da3UL, 0x1a7a9UL, 0x22a3UL, 0xcefcUL, 0x19c2eUL, 0x743aUL, 0x9b30UL, 0xb59UL, 0x4f77UL, 0xcbc1UL, 0xbcefUL, 0x7fffca0dUL, 0x3418UL, 0x3c13UL, 0x3128UL, 0x5407UL, 0x9ab1UL, 0xb8b0UL, 0x3721UL, 0xa69UL, 0xec5fUL, 0x7fff2881UL, 0x4c94UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x49b9811fUL, 0x36b18a37UL, 0x2dcea6b8UL, 0x280a701eUL, 0x150328b8UL, 0x6d831374UL, 0x412c84deUL, 0x37623e37UL, 0x793bb86eUL, 0x26cd8620UL, 0x4e267c18UL, 0x6df171e3UL, 0x35ed976bUL, 0x9073d11cUL, 0xc341df56UL, 0xae39c218UL, 0xcab264ebUL, 0xb26ef0caUL, 0xb7e94aa4UL, 0xc10df2faUL, 0x8776e151UL, 0xcb4b3730UL, 0xed0afd35UL, 0x3c938ce0UL, 0x6b63a3f8UL, 0x34421996UL, 0x8e0bc99UL, 0x3f00015aUL, 0x17bc95c7UL, 0x39367c61UL, 0x36fbce8fUL, 0xcab01048UL, 0xac57bcb5UL, 0x13c45cd2UL, 0x589c5649UL, 0x274e82a8UL, 0x7fb382f2UL, 0xdf445bd2UL, 0x64dc42beUL, 0x5f6185eeUL, 0xf41f457cUL, 0x6919dd06UL, 0xb6f16bcaUL, 0x898e8cb1UL, 0xc64ffcc6UL, 0xf46eade0UL, 0xff8a4a3bUL, 0x1c35e57dUL},
    {0xc3aaa9f6UL, 0xce10dfeaUL, 0xc646cb84UL, 0x2025ff72UL, 0x71a57b3bUL, 0x15b7a89dUL, 0xdc400403UL, 0x58eeb75UL, 0xfbda4f6eUL, 0x4d81fc09UL, 0x7ad9c5c9UL, 0x35f9ae9aUL, 0x41bece54UL, 0xc2ff600aUL, 0xc813b57eUL, 0x5ab83bfbUL, 0xb367ea06UL, 0xa2378006UL, 0x12198996UL, 0x35fa4ff0UL, 0x62c6eea2UL, 0x4152be3UL, 0xc45d5e36UL, 0xd286894bUL, 0xd1ea8afUL, 0x6028cbb2UL, 0xadde6079UL, 0x2cbc518cUL, 0xabe52da4UL, 0xfd72820fUL, 0x5e77997bUL, 0x85ad7415UL, 0x712de33cUL, 0x9555dd91UL, 0xd368c43dUL, 0x58aa6167UL, 0x4505d611UL, 0x28447a70UL, 0x127b7c16UL, 0x372f219cUL, 0x96bc2b93UL, 0x729a1c9bUL, 0x6d5ee70bUL, 0xb5de73f5UL, 0xce3a7d6aUL, 0x80925d4fUL, 0xa053daecUL, 0x29e23777UL},
    {0xcddc5535UL, 0xa4aa0425UL, 0x6a73d666UL, 0x3a425c9aUL, 0xbc423a55UL, 0x2dd39b5bUL, 0xc522bc14UL, 0x2b7ffc4aUL, 0x8b4a8f91UL, 0x628e8201UL, 0x251b632dUL, 0xb25e787dUL, 0xb3cce335UL, 0x66aea3b0UL, 0xc54328adUL, 0xb0f0479eUL, 0xfc13778bUL, 0x3c207b28UL, 0xe609df5dUL, 0x3df2e4eaUL, 0xe066a667UL, 0x5cbcc16bUL, 0xf26c5f69UL, 0xb518bd0aUL, 0x964e962eUL, 0x1bcbfa68UL, 0xc76812ffUL, 0xa08e2236UL, 0xaee7c046UL, 0x1614c377UL, 0x924e50c6UL, 0x7d34cf09UL, 0x3875ce4fUL, 0xc582454cUL, 0x2fa7a3c4UL, 0xf1f1cc66UL, 0x5b18e7bbUL, 0x7d8f4d2cUL, 0x1da85dfeUL, 0xaa927f42UL, 0x29aba624UL, 0x6d7bb420UL, 0xdd5aee82UL, 0xa5320ac4UL, 0x8a1ca179UL, 0xb50fadf7UL, 0xa4027ee1UL, 0x7aefda67UL},
    {0x3959882bUL, 0x2bd48988UL, 0x6335c1bcUL, 0xbef93ec8UL, 0x6e019808UL, 0x66ed7304UL, 0xe7869UL, 0x233f4c62UL, 0xa334c11aUL, 0x519dd504UL, 0xb4f94766UL, 0x9b4fb15dUL, 0x530edbcfUL, 0x6509f5abUL, 0x83c7232fUL, 0x3526d587UL, 0xc9495bfUL, 0x4b2d07a9UL, 0xc8c50c7cUL, 0x8bcb051fUL, 0x2610cc0UL, 0xb1817e03UL, 0x860e8f88UL, 0x5c291502UL, 0xd8076bddUL, 0xaee86bcdUL, 0x75ec86f2UL, 0xe1e4374fUL, 0x11676e8eUL, 0x909c6a52UL, 0x14694596UL, 0xdf0ae5e7UL, 0x7b16f678UL, 0x360d9fe0UL, 0x1f5fce89UL, 0x84ad3f36UL, 0xb1456f10UL, 0xf8842469UL, 0x8f98c211UL, 0xda6140b4UL, 0x90013c87UL, 0xc51be6cfUL, 0xc4f4aa75UL, 0x9c7310dbUL, 0xb3230275UL, 0x8df9232fUL, 0x28da5208UL, 0x9ffe82a2UL},
};

static long f0(unsigned short a0, signed char a1, signed char a2);
static long f4(unsigned long a0, short a1, short a2);

static long f0(unsigned short a0, signed char a1, signed char a2)
{
    unsigned long v0 = (unsigned long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static long f4(unsigned long a0, short a1, short a2)
{
    long v0 = (long)0x12345UL;
    long v1 = 01;
    unsigned char i1, i2, i3, i4;
    t_s8[(f0(0x7fffffffUL, t_u16[0 & 3], 0)) & 3] = (signed char)(v1);
    return (long)(f0(0, 0, (v0)));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (signed char)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (short)fz_in[j][13], (short)fz_in[j][14]);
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

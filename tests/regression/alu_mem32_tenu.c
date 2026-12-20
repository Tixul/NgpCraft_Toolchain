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
    {0x8661UL, 0x24b0UL, 0x48e1UL, 0x8000356aUL, 0x6f76UL, 0x14e91UL, 0xbcc3UL, 0x1e80fUL, 0x5f8UL, 0x763bUL, 0x80002959UL, 0x7ed0UL, 0x6c8bUL, 0x4c04UL, 0x4b39UL, 0x9c0cUL, 0x595dUL, 0xda1dUL, 0x1717UL, 0x534dUL, 0xe544UL, 0xdead94d0UL, 0xdead3b9fUL, 0xa32eUL},
    {0x515fUL, 0x59a4UL, 0x88adUL, 0xffff6a18UL, 0x1d51UL, 0x2884UL, 0x7fffb67cUL, 0xffff7649UL, 0x9c92UL, 0x8d76UL, 0x2f15UL, 0x3abfUL, 0x4a56UL, 0xdd9fUL, 0x3f05UL, 0x6813UL, 0x7fffe33bUL, 0x7098UL, 0xe5a3UL, 0xe6ccUL, 0xc96UL, 0x1ac00UL, 0x8fd5UL, 0xcd6eUL},
    {0x7fffd4cbUL, 0xe513UL, 0x7ed5UL, 0xffff5e33UL, 0xb6d8UL, 0x124f5UL, 0x8deeUL, 0xcd92UL, 0x36b6UL, 0x8439UL, 0x74edUL, 0xa38eUL, 0x9209UL, 0x2a26UL, 0x7f43UL, 0xadd5UL, 0x755cUL, 0xa092UL, 0xa775UL, 0x2140UL, 0x7fffd012UL, 0xc7baUL, 0x114bUL, 0x8d83UL},
    {0xcd7eUL, 0x311fUL, 0xa319UL, 0x5962UL, 0xab61UL, 0x4bceUL, 0xade4UL, 0x876fUL, 0x15c0cUL, 0x6d72UL, 0xdb0bUL, 0x34aeUL, 0xbb34UL, 0xdeadc7b6UL, 0x8f51UL, 0xffff83f1UL, 0x1c60UL, 0x1ff70UL, 0xffff86a8UL, 0x35fdUL, 0xc31aUL, 0x800088b3UL, 0xdead98fcUL, 0x7fff2e57UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x1524c155UL, 0xb50c7f5eUL, 0xf13ed9b6UL, 0x4bdc520UL, 0x99fdfbeUL, 0x1b94c660UL, 0x1ce5501dUL, 0x71f54260UL, 0x31cceab2UL, 0xfccadcd5UL, 0x5d572a7eUL, 0x54843050UL, 0x9268a446UL, 0x2095197UL, 0x16b99758UL, 0x20f5b65dUL, 0xd7110f78UL, 0x64e2ebdfUL, 0xcb4127d7UL, 0xad918948UL, 0xbe928c19UL, 0xd0a18067UL, 0x2db62a3dUL, 0xf1b342b6UL, 0x86003723UL, 0x2b26d54aUL, 0x5a73f5daUL, 0xe70a2e76UL, 0xdfb603f2UL, 0x2d6b51a0UL, 0xd9f1a442UL, 0xffddf805UL, 0x82e8bd5UL, 0xd60c0a3aUL, 0x8f7f6e2fUL, 0xff2b3ed6UL, 0xd96d64e9UL, 0xcff4bd3eUL, 0x58faa273UL, 0x5e1f7dcfUL, 0xdabe4aeaUL, 0x93b78460UL, 0xddf016b4UL, 0x1fb43eb9UL, 0x97e1faeeUL, 0xb2db0c83UL, 0xc3dbba4bUL, 0x2eb7c772UL},
    {0x5e99c4e5UL, 0x7397727dUL, 0xc449d60UL, 0x61548e8fUL, 0xa1c7d8f1UL, 0x9e6caa3dUL, 0x48385c4cUL, 0x99ac6d0bUL, 0xa1cca064UL, 0x1c291581UL, 0x4b1c13b2UL, 0xc103c25UL, 0xed7fa10eUL, 0xe930a850UL, 0x24b9c811UL, 0xd2791074UL, 0xb626860UL, 0x7545dc6fUL, 0x2313c616UL, 0xba574c16UL, 0x91e7b67fUL, 0x485d27a9UL, 0x2baa787eUL, 0x5e2bc6ebUL, 0x22cebfb6UL, 0xd344320bUL, 0xb418b2e3UL, 0x1b8633b8UL, 0x6d146345UL, 0x531934e2UL, 0x44e45d3aUL, 0x3e059fafUL, 0xaaf0908dUL, 0x2c191db3UL, 0x84f4db48UL, 0x1599db7cUL, 0xb65e0887UL, 0x6e6bf705UL, 0xc56ec5a3UL, 0xcd3bf3c6UL, 0xe9df5051UL, 0xb1455de9UL, 0x620fc295UL, 0x6b726a76UL, 0x1de7e189UL, 0x49fcf9e5UL, 0xf5bc4a62UL, 0x8f42a4f5UL},
    {0x8cf721efUL, 0x2dd37e73UL, 0x91e98a84UL, 0xd31d90caUL, 0xa4317a14UL, 0x60ede35eUL, 0xcaff8709UL, 0xd49d39f6UL, 0x77e05b7bUL, 0xcc7949faUL, 0xd4756529UL, 0xbed8a45fUL, 0x960c6802UL, 0x5c26f8c2UL, 0x3aed410aUL, 0xbaa865cfUL, 0x4a58f0f2UL, 0xc4c54c3fUL, 0xcc522201UL, 0x6d3f6cd4UL, 0x951eac2aUL, 0x4d43eUL, 0x73bb7435UL, 0xd13bb9a5UL, 0xad18f620UL, 0x570c32f2UL, 0xa03768e0UL, 0xbe6f69f6UL, 0x59522f0cUL, 0x73b08de7UL, 0x5257b4c9UL, 0xcf87c5a3UL, 0x1a2d03c1UL, 0xd5572443UL, 0x10416fefUL, 0xd5b3c887UL, 0xfc9382a5UL, 0x65baefd8UL, 0x698627c7UL, 0xc8376241UL, 0x374e2cd0UL, 0x34cc98e2UL, 0x2066c81UL, 0xbceee842UL, 0x4d1509c6UL, 0x2855c656UL, 0xb3b5a857UL, 0xcf85acd7UL},
    {0xf9315eefUL, 0x3671bc8bUL, 0xc96e0288UL, 0x5d5b1a9aUL, 0xeb6fa106UL, 0x471c9367UL, 0x2284696UL, 0x99c63a44UL, 0xce46ae9dUL, 0x4a47c1a6UL, 0xf1f9a3d9UL, 0xe35b544dUL, 0xc370e292UL, 0x9a21d6b6UL, 0xdc2daadaUL, 0x21634503UL, 0x4956f875UL, 0xb725fa3bUL, 0x5a29c49cUL, 0x592fb9dfUL, 0x2d741642UL, 0x22301869UL, 0xf73615f7UL, 0x4a03d9ddUL, 0x71e9533eUL, 0x4497831eUL, 0xdb74dd64UL, 0xd356d0e4UL, 0xd0e35be8UL, 0x69d335acUL, 0xeda08b91UL, 0xa5b88172UL, 0xd95be115UL, 0x2ef63de6UL, 0x7ccfa31aUL, 0x756e1e1fUL, 0x1e230f8bUL, 0x19c2cfe5UL, 0x2fc8ea47UL, 0x5519528dUL, 0xf9fd2d6UL, 0x63a020b1UL, 0x36baecdeUL, 0xf07da9e1UL, 0x53951193UL, 0x9da60138UL, 0x9ac4db21UL, 0xe5bdedcdUL},
};

static unsigned short f3(signed char a0, unsigned char a1, unsigned long a2);

static unsigned short f3(signed char a0, unsigned char a1, unsigned long a2)
{
    unsigned char v1 = (unsigned char)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    (*p_u32) |= (unsigned long)((unsigned long)(3) - (unsigned long)((unsigned long)(g_u8[0]) - (unsigned long)(t_u32[0 & 3])));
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
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned char)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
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

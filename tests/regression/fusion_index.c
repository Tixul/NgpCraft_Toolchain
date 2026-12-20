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
    {0x1cf9dUL, 0x4952UL, 0x1204cUL, 0x9b82UL, 0x2b40UL, 0x18021UL, 0x9213UL, 0x1b801UL, 0x675dUL, 0xefe0UL, 0x12edfUL, 0xd94cUL, 0x7fff2a8eUL, 0xbdb9UL, 0xd48bUL, 0xf4f4UL, 0x137b3UL, 0x1874UL, 0x64efUL, 0x23acUL, 0x7fff2da1UL, 0x2499UL, 0xffff7a67UL, 0xffffbfc7UL},
    {0xb866UL, 0x10fc4UL, 0x466UL, 0xa9e1UL, 0xd50cUL, 0x87c1UL, 0xff07UL, 0x336eUL, 0xfb1UL, 0x3d99UL, 0x3688UL, 0x196aUL, 0xffb1UL, 0x1e5bUL, 0xc129UL, 0xb978UL, 0x4052UL, 0xa000UL, 0xc668UL, 0xa8dfUL, 0xf23aUL, 0x18a35UL, 0xb1cbUL, 0xee30UL},
    {0xffe0UL, 0x8000a733UL, 0x10ccUL, 0x6d6UL, 0x1a65UL, 0x49e5UL, 0x23b8UL, 0x5730UL, 0x2f0eUL, 0xd54dUL, 0x9edbUL, 0xd0c2UL, 0x1b701UL, 0xdeadedc1UL, 0xf428UL, 0x1b31UL, 0x1ba35UL, 0x6133UL, 0x1d95fUL, 0x6ebeUL, 0x800078c9UL, 0xd13eUL, 0xfd6UL, 0xcb5fUL},
    {0x5eb4UL, 0x7fff78f9UL, 0x96d8UL, 0x8c10UL, 0xffffbcd5UL, 0xf4edUL, 0x27daUL, 0xc112UL, 0x11a1bUL, 0x1dec0UL, 0x9880UL, 0x105cUL, 0xc4bdUL, 0xffffbe43UL, 0xffffcf61UL, 0xde66UL, 0xe4dUL, 0x39f8UL, 0xdeadd342UL, 0x7ffff81cUL, 0xb943UL, 0x845UL, 0x7fff7df4UL, 0xbddUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x8cf9c3fdUL, 0x842ae883UL, 0x644f6c54UL, 0x2a2338eUL, 0xb5af2a1fUL, 0xe81467fcUL, 0xd03d2db3UL, 0xd49fb372UL, 0x60d955dbUL, 0x6a20c650UL, 0xd8ccc9b9UL, 0xc7469c18UL, 0x95c46e46UL, 0xfd58d651UL, 0xf8c687baUL, 0x983755eaUL, 0xf0fae391UL, 0x840badabUL, 0xd41c6587UL, 0x6786fd0cUL, 0x7b584ad0UL, 0x148fb5c7UL, 0xa4808a4cUL, 0x9b7941d6UL, 0x10a5737bUL, 0x9beef7baUL, 0x2b1c78e3UL, 0x9e028776UL, 0xb9dab55UL, 0xf08b62edUL, 0xe81c2e3eUL, 0xa601ed08UL, 0xd66004f9UL, 0x9e4403c8UL, 0x143088ddUL, 0x1fb75656UL, 0x65b1c4e3UL, 0x44f174edUL, 0xe6398b53UL, 0x8df395ffUL, 0x6f34faaeUL, 0x7ceb7256UL, 0xb4443beeUL, 0xa417266eUL, 0xb03c4073UL, 0xda8f5226UL, 0xc42c655fUL, 0x7f208193UL},
    {0x2dece012UL, 0x35c7c9f4UL, 0x79834c39UL, 0x18e86cc4UL, 0xe8d8a229UL, 0xb9a23e2eUL, 0x17b12ea0UL, 0xeb404d27UL, 0xe9092205UL, 0xa174095cUL, 0x99dac617UL, 0xb5e10b83UL, 0xbfbbdfe3UL, 0x52b196c9UL, 0x72b3550dUL, 0xe790eaa0UL, 0xe4e7983bUL, 0x98cdec88UL, 0x7d203f0eUL, 0xcd4dfac9UL, 0x2356cb07UL, 0x71aedf83UL, 0xf587fdedUL, 0xb7bf94d4UL, 0xa4adfc3aUL, 0x8b98299aUL, 0x5a659d79UL, 0xcda62043UL, 0xe3f2c52cUL, 0x613327a9UL, 0xc67c1a8aUL, 0xb10895abUL, 0xe1cba9e0UL, 0x75e5c43eUL, 0x657dd246UL, 0x2aca84d9UL, 0xa01cbaa5UL, 0x29b61efaUL, 0x70f5450dUL, 0x4161e7c1UL, 0x1da7a2acUL, 0xe66fc54UL, 0xbbfd0eb8UL, 0xa810edd0UL, 0x5bd11cd0UL, 0xe9809cccUL, 0xccd66051UL, 0xe4e6fe3aUL},
    {0x1f416d7dUL, 0x930207feUL, 0x74cb58f0UL, 0x9394d089UL, 0xac7a98a3UL, 0x848699efUL, 0x1ba698a8UL, 0xacc3680cUL, 0x840de55UL, 0x5db629c6UL, 0xb9ffc7d0UL, 0xdeaf342fUL, 0xca14c9d6UL, 0x4236b571UL, 0x52624a7dUL, 0x10ff8e5cUL, 0xbacf9d86UL, 0x30480d6aUL, 0x5bd1084dUL, 0xd30831edUL, 0xe8a7181bUL, 0xb8d67d0cUL, 0x2d59a239UL, 0x22e0a23cUL, 0x580f64cfUL, 0x97da04e8UL, 0x8822bbfaUL, 0x8c658735UL, 0xf9aa83d2UL, 0x3d680e1UL, 0x7d1f5c36UL, 0xa88bba50UL, 0xb8c0a230UL, 0xcfa8cc10UL, 0xee2954adUL, 0xa0636261UL, 0x6f3c6a8aUL, 0xf09499c3UL, 0xa2818bdcUL, 0x7bb207fdUL, 0xfcf6dff6UL, 0x4bcefb4fUL, 0x1d8744a0UL, 0x9ecd462eUL, 0xc7d8239dUL, 0xd123a31cUL, 0x7924d02eUL, 0x8d8ced61UL},
    {0x4fbc26d1UL, 0x128601cUL, 0x6c7ae39aUL, 0x280e86fdUL, 0xab00e2cfUL, 0x33853013UL, 0x8bb80411UL, 0xddc9e97aUL, 0x6e5f2d55UL, 0xa22a058bUL, 0x17826694UL, 0x97ce8e26UL, 0xc4ae11f4UL, 0x4ca6a921UL, 0x3ad41764UL, 0xf3f88562UL, 0xd3c910b9UL, 0x5adb9f6dUL, 0xd99228e1UL, 0x81ea14cfUL, 0x7d0a8475UL, 0xe765f145UL, 0x8ef80122UL, 0x317bc0f9UL, 0x7aba0c4dUL, 0xe5ee331bUL, 0x14d735a2UL, 0xdd80682aUL, 0x9b8fd06aUL, 0x5f2d5172UL, 0x4e65cef1UL, 0x8c9625a0UL, 0x84826404UL, 0x50256cfcUL, 0xe5d4eba0UL, 0xf2f45e6eUL, 0x9bb57ef2UL, 0x4a1bccb6UL, 0x9d19e025UL, 0xb0f4bd27UL, 0xf789e253UL, 0xf7061a4eUL, 0x8c7f6ff5UL, 0x62d3a049UL, 0x7bfa573eUL, 0xbc5ac475UL, 0xaa1ae400UL, 0x54fcf130UL},
};

static signed char f7(long a0, unsigned short a1, long a2);

static signed char f7(long a0, unsigned short a1, long a2)
{
    unsigned long v0 = 01;
    signed char v3 = 07;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        t_u8[((unsigned short)(g_s32[0]) - 00) & 3] = (unsigned char)((g_u32[2]) ? 0 : (00 << ((v3) & 31)));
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
        fz_res[j * 8 + 7] = (unsigned long)f7((long)fz_in[j][21], (unsigned short)fz_in[j][22], (long)fz_in[j][23]);
        fz_emp[j * 8 + 7] = fz_empreinte();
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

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
    {0x1d3dUL, 0x1702eUL, 0x7fff6320UL, 0x6149UL, 0x1486eUL, 0x9234UL, 0x481cUL, 0x80004d34UL, 0x41c6UL, 0x1b1aUL, 0x7fff2876UL, 0x6fb3UL, 0x161aaUL, 0xce95UL, 0x405aUL, 0x1caddUL, 0x5f81UL, 0xbea2UL, 0x7ffffc39UL, 0xc21bUL, 0xffff5157UL, 0xa2bdUL, 0x1c78UL, 0xdead814eUL},
    {0x740dUL, 0xdead900bUL, 0x15edUL, 0x69c7UL, 0xf742UL, 0xc936UL, 0xfd9bUL, 0x6a93UL, 0x3eb3UL, 0xfa26UL, 0x52bfUL, 0x4a6dUL, 0x367cUL, 0xb447UL, 0x9417UL, 0x5811UL, 0x37f4UL, 0xadd9UL, 0x2256UL, 0xf6ccUL, 0x10a31UL, 0xffffe057UL, 0x4fd3UL, 0xfffffe3cUL},
    {0x1b837UL, 0xbaf1UL, 0x4aa1UL, 0x1ab73UL, 0xdead87e9UL, 0xb2ffUL, 0xf63bUL, 0xffffad57UL, 0xffff7814UL, 0x5e3fUL, 0x15b66UL, 0x516bUL, 0xb2afUL, 0x786UL, 0x4848UL, 0xffff668cUL, 0xdfcUL, 0x7ca2UL, 0xd403UL, 0x9cf0UL, 0x43ceUL, 0xaf03UL, 0x3c68UL, 0x7fff3f37UL},
    {0x47c1UL, 0x2f9bUL, 0x56adUL, 0x199aeUL, 0x4ce7UL, 0xdead7f2aUL, 0x88aUL, 0x19259UL, 0x1242dUL, 0x18774UL, 0xe39eUL, 0xa6f9UL, 0xa6bcUL, 0xc9d8UL, 0xeaefUL, 0xc9afUL, 0x8f7bUL, 0x8000c198UL, 0xffffbd50UL, 0xffff4bf5UL, 0x83f4UL, 0xe648UL, 0x28caUL, 0x8ea4UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x84c6cfa7UL, 0xe0ec3d83UL, 0x6ca4f2a6UL, 0xc1b07325UL, 0xb9d5ec6dUL, 0x3688f254UL, 0xc5db33e4UL, 0x3d0bc5e9UL, 0x9fa7bec7UL, 0x3ec110bUL, 0xaa7d368fUL, 0xfd9ff5cfUL, 0x85c59620UL, 0xd131ee0UL, 0x1e0604d3UL, 0x8b8df065UL, 0xa615da31UL, 0xd6ce6d95UL, 0xea221bd2UL, 0x35c2c26bUL, 0x863d22c8UL, 0x159e873eUL, 0x3aef0164UL, 0x1e08f2f5UL, 0xb2a1f568UL, 0x61d45686UL, 0x4c8d3e16UL, 0x3a1affb4UL, 0xd04e08f6UL, 0xd1f7ab0cUL, 0xc2f6674cUL, 0x5c95d0cUL, 0xa6e99939UL, 0x1db0f88UL, 0xbec556e6UL, 0x587b11a1UL, 0x445653dfUL, 0x721e801aUL, 0xfee1e405UL, 0xc42380e8UL, 0xd1561f66UL, 0xbbbf530UL, 0x96218005UL, 0x82411edaUL, 0x2ef4d3e3UL, 0x24027245UL, 0xf52a2f1bUL, 0x2a2ea19fUL},
    {0x3b6c5356UL, 0xd5b52612UL, 0x7381d14dUL, 0xe765f90aUL, 0x1ec2faf3UL, 0x49aa028cUL, 0xd46032fbUL, 0x78fb96ffUL, 0xc5d310fbUL, 0x24c370e1UL, 0xd72ffc16UL, 0xcc03f2c0UL, 0xf0ec57UL, 0x82e638cfUL, 0x9ee363c2UL, 0xa5146c8cUL, 0xbf3f2e41UL, 0xa5d7613bUL, 0x9ffc6cbeUL, 0xe1d1e7f5UL, 0xfd708ae4UL, 0x62c4489eUL, 0xd7f2b462UL, 0xa19afef9UL, 0xfe90014fUL, 0x3394b256UL, 0xa1a760c4UL, 0x4815624eUL, 0x99e1bfccUL, 0x28f9b51cUL, 0x86c900eUL, 0xebbd1387UL, 0xb8641a7UL, 0x17ede83dUL, 0x7efeff06UL, 0x236ddce1UL, 0x4ab6a6e5UL, 0xf795efc8UL, 0xb3e9b56fUL, 0x7db4228UL, 0x50280ec8UL, 0x5c7707b6UL, 0x2bf3f3f2UL, 0x3db9e969UL, 0xd98de5cbUL, 0x57556e2fUL, 0x384a0da6UL, 0x2597c049UL},
    {0xfc8e297UL, 0x981b9b05UL, 0x72a9ac7bUL, 0x1c836e78UL, 0x8f072d29UL, 0x93b163a9UL, 0x817a9913UL, 0x264e78a1UL, 0xcfae59b1UL, 0xacc34014UL, 0x6788174cUL, 0x9f75edf2UL, 0xc9198a33UL, 0x801f9cdUL, 0x2d98a91aUL, 0x85bf76b6UL, 0xf40c092dUL, 0x31ba623dUL, 0x56436918UL, 0x9ac98514UL, 0xc1668540UL, 0xc2256d13UL, 0xb5fff53dUL, 0x8e093477UL, 0x6d1ca792UL, 0x9efd5587UL, 0xa632ae47UL, 0x6cc4f56cUL, 0xd8adc6a0UL, 0xe6a54f83UL, 0xb7d84de7UL, 0x3d76137UL, 0xa23b58c4UL, 0xef8934e5UL, 0x967fa0ceUL, 0x7397c4e4UL, 0x29dea2fUL, 0x9a25cce3UL, 0x79b8fa14UL, 0xb9cd23d5UL, 0x38cb7d10UL, 0x140bbc18UL, 0xac85890aUL, 0xd94b09ccUL, 0x699b7a47UL, 0x5c4ca5d4UL, 0xb58a014eUL, 0xf85fd258UL},
    {0x895e21faUL, 0x5eddf7bcUL, 0xb233c126UL, 0x6a6a86c1UL, 0xf5ca30f7UL, 0x56454f0aUL, 0x495a0014UL, 0xf67fbaf0UL, 0x754f9fedUL, 0x40cb6f45UL, 0x5c393bacUL, 0x440a47d4UL, 0xc7a74c8eUL, 0xdcd1b6d6UL, 0x2119e460UL, 0x991c66eeUL, 0x6f081a75UL, 0x53593130UL, 0xa7da8a90UL, 0xb97221b7UL, 0x11643952UL, 0x8d10be44UL, 0x8ca1f504UL, 0x1dbbe2b1UL, 0xae93903dUL, 0xb3609804UL, 0xe64d3409UL, 0x7b5344fcUL, 0x3cbf4199UL, 0x4f1f9aa1UL, 0x3e33dc59UL, 0x765d4f46UL, 0x64e4d574UL, 0x740b416eUL, 0xe6f756dbUL, 0x4590c454UL, 0x95f5c555UL, 0xf5fce6efUL, 0xabe88716UL, 0x50ebf8ceUL, 0x4e3389c7UL, 0xa47e804aUL, 0xbbb71562UL, 0x86ddbdc6UL, 0x96072f60UL, 0x37092e9fUL, 0x8a0f98b6UL, 0x8baa3f94UL},
};

static unsigned short f3(unsigned long a0, unsigned long a1, unsigned short a2);

static unsigned short f3(unsigned long a0, unsigned long a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)0x7fffffffUL;
    signed char v1 = 02;
    unsigned char v2 = (unsigned char)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (1) {
        if (01 & (unsigned char)(t_s8[0 & 3])) {
            if ((short)(0, t_u16[0 & 3], v2) < (long)(0x8000U)) v1 = 1; else v1 = 0;
            if ((unsigned short)(0, v2, t_u16[1 & 3]) >= 0x10000L) v1 += 2;
            if ((short)(0, v2, g_s16[1 & 3]) > (long)-40000L) v1 += 4;
            g_u32[1] = (unsigned long)((v1) & 7);
        } else {
        }
    } else {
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
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (unsigned long)fz_in[j][10], (unsigned short)fz_in[j][11]);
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

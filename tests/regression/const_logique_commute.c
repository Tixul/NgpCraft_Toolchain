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
    {0x3434UL, 0x13efdUL, 0xdf9dUL, 0x9d56UL, 0x13798UL, 0xb15fUL, 0x1197dUL, 0x7fff2306UL, 0x49d6UL, 0x7fffdd0aUL, 0x7fff50b9UL, 0xa35UL, 0x1537UL, 0x7559UL, 0x38edUL, 0x8c5cUL, 0x99d0UL, 0x19b51UL, 0xffff8cf9UL, 0x80000ac2UL, 0xc5a6UL, 0x8000f2e0UL, 0xa220UL, 0x10a8UL},
    {0x3c66UL, 0xe355UL, 0x7fffa0a5UL, 0x1dfdfUL, 0xabd7UL, 0x8701UL, 0x1716UL, 0x50a9UL, 0x8f82UL, 0x1d14UL, 0xdd91UL, 0xd528UL, 0x56cdUL, 0x7fffb066UL, 0xdeadca53UL, 0xa7d8UL, 0xefadUL, 0x8809UL, 0x305UL, 0x9ce5UL, 0xfd4bUL, 0xffa6UL, 0x2d59UL, 0x19b1fUL},
    {0x1dc2bUL, 0xf21dUL, 0x2d90UL, 0x4713UL, 0x12d23UL, 0x2aUL, 0x5ecaUL, 0xb3b3UL, 0x9028UL, 0x482UL, 0xd5d9UL, 0xffff3784UL, 0x18448UL, 0x98aaUL, 0x8393UL, 0xc921UL, 0x1007UL, 0x23a1UL, 0x634UL, 0xa88fUL, 0xdd2dUL, 0x18297UL, 0xe76eUL, 0x78d7UL},
    {0x1b048UL, 0x44b5UL, 0x84cfUL, 0xfab5UL, 0x1dd8UL, 0xfffff415UL, 0xe977UL, 0x7ffff601UL, 0xbef9UL, 0xcab0UL, 0xffff60ceUL, 0xf54cUL, 0x8000eed8UL, 0xa5a8UL, 0x7fff2e87UL, 0xf0fUL, 0x1bfeeUL, 0x1ed4eUL, 0xbc37UL, 0xe5aaUL, 0xdeadf7aeUL, 0x8088UL, 0x22acUL, 0xf401UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x1fa83b47UL, 0x25bd60e4UL, 0xcdf2e89dUL, 0xb5042032UL, 0x1f54f04fUL, 0xd8525df1UL, 0x8398a7f3UL, 0x34e032f3UL, 0x173e41dcUL, 0x26805568UL, 0x471603d6UL, 0xf8153e32UL, 0xa6abd12UL, 0xa419f22eUL, 0xcbd0f2f1UL, 0x197abde9UL, 0x54c817fdUL, 0xc4475376UL, 0xa72b7b02UL, 0xf8f85124UL, 0xfa54b755UL, 0xa2c66ee1UL, 0x868daf4bUL, 0x30c9e963UL, 0x42fa830aUL, 0xbd37ae4eUL, 0x845c1028UL, 0x384dd5cUL, 0x5e29a8b5UL, 0xb97bfb6cUL, 0x9559b048UL, 0x35d13ebeUL, 0xacd4f05aUL, 0x656751f5UL, 0xe47d53b4UL, 0x9f19fdd1UL, 0xe041880bUL, 0x30965913UL, 0xaa3e87a7UL, 0x27324968UL, 0x75412b19UL, 0x2087b876UL, 0x9e3f5812UL, 0xe1b3d6dfUL, 0x35160ea6UL, 0x54998b73UL, 0x19a6b34bUL, 0x11fc75daUL},
    {0x1ab7a89UL, 0xbfd2f3a0UL, 0xf7712c68UL, 0x14465e47UL, 0x55c0549dUL, 0x82ea2f82UL, 0x8040690UL, 0x110cda88UL, 0xff5cb78bUL, 0x7ffd5de4UL, 0x162577fUL, 0x441076c5UL, 0xf10e2f03UL, 0xc272ca56UL, 0x6ecb0e16UL, 0x3aba69d7UL, 0xa671aff6UL, 0xcd096938UL, 0xe9b3d71dUL, 0xbbe3aa62UL, 0x85996121UL, 0x2827f7c3UL, 0x5b809326UL, 0xf9c067ebUL, 0x5258b8bcUL, 0x7259751UL, 0x11eefe9fUL, 0x3faff475UL, 0xda940a6fUL, 0x9e4a910eUL, 0x7d3367f6UL, 0xa1f817f5UL, 0x2af0b561UL, 0x3ff00b7fUL, 0x2fc4bc15UL, 0x17440dd9UL, 0x5311a8bUL, 0xe3fbfca6UL, 0x4fe186b9UL, 0x5be1ae1fUL, 0x99921a93UL, 0x33de0922UL, 0xb9157a2aUL, 0x3543f33UL, 0x871f3aeaUL, 0x217a61ceUL, 0x2308222UL, 0x134d7059UL},
    {0x433ccafdUL, 0xaf650e97UL, 0x21759584UL, 0xc865b97UL, 0x74512481UL, 0xf8659ffaUL, 0xedd6b42UL, 0xca68219fUL, 0x76c07cc9UL, 0x6bc47925UL, 0xfbab4eb2UL, 0x985173c3UL, 0x81ba2bc0UL, 0x57b70e31UL, 0x6d94260cUL, 0x556afda0UL, 0x6460737bUL, 0x80c68d37UL, 0x979334e7UL, 0xc2d3996cUL, 0x1eee1d0cUL, 0x9d84cff9UL, 0xa30fcae4UL, 0xaacdb8c9UL, 0xc2367bf3UL, 0x49b7780fUL, 0x7ba181adUL, 0xe6d57b86UL, 0x67982bf0UL, 0xd23dbdf0UL, 0x8cdcc26aUL, 0xb92f0c91UL, 0x7cba90a4UL, 0x9df90dc3UL, 0x143439a2UL, 0xdc506c28UL, 0xd4dfe37eUL, 0x4c8aada9UL, 0x794a61f6UL, 0x35b3b273UL, 0x5e2733e2UL, 0x9d1e571fUL, 0xa793580aUL, 0x2123c5afUL, 0xffe73ef1UL, 0x484f5d92UL, 0x54e123UL, 0xf76a274cUL},
    {0x76387f90UL, 0xf77e2048UL, 0xa600bbd4UL, 0x7cbe170dUL, 0xfd7e2ebUL, 0x797d7dfdUL, 0x9997c821UL, 0xad52126UL, 0xfe9b8efaUL, 0xfeee1fc4UL, 0x4eef4d96UL, 0xa5be3579UL, 0x9377f420UL, 0xecb00d92UL, 0xe47b4d88UL, 0x14013146UL, 0xd1c42b2dUL, 0xe616a164UL, 0xae0dca84UL, 0x67631166UL, 0xea6fd523UL, 0x28b20bb0UL, 0xf8cc5343UL, 0x3be4b777UL, 0x515927cdUL, 0x4f94ffbdUL, 0xe99d6739UL, 0x1b31832fUL, 0xeba6385dUL, 0x4a41fc0bUL, 0x32955703UL, 0xde532b36UL, 0xdc783e25UL, 0xf4aa4168UL, 0xd593ece5UL, 0x4b526590UL, 0x2f09bb4aUL, 0xd5a59194UL, 0xf1435dbcUL, 0x2e4a804dUL, 0x84ac4ac3UL, 0xd2800f1bUL, 0xba565132UL, 0x583b5219UL, 0xfc9e4bbdUL, 0xc4332eaUL, 0xa0138495UL, 0x4f94a755UL},
};

static unsigned short f0(long a0, long a1, short a2);
static unsigned char f5(unsigned short a0, short a1, signed char a2);

static unsigned short f0(long a0, long a1, short a2)
{
    unsigned char i1, i2, i3, i4;
    t_u32[0 & 3] = (unsigned long)(00 - (unsigned short)((unsigned char)((3) || (t_s8[(2) & 3])) * (unsigned char)((unsigned char)(a0) * (unsigned char)(t_u8[(5) & 3]))));
    (*p_u32) = (unsigned long)(0);
    return (unsigned short)(0);
}

static unsigned char f5(unsigned short a0, short a1, signed char a2)
{
    unsigned char v2 = 032767;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        p_u32 = &t_u32[1 & 3];
    }
    return (unsigned char)(f0(v2, 2, t_s16[0 & 3]));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (long)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned short)fz_in[j][15], (short)fz_in[j][16], (signed char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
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

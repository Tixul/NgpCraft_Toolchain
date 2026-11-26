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
    {0x16ee7UL, 0x974UL, 0xe34aUL, 0xf4daUL, 0x1e300UL, 0xe7e1UL, 0x5a30UL, 0xc3d9UL, 0x9647UL, 0xdead73d7UL, 0xc38eUL, 0xef22UL, 0x8a09UL, 0x80005494UL, 0xffffc136UL, 0x131fUL, 0xa532UL, 0x48d4UL, 0xa6f2UL, 0xffff20f4UL, 0xdeadba17UL, 0x13ec2UL, 0x800036deUL, 0x7fffa1caUL},
    {0xcc25UL, 0x6862UL, 0x54f4UL, 0x7017UL, 0x106ffUL, 0xdea6UL, 0xa989UL, 0x299fUL, 0x3099UL, 0xdeada670UL, 0x4ce0UL, 0xf888UL, 0x98f8UL, 0x11fUL, 0xdead2159UL, 0x9625UL, 0x6b1UL, 0xffffa6b7UL, 0xeb53UL, 0x978fUL, 0x5542UL, 0xc8fcUL, 0x5271UL, 0x867UL},
    {0xee25UL, 0xff71UL, 0x5f8bUL, 0xffffab58UL, 0x2c89UL, 0xffff27edUL, 0x7fff8bb0UL, 0xc632UL, 0xf608UL, 0x800012f1UL, 0x82f3UL, 0x1f705UL, 0x1f71cUL, 0xb3d5UL, 0xdead32a8UL, 0x7fff2908UL, 0x98c4UL, 0x1293UL, 0xc179UL, 0xcab8UL, 0x5f39UL, 0xf8edUL, 0xd2beUL, 0x80007f5dUL},
    {0x11cc7UL, 0x4178UL, 0xffff1745UL, 0x7fff2e20UL, 0x6478UL, 0x5c98UL, 0xe20aUL, 0x7fff2d2eUL, 0x5167UL, 0x97cUL, 0xfa2bUL, 0x42aaUL, 0x17d8eUL, 0x7d40UL, 0xc7ccUL, 0xf133UL, 0xc0b1UL, 0xc20bUL, 0x4fc3UL, 0x6046UL, 0xde14UL, 0x8000b4a8UL, 0x9d52UL, 0xa503UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x44bf32bfUL, 0xa8ce03b4UL, 0xbd412572UL, 0x5729cb49UL, 0xddfe05bfUL, 0x2c1d6349UL, 0xeef01148UL, 0x52f9294dUL, 0xd1ec9157UL, 0x7d9816cUL, 0xa7b8a66fUL, 0x8b55a423UL, 0xf35251c8UL, 0xc53ad033UL, 0x3a3dd3e7UL, 0x526ee93UL, 0x67ec5714UL, 0xb8b16785UL, 0x9e2ade0UL, 0x73c97041UL, 0x20460eb8UL, 0x6644f58aUL, 0xceac0a4bUL, 0x59db47beUL, 0x98d6b764UL, 0x5d6326c6UL, 0x33853b32UL, 0x747f6ffdUL, 0x636fcd32UL, 0xe761a9abUL, 0x3f6fd338UL, 0x9d82086eUL, 0x87c22f0cUL, 0xa501eb69UL, 0x7bda2da4UL, 0xcda59446UL, 0x4373311UL, 0x655c3530UL, 0x9de65c40UL, 0xe8d931faUL, 0xd9ffb810UL, 0x62f37716UL, 0x80845a79UL, 0x57f44cc8UL, 0x8a50c87aUL, 0xd2ee3812UL, 0xf773a575UL, 0x9f849140UL},
    {0xacda48UL, 0x16e18d5bUL, 0xf069f0b9UL, 0x1e7febb0UL, 0x46b8f575UL, 0xb4f53d4eUL, 0xaf93ec73UL, 0x2b44cf4bUL, 0xecbd9f8dUL, 0x1edafdf2UL, 0x1976d752UL, 0x2ddd72bbUL, 0x961c39c3UL, 0xc732dad7UL, 0x906fb2a7UL, 0xa16b32e7UL, 0xcf0752a3UL, 0xada5ace1UL, 0x1deebc94UL, 0xe144e267UL, 0xe455d870UL, 0x1345b2ccUL, 0xe52285e0UL, 0x11a99e88UL, 0x20b3dee2UL, 0x8d7a582fUL, 0x6248dd57UL, 0xc0d26cdeUL, 0x65d2524UL, 0x2a5e9eb7UL, 0xd2320c38UL, 0x8f9836d0UL, 0x633279f2UL, 0x8c007f51UL, 0x92eb7a6aUL, 0xb6652be6UL, 0x95d6ab77UL, 0x493d3257UL, 0x3dfb3de3UL, 0x2ffb9416UL, 0x22db04b2UL, 0xc18addc9UL, 0xebe339fdUL, 0xe64849cUL, 0xcfc905abUL, 0x6ad59c4bUL, 0xa84dc2c4UL, 0x1c7c747eUL},
    {0x2f7b35c3UL, 0xdb488950UL, 0xb201c3bcUL, 0xf9ee3009UL, 0xbda85aecUL, 0x8cc96bddUL, 0xf43e4ad1UL, 0xfb6dd6e9UL, 0x3c36dcfUL, 0xc6433893UL, 0x7500bb5aUL, 0xc03aae5UL, 0xa8f754a7UL, 0x5b946b5aUL, 0x1a9d911bUL, 0xa38579d7UL, 0x428c6f7eUL, 0xd82025d7UL, 0xfb057881UL, 0x3b13e302UL, 0xb9274204UL, 0x3db0f644UL, 0xb38dcaa4UL, 0x760413e6UL, 0x2535902aUL, 0x8213b8d8UL, 0x5216ad9bUL, 0x396550e5UL, 0x9b5210caUL, 0x99792f58UL, 0xd4de83caUL, 0xf4982237UL, 0x4bc081bbUL, 0x9c7add18UL, 0xf04bf676UL, 0xdea99dc7UL, 0xa34e6a12UL, 0x4711f4ceUL, 0x9ca96844UL, 0x5b1878d4UL, 0xb80aaf9bUL, 0xaaba8630UL, 0x5fc2572eUL, 0x2815df7UL, 0x5255868aUL, 0xeb536a09UL, 0x411e19e7UL, 0x2c437129UL},
    {0x2336ff7UL, 0x677a1acbUL, 0x3598de64UL, 0x8075ea9bUL, 0x933c1239UL, 0xd1a0ebb3UL, 0x3308cd2UL, 0x9a661e30UL, 0x509ee09cUL, 0x4c6ba007UL, 0x2cb49e52UL, 0xdf82593eUL, 0xe3dd679UL, 0x1da0dddeUL, 0x5c365e44UL, 0x369518a1UL, 0xf24d7862UL, 0xbc834aeeUL, 0xab1e3e8dUL, 0x3c55be7bUL, 0xae5f7afcUL, 0x7c2bbef1UL, 0xb4fbcf32UL, 0xaa3d525bUL, 0x5c22fa66UL, 0x771e7cdbUL, 0x658fa5d8UL, 0x96322947UL, 0x2a5c615aUL, 0x9389aa81UL, 0x30fff9b3UL, 0x45f6e2efUL, 0x23a758aUL, 0xbd7e5490UL, 0xaa970594UL, 0xa4ded722UL, 0xd93729d1UL, 0x6990c4d0UL, 0x155b8af8UL, 0xdbdb03f7UL, 0xeaab2183UL, 0x344c5c9aUL, 0x2cf00a8dUL, 0x9a1b8be9UL, 0xee09f84UL, 0x11109a48UL, 0xf182b2beUL, 0x6eabf0f3UL},
};

static long f3(unsigned long a0, short a1, signed char a2);
static long f7(unsigned char a0, signed char a1, unsigned long a2);

static long f3(unsigned long a0, short a1, signed char a2)
{
    long v1 = (long)0x12345UL;
    unsigned char i1, i2, i3, i4;
    return 10;
}

static long f7(unsigned char a0, signed char a1, unsigned long a2)
{
    unsigned char v0 = 07;
    long v1 = (long)0xffffU;
    unsigned short v2 = (unsigned short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (0) {
    } else {
        (void)f3(g_s32[2], a1, 0);
    }
    if (a0) {
        p_u32 = &t_u32[((unsigned short)(1) * (unsigned short)(v1)) & 3];
    } else {
    }
    return (long)(v0);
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
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (short)fz_in[j][10], (signed char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned char)fz_in[j][21], (signed char)fz_in[j][22], (unsigned long)fz_in[j][23]);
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

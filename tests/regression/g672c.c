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
    {0xf65bUL, 0x6c12UL, 0x9c34UL, 0x15d20UL, 0x2cd1UL, 0x353fUL, 0x800087e6UL, 0x62b2UL, 0xbcaeUL, 0x7fffd780UL, 0x1b2bcUL, 0x9709UL, 0x1991UL, 0xddceUL, 0x2d21UL, 0x4e2UL, 0xdead7d2bUL, 0x1fb12UL, 0x80001707UL, 0x1fd5cUL, 0xc6abUL, 0x862bUL, 0x3b07UL, 0x68c1UL},
    {0x841eUL, 0x9424UL, 0x9323UL, 0x8000bd7fUL, 0x7a56UL, 0x1219UL, 0x3fcaUL, 0xbb76UL, 0xffffb053UL, 0x21deUL, 0x7864UL, 0x52beUL, 0xf627UL, 0xffffd011UL, 0x4aa5UL, 0x1c211UL, 0x7fff342aUL, 0xdead5eaaUL, 0xfe3eUL, 0x4ce9UL, 0x818fUL, 0x840dUL, 0x2b4aUL, 0x1b048UL},
    {0x817bUL, 0xd02bUL, 0x60a4UL, 0x8000f770UL, 0x7fff52ccUL, 0x3623UL, 0xec67UL, 0x8155UL, 0xb621UL, 0xad3dUL, 0xa632UL, 0x777cUL, 0x2feeUL, 0x7027UL, 0x10cf4UL, 0x23e3UL, 0x17845UL, 0x15d2cUL, 0x575bUL, 0x10a28UL, 0xfdfdUL, 0x80002a75UL, 0x8c65UL, 0x1cc7eUL},
    {0x84bfUL, 0xe49fUL, 0x3a37UL, 0x6b42UL, 0xa53aUL, 0xdead8d49UL, 0x35e6UL, 0x5073UL, 0xd3eeUL, 0x1ac4UL, 0xdead97b9UL, 0x6105UL, 0x80fbUL, 0x4664UL, 0x4144UL, 0xffff0a04UL, 0x9ceUL, 0xdead27e2UL, 0xffffd45cUL, 0x142aUL, 0xdeadc47aUL, 0x16990UL, 0x11703UL, 0xb04bUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x6fc44aaeUL, 0xbcd2ea0aUL, 0xe910059UL, 0x838f864fUL, 0x6a3252b3UL, 0xdc849991UL, 0xa5141a64UL, 0x15b9cf90UL, 0xce44807UL, 0x6476e88eUL, 0x2e43543UL, 0x5d3f09dcUL, 0xb0a6b978UL, 0x837516b6UL, 0x4185cde1UL, 0x842c544dUL, 0x44ca18adUL, 0x92e81e45UL, 0xc6b0d41aUL, 0xfdbb2d1UL, 0x8f493a5dUL, 0x7cf3157aUL, 0x1db98b43UL, 0xe703919bUL, 0x4f202e27UL, 0x30c29efdUL, 0xbbcdf4faUL, 0x3bf96e6fUL, 0x5ba254e8UL, 0xf60b59e0UL, 0xe5827e8bUL, 0xf581b13fUL, 0x9dd4eb74UL, 0x75b0d404UL, 0x3aad9cefUL, 0xd359bbbbUL, 0xe900877aUL, 0x19b390c4UL, 0x393daa5bUL, 0x99e2290dUL, 0xdec7ec7dUL, 0xeed097c6UL, 0x9ab1a8eUL, 0xfbb30c08UL, 0x9a9dbfbeUL, 0x262c212eUL, 0x1f1de833UL, 0xe2daf81UL},
    {0xf113f908UL, 0xd8a64eeUL, 0xde1d25c9UL, 0xb769401UL, 0x9d7fb1a2UL, 0xb43737a7UL, 0xd9e39d90UL, 0x5da95b71UL, 0xe8e52754UL, 0xabf7de7cUL, 0x74bf8e28UL, 0xd817d274UL, 0xe51178dbUL, 0x24d0ff82UL, 0x6450e0cbUL, 0xc61eb03cUL, 0x418af619UL, 0x3eef090eUL, 0x83b1d9a4UL, 0x518e965UL, 0x38962e1fUL, 0x566e5fabUL, 0x2a0d29adUL, 0x185d05c6UL, 0x5b0b87b1UL, 0xb000a912UL, 0xfe27260bUL, 0x9a408950UL, 0xf7555415UL, 0x82923b59UL, 0x90eade0eUL, 0xcb4f5247UL, 0xcec5b2f3UL, 0x4f27541aUL, 0x52061f5cUL, 0x7a39d617UL, 0x5277f95dUL, 0x77ec544fUL, 0x7fa27a89UL, 0x59952386UL, 0xa152d57aUL, 0xf53a259dUL, 0x8937176eUL, 0x79311713UL, 0xf6ca875aUL, 0xda326d88UL, 0x40dea57fUL, 0x7d18b479UL},
    {0xad9ff912UL, 0x5cd0529fUL, 0x7bfe13a0UL, 0x64a4a80aUL, 0xf4f019d6UL, 0x470562a0UL, 0x2589e55dUL, 0x8210fc19UL, 0x768e16e2UL, 0x55b2aa08UL, 0x7d56e7a5UL, 0x4bafbc8fUL, 0x36399d35UL, 0x4f9c6eb4UL, 0x607897a0UL, 0x96318866UL, 0x16fce91aUL, 0xfed463bfUL, 0xd65c2b67UL, 0x707dabc0UL, 0x5933f3a3UL, 0x13eaf5d4UL, 0xc1d85130UL, 0x8a952defUL, 0x871ab723UL, 0x4077bf7dUL, 0xccd08f1UL, 0xd043791eUL, 0x33e79f2UL, 0x6204eb72UL, 0x5ecd35a1UL, 0xc169cae1UL, 0xb78a4005UL, 0x953bc544UL, 0x3f2a4851UL, 0xd004fdcaUL, 0xe894f335UL, 0x48344319UL, 0xba033455UL, 0x54a228c6UL, 0x1d1d3d26UL, 0x846e32bcUL, 0xb380041aUL, 0x244d2a87UL, 0xe6b07da2UL, 0x8bb16c54UL, 0x8cf5bda2UL, 0x7bda394bUL},
    {0xcec85f7cUL, 0xf9257096UL, 0x1ec92681UL, 0x83dc2a34UL, 0x1ce7a5ebUL, 0xf175c366UL, 0x9d7cec5fUL, 0x51eec655UL, 0xddc00314UL, 0x45314a70UL, 0x9c5dd9b5UL, 0x8b464e84UL, 0xa253d46eUL, 0xe152387fUL, 0x3c1af7c8UL, 0x495124b5UL, 0x41028660UL, 0x37cdb70cUL, 0x93a4183fUL, 0xc2773614UL, 0x50da958UL, 0xa4c223eUL, 0x57b4597UL, 0xb8619fdaUL, 0xfb2769e9UL, 0xdde157a5UL, 0x290126b1UL, 0xa1f1f301UL, 0xf66ca141UL, 0x66793313UL, 0x8495f48dUL, 0x27345b43UL, 0xbaeac1c9UL, 0xa9d9c70cUL, 0xd1a2a0b4UL, 0x485abcdaUL, 0x7e5b8fafUL, 0x8af51e14UL, 0xbed142e0UL, 0xda474718UL, 0xf45a5afbUL, 0x4e88ae91UL, 0x21f41f86UL, 0x27ecbb79UL, 0xe5b45918UL, 0xb2b6953eUL, 0xb29a8a71UL, 0x24493bb7UL},
};

static unsigned char f0(unsigned char a0, signed char a1, long a2);
static long f1(long a0, unsigned short a1, unsigned long a2);
static unsigned char f2(unsigned long a0, short a1, short a2);

static unsigned char f0(unsigned char a0, signed char a1, long a2)
{
    unsigned char i1, i2, i3, i4;
    return 00;
}

static long f1(long a0, unsigned short a1, unsigned long a2)
{
    long v0 = (long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned char f2(unsigned long a0, short a1, short a2)
{
    long v2 = 07;
    unsigned char i1, i2, i3, i4;
    g_s16[1] = (short)((unsigned short)((unsigned char)(f1(t_s16[(0) & 3], v2, g_u16[2])) - (unsigned char)(g_s8[3])) * (unsigned short)(01 % ((unsigned char)(g_s16[0]) | 1)));
    a1 = (short)((unsigned char)(f0(v2, g_s16[2], g_s32[0])) & (unsigned char)(f1(0, 0, 0)));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (signed char)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((long)fz_in[j][3], (unsigned short)fz_in[j][4], (unsigned long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (short)fz_in[j][7], (short)fz_in[j][8]);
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

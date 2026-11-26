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
    {0xdead558aUL, 0x3505UL, 0xf91aUL, 0x8000fb87UL, 0x8279UL, 0xe288UL, 0xcf23UL, 0x8ad2UL, 0x7382UL, 0x80dUL, 0x868cUL, 0xdead414aUL, 0x5670UL, 0x6c74UL, 0x78e6UL, 0x7fff6ef4UL, 0x5875UL, 0xf3faUL, 0xffffc932UL, 0x5b6fUL, 0xfc88UL, 0x2033UL, 0x61d8UL, 0x1e0e3UL},
    {0x477eUL, 0xc374UL, 0x16ff6UL, 0x1c8fUL, 0xa31cUL, 0x7ffff5d7UL, 0xc794UL, 0xfc17UL, 0x1ed85UL, 0xffff33adUL, 0xa28dUL, 0x1a5d0UL, 0x3526UL, 0x80004030UL, 0x1012UL, 0x80005d46UL, 0xdead156cUL, 0x1df11UL, 0xc24bUL, 0xa5f8UL, 0x5481UL, 0xffff4cc2UL, 0x16555UL, 0x49f6UL},
    {0x55a7UL, 0xffa1UL, 0x1d024UL, 0xf0dbUL, 0xdead16d9UL, 0xbb10UL, 0xfa72UL, 0x19485UL, 0xffffe335UL, 0x1baf0UL, 0x4552UL, 0x15d7UL, 0x878eUL, 0x2c7dUL, 0x7fff47a7UL, 0x2933UL, 0xe382UL, 0x1eb0bUL, 0x1ecc2UL, 0x8f16UL, 0x6f4fUL, 0x73dcUL, 0xfa7aUL, 0xc04bUL},
    {0x7fffd8acUL, 0x38dcUL, 0xdd72UL, 0x1cae7UL, 0x5db6UL, 0xf8c8UL, 0x19f63UL, 0xed8fUL, 0x9e83UL, 0x1a04UL, 0xaef2UL, 0x7316UL, 0xb332UL, 0xb0dfUL, 0x2224UL, 0x1bb25UL, 0xebc5UL, 0x1c1UL, 0xc283UL, 0xdead83f5UL, 0xdead88b8UL, 0x5baaUL, 0x8000dc25UL, 0xc74UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xfee6b98bUL, 0xc2e1bc7cUL, 0x41daee3fUL, 0x143d1b47UL, 0x27a9bbe8UL, 0x551ae4UL, 0xc9489891UL, 0xffa40a8bUL, 0x96f57860UL, 0x24df84aUL, 0x5e387274UL, 0x6510285cUL, 0xc3e76981UL, 0xb7187ad0UL, 0x77ffe99aUL, 0x6afa2e77UL, 0x4ece5da7UL, 0x5593aa30UL, 0xcbe615acUL, 0x6946f9fdUL, 0x3226310aUL, 0xebfb24f4UL, 0x624b3a33UL, 0x9dedc8d6UL, 0x360f8f5dUL, 0xd50957b2UL, 0xc0a3c8dfUL, 0x9445a682UL, 0x5cae0c5dUL, 0xa0e4f9b2UL, 0xa1b629b1UL, 0x2973448dUL, 0x3fd73dc9UL, 0x9910ad43UL, 0x8ad28904UL, 0x3aafbff1UL, 0x585048f0UL, 0x41226a20UL, 0xac85a3d8UL, 0x694dbd1dUL, 0xb5ee0d08UL, 0x3edf6597UL, 0x89f4037fUL, 0xf9d2fe81UL, 0x4746c830UL, 0xe0d1944dUL, 0xa6f106b9UL, 0xd68ee213UL},
    {0x3cab8d98UL, 0xd16fbb81UL, 0xc109deedUL, 0xb3a6aa12UL, 0x8b85090bUL, 0x28e25433UL, 0x6e99e24eUL, 0x1855e5c4UL, 0x95b473bcUL, 0xd916f2ffUL, 0xa449ec59UL, 0x82bcd190UL, 0xa1feb222UL, 0xf1f1dc22UL, 0xa608d089UL, 0x47f75d63UL, 0xe2b11350UL, 0x6cb3c508UL, 0xf22cbefaUL, 0x8df5ecUL, 0x28ceddcbUL, 0x8a40711UL, 0x1a30b790UL, 0x1407739cUL, 0xf323eda6UL, 0xfb5cb8c7UL, 0x394876d0UL, 0xc2fc4992UL, 0xdce3d4e6UL, 0x220f3eeUL, 0xf99ad9f5UL, 0xe97a1c74UL, 0x55488597UL, 0x5509d275UL, 0x854d96abUL, 0xe8a09b17UL, 0x7a1feb2cUL, 0x78aff6fUL, 0x2d7df763UL, 0x79b0edc9UL, 0x87c9b445UL, 0xbabe6347UL, 0x2ba52f9dUL, 0x96bccec1UL, 0x1b6f478bUL, 0xde664aeeUL, 0x600f269aUL, 0xf08e08e6UL},
    {0x58361f03UL, 0xe4a61e8fUL, 0x36a9b33fUL, 0xe4138227UL, 0x1984a50eUL, 0x1c4689a0UL, 0xc13079baUL, 0xeeaabaaeUL, 0xaed88073UL, 0x982d52b5UL, 0x28e8d13fUL, 0x9d23166dUL, 0xd31b17b7UL, 0xb0c80632UL, 0x4d875b01UL, 0x4fbcc99bUL, 0x3b18f92aUL, 0xf5d18131UL, 0x6af71c5eUL, 0x26affec8UL, 0x4b58fd97UL, 0x381a8f8fUL, 0x95d90ddeUL, 0xe1211388UL, 0xb6ef77c4UL, 0x8dc402a5UL, 0x606079fcUL, 0x741d7fbaUL, 0xf53eeac1UL, 0x3b07bd9cUL, 0xd0af51a7UL, 0x2616c2bbUL, 0x6c8a8328UL, 0x1aa457aaUL, 0x66a4db9eUL, 0x86c5f6d1UL, 0x46a6e8d5UL, 0xdbf4c38bUL, 0xae0a707cUL, 0x4775fe7aUL, 0xa32e19ccUL, 0x4c3578faUL, 0xaa760661UL, 0x763bd320UL, 0xfc498463UL, 0x76f48424UL, 0xdde44760UL, 0x964a5690UL},
    {0xa3f1d0eUL, 0x83f2582aUL, 0x5a2911fbUL, 0x547f70f5UL, 0x9e7a7b23UL, 0x5f53f172UL, 0x16300451UL, 0xa12614eeUL, 0xe8f4c67aUL, 0xd2309779UL, 0xd330d9b3UL, 0x31c34bffUL, 0x46bc2746UL, 0x3a588bfUL, 0x90eb8bb6UL, 0x7573d14cUL, 0x93855169UL, 0x2e1ee61UL, 0xa752ee56UL, 0xca21f1fbUL, 0x140611ebUL, 0x7485a831UL, 0xac78ddeaUL, 0x7d0b9d2bUL, 0x4d36f641UL, 0xe8888c5bUL, 0x6f2cf376UL, 0xcc8ec106UL, 0x19322d8bUL, 0x388fa0dfUL, 0x6f5df43bUL, 0xcace0d6dUL, 0x2b5d9d85UL, 0x268d864UL, 0x4b1b2e91UL, 0xf93ba4afUL, 0xa4b7a575UL, 0x833ce789UL, 0x8acc0bf8UL, 0x143d17c1UL, 0x7412eb85UL, 0x5d7120d0UL, 0xf6b1b7d1UL, 0x65166bf6UL, 0xbb15d239UL, 0xf6fd8156UL, 0x3fb04a6dUL, 0xc8f68a48UL},
};

static long f4(unsigned long a0, unsigned short a1, unsigned char a2);

static long f4(unsigned long a0, unsigned short a1, unsigned char a2)
{
    signed char v1 = (signed char)0x10000UL;
    signed char v2 = (signed char)0x80000000UL;
    short v3 = (short)0xffffU;
    unsigned char i1, i2, i3, i4;
    if ((unsigned short)(3) >> ((*p_u16) & 15)) {
    } else {
        t_s16[0 & 3] = (short)(00 <= (unsigned long)((long)(t_u32[1 & 3]) >> ((g_u32[0]) & 31)));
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
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (unsigned short)fz_in[j][13], (unsigned char)fz_in[j][14]);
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

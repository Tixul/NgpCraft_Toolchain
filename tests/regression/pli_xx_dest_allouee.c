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
    {0xdead0156UL, 0x7fff1b18UL, 0x12be9UL, 0x80001934UL, 0x11d90UL, 0x7767UL, 0xd0f8UL, 0xcf3cUL, 0x86b9UL, 0x3834UL, 0x973eUL, 0x2817UL, 0x8000fefdUL, 0xc4b1UL, 0xfd32UL, 0x5489UL, 0x6069UL, 0xbdd4UL, 0x8dfeUL, 0x401cUL, 0xc397UL, 0x7fff0e13UL, 0xc13cUL, 0x2f1fUL},
    {0xffff8174UL, 0x113b7UL, 0xec92UL, 0xa957UL, 0xffffd7f7UL, 0x4f71UL, 0xffffa302UL, 0x8065UL, 0x1798dUL, 0x38abUL, 0x5121UL, 0x8425UL, 0x12914UL, 0xffff94e3UL, 0xc850UL, 0x7fffefc6UL, 0x5a52UL, 0xa02bUL, 0xd666UL, 0xf3d4UL, 0xad54UL, 0xd8aUL, 0xdead5273UL, 0x6f23UL},
    {0x5d9dUL, 0xcb26UL, 0x5561UL, 0x1e421UL, 0xab7aUL, 0x91ccUL, 0xffff35a8UL, 0x7fffefcfUL, 0x1fe1bUL, 0x3134UL, 0xdead4281UL, 0x7fffd57aUL, 0xdead7d5aUL, 0x1f479UL, 0xeef8UL, 0xf2aeUL, 0x5a82UL, 0xdf5dUL, 0x899bUL, 0x96eaUL, 0x72cfUL, 0x6811UL, 0x92bfUL, 0xc007UL},
    {0xa1caUL, 0xffff0f9aUL, 0xe050UL, 0x1fd9bUL, 0x1ef77UL, 0x7bb4UL, 0x394fUL, 0x8b22UL, 0x63dUL, 0x2157UL, 0xefdeUL, 0x6d1aUL, 0xabcaUL, 0x9d59UL, 0x18b90UL, 0xb905UL, 0xff1eUL, 0xc085UL, 0x4494UL, 0xdeadeea1UL, 0x787aUL, 0x3952UL, 0xdeadebb8UL, 0xffff9315UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x5a63d93bUL, 0x3bc659feUL, 0x841ba011UL, 0x265fcf96UL, 0xa02202ffUL, 0xaa24a0eUL, 0xd573cf16UL, 0x1c07ce00UL, 0x42946b25UL, 0xc8bc4ba4UL, 0xf707f6c0UL, 0xedc3127cUL, 0x9b396b92UL, 0x44cd823UL, 0xd1524688UL, 0x1b8e34bdUL, 0xd2768caUL, 0x5c3d70ddUL, 0x40469766UL, 0xf600933aUL, 0x5062468bUL, 0x983ac1d9UL, 0xb65187d4UL, 0xda5dc4dcUL, 0x66a518fdUL, 0x30f16464UL, 0xec152122UL, 0x782a5c44UL, 0x1c7882d6UL, 0x897c10cfUL, 0x77d01a8eUL, 0x42a2666eUL, 0x5e20a0ecUL, 0xc237f2f4UL, 0xe475b9e8UL, 0xffb31f99UL, 0x485815e3UL, 0x288c1e39UL, 0x57e844c7UL, 0x171654b3UL, 0xd4794c89UL, 0xd15c225UL, 0xa1547db7UL, 0xa229a477UL, 0xdfddcaecUL, 0xd911599fUL, 0x93040cc0UL, 0x697cfa19UL},
    {0x24ba623UL, 0x20e13ff3UL, 0x662f01e2UL, 0xf42b03cfUL, 0x7b1c1c43UL, 0xfa23dc46UL, 0x75dd5bcbUL, 0xc176bfbdUL, 0xd09a438aUL, 0xe78c1374UL, 0x298e943fUL, 0x8dd3286aUL, 0xcb0f0256UL, 0xb6eed57dUL, 0x7f26ddffUL, 0x9f7e3f1bUL, 0x4b764ad9UL, 0x80a5f68dUL, 0x32bd8a37UL, 0x1426cd4cUL, 0x20a70787UL, 0xf22b8fc1UL, 0x6b54431UL, 0x66f2d9bUL, 0x8d51b3bfUL, 0x60c7bd73UL, 0xfc30d6ccUL, 0x45a53a82UL, 0x5cef1bfdUL, 0x1171c35UL, 0x6e85ca57UL, 0xe04f8145UL, 0xa19ed824UL, 0xddfb1e2aUL, 0xfd55d109UL, 0x83194306UL, 0x24fcf65bUL, 0xbbff2c2fUL, 0xae644f5aUL, 0x18560f4eUL, 0xb00095f9UL, 0xf6b6197fUL, 0xf2cceffdUL, 0x95fef156UL, 0x62faf988UL, 0x1a6d368bUL, 0x435df6a5UL, 0xae135e4bUL},
    {0xb4b7b779UL, 0xf950552bUL, 0x8d8c5bf9UL, 0x6efa0548UL, 0x5904da46UL, 0x583763cbUL, 0xaa475640UL, 0xd5579c53UL, 0x39575d79UL, 0x5cd5a619UL, 0x46c7bdefUL, 0x11e6ec81UL, 0xe6c47f5cUL, 0x3e5e49dfUL, 0xbd584ca1UL, 0xe882bc38UL, 0x26ccda1cUL, 0x53eabdf2UL, 0x9679ce67UL, 0x2423f211UL, 0xe25effe6UL, 0x991b84a4UL, 0x1e73dc56UL, 0x7d0cbfa3UL, 0x572adbefUL, 0xe4f05635UL, 0x8a90d4f9UL, 0x3a8dd8aUL, 0x3407aef6UL, 0x27732771UL, 0x5db6d1fUL, 0xc24ea631UL, 0x7b1314e4UL, 0x1be043cbUL, 0x5e33e9eeUL, 0xa25a866dUL, 0xa23452a4UL, 0x51ebe274UL, 0x80ee2283UL, 0x94f70165UL, 0xb9ebe4d2UL, 0xf95f581aUL, 0xeed2f16fUL, 0x21ba3e5dUL, 0xc2280d19UL, 0x85549d6fUL, 0x3743b69cUL, 0x25e4f5feUL},
    {0xdc1d93e6UL, 0x1df3cd39UL, 0xc29d27b1UL, 0x1a27a4b0UL, 0x82f4fdb8UL, 0xb068a978UL, 0xa91f7bdfUL, 0x172edf21UL, 0x540726ecUL, 0x6c82743aUL, 0x23d11d19UL, 0xf925a79dUL, 0xeafd49f9UL, 0x39ae51efUL, 0xa200d68dUL, 0x7135c129UL, 0x2dafa81cUL, 0x208e70eeUL, 0xa66244a4UL, 0xd3050cd7UL, 0x4d63defaUL, 0xee5b482UL, 0x84aec7b3UL, 0xdd0a65ccUL, 0xb06420aeUL, 0xb1d8c8f2UL, 0x4a7bc8fbUL, 0x4c158072UL, 0x211ce579UL, 0xea8e167fUL, 0x7674df8bUL, 0x730b6406UL, 0x7a43da62UL, 0xcd7eeffcUL, 0x21c6c385UL, 0x881e1b7dUL, 0x7fd4e401UL, 0x8cc4dfaUL, 0x5669d059UL, 0xf24534f4UL, 0x6f80c389UL, 0x9d6cb12fUL, 0x305786bUL, 0x3b571879UL, 0x59b5eb90UL, 0x6e4c6c19UL, 0xd8bb381bUL, 0xee39f653UL},
};

static long f5(unsigned long a0, unsigned long a1, signed char a2);
static short f7(long a0, signed char a1, unsigned long a2);

static long f5(unsigned long a0, unsigned long a1, signed char a2)
{
    unsigned char v2 = (unsigned char)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    if (0) {
    } else {
        g_s16[3] = (short)(a2);
    }
    return (long)(3);
}

static short f7(long a0, signed char a1, unsigned long a2)
{
    unsigned char i1, i2, i3, i4;
    (void)f5(0, 0, ((unsigned long)(a2) - (unsigned long)(a2)));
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
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned long)fz_in[j][15], (unsigned long)fz_in[j][16], (signed char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((long)fz_in[j][21], (signed char)fz_in[j][22], (unsigned long)fz_in[j][23]);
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

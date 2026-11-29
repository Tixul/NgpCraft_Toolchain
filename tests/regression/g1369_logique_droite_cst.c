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
    {0x7fffb1a2UL, 0x7322UL, 0x2061UL, 0xe276UL, 0x1df0UL, 0x818aUL, 0x80002a24UL, 0x2777UL, 0xc550UL, 0xb645UL, 0x67afUL, 0x2d56UL, 0x6d0aUL, 0xd4b1UL, 0x7fffea3eUL, 0x7e6eUL, 0xe59dUL, 0xf87eUL, 0x4589UL, 0xc0b9UL, 0xb0c6UL, 0x8e10UL, 0x685eUL, 0x1f970UL},
    {0x4b4bUL, 0x930cUL, 0x485UL, 0xd89eUL, 0x8a4cUL, 0xf2e4UL, 0x7ffff93eUL, 0xdead4952UL, 0x4293UL, 0x800098e1UL, 0xffff6e6cUL, 0x6694UL, 0xb6c8UL, 0x9515UL, 0x5dffUL, 0x5f8dUL, 0xdead1231UL, 0xb4b1UL, 0x9dceUL, 0x5266UL, 0x5b6dUL, 0xe6daUL, 0xc806UL, 0x6510UL},
    {0x70a1UL, 0xa235UL, 0x9c1UL, 0x20ebUL, 0x7fd2UL, 0xffffc5e9UL, 0x243aUL, 0x6a1dUL, 0xfd17UL, 0x18b98UL, 0x7bd0UL, 0x327bUL, 0xe314UL, 0x46a8UL, 0x8000667bUL, 0xd3aeUL, 0xa87fUL, 0xdead35d1UL, 0xc6ecUL, 0xefe4UL, 0xdfebUL, 0x85bcUL, 0x8000a5c9UL, 0xc18bUL},
    {0xfbd3UL, 0xdd3dUL, 0xcbf5UL, 0x1e81UL, 0xffff917fUL, 0x16563UL, 0xabdfUL, 0x3438UL, 0x2aa2UL, 0xb183UL, 0x1773eUL, 0xdeadccd5UL, 0x7fffe16eUL, 0xa22dUL, 0x8cbcUL, 0xb699UL, 0xdd2eUL, 0xdead9fa7UL, 0x1e0ceUL, 0xffff218cUL, 0xa2c4UL, 0x1f45fUL, 0x4b71UL, 0xd53UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x3aff99c6UL, 0x3965d754UL, 0xea647ebcUL, 0x8a0f175bUL, 0xbbfda42dUL, 0x3e53dd08UL, 0x93e2868dUL, 0xca8e20e9UL, 0x2e80aca4UL, 0x82cf9579UL, 0x9046361bUL, 0x87110b09UL, 0x359cc4c5UL, 0xd622fe1UL, 0x7c9a83c4UL, 0x157f4ea3UL, 0x24bb825cUL, 0x3eea9983UL, 0xf4b57286UL, 0xd5e3f126UL, 0x9def67d8UL, 0x8665f36UL, 0x6f6ebef6UL, 0x4b1e44adUL, 0xa3a870dcUL, 0x252322e1UL, 0x684726e9UL, 0xe6751347UL, 0xa4d5f634UL, 0x9a4d071bUL, 0xb4502ba3UL, 0xaa2e374bUL, 0xf666c332UL, 0x92a8df25UL, 0x651900edUL, 0xd7f66e3UL, 0x72bd23d5UL, 0x67e18464UL, 0xc3148e06UL, 0x68b3f97eUL, 0x7bdd91aeUL, 0x7c2ad334UL, 0x31195181UL, 0x214e2952UL, 0x9eeb31afUL, 0x4cfd2267UL, 0x6cfd0fa5UL, 0xc454b22UL},
    {0xc0ee5a00UL, 0xc15f9235UL, 0xac92af84UL, 0x98d8671cUL, 0x49641632UL, 0x87c3c4f5UL, 0x8472cba8UL, 0x7a2d048dUL, 0x8ebe92dcUL, 0x8c08af63UL, 0x58048dbbUL, 0x8aa8e945UL, 0xcd5335c6UL, 0x65e18a86UL, 0x88a8e5fdUL, 0x9e85fe67UL, 0xb2b5512fUL, 0xbd4f01f1UL, 0xa8b06c34UL, 0x12e6ea66UL, 0xaf64a643UL, 0x15b1407eUL, 0x33e7ce31UL, 0x55df069dUL, 0xd9d4ee1bUL, 0xba29dc01UL, 0x1c2557b0UL, 0xa0a31027UL, 0x8a28c9faUL, 0xb1e2cf5dUL, 0x232442bfUL, 0x59f09893UL, 0x6d9777d2UL, 0x516cc2d5UL, 0x6fcff2c1UL, 0x43b8bf44UL, 0xd2152250UL, 0x4fba8ebfUL, 0x642e474cUL, 0xd91ae394UL, 0x1c3d6202UL, 0x59d7cbbcUL, 0xb2af1122UL, 0xe7885667UL, 0xd5f85fccUL, 0xeadd3e3aUL, 0x47aa4e6UL, 0xfcc30f47UL},
    {0xd98a46d5UL, 0x3c372d57UL, 0xc0dedeb2UL, 0xedec162eUL, 0x7548b541UL, 0x7ec3856cUL, 0xa7ab8a21UL, 0xd296cbb1UL, 0xf7e92873UL, 0x4906d412UL, 0x3178619dUL, 0xd5d0f31UL, 0x96b2faaaUL, 0xe2d48ecaUL, 0x726f9945UL, 0xc71220eaUL, 0xcada63dUL, 0xe00a8d48UL, 0x61f4b54cUL, 0x59f3d93eUL, 0x3b30781aUL, 0xeb4c2938UL, 0x9f73909dUL, 0xeeb23bb7UL, 0x5e94402dUL, 0xe71ca55bUL, 0x841fd8ecUL, 0xb171cf37UL, 0x72bebbb2UL, 0x4d813b0eUL, 0xa1a0b239UL, 0x5b92ad1fUL, 0xd7d1b76eUL, 0x2f3db95cUL, 0x4365fca8UL, 0x4e030d36UL, 0x386b960eUL, 0x7a23889eUL, 0x5171c0fdUL, 0x91843e41UL, 0x4608c9daUL, 0x480d1606UL, 0xb18571e8UL, 0x95cc21e0UL, 0x6b82cbUL, 0xc025f0deUL, 0xbbabcc1cUL, 0x7971f72bUL},
    {0xd6a09d37UL, 0xd215e85cUL, 0x7f75589eUL, 0xc71cd09UL, 0x48258ffdUL, 0xb849f15dUL, 0xda06ddafUL, 0xc8bcb59cUL, 0xfc02eaa7UL, 0xec5c0c02UL, 0xb8e7d569UL, 0xd9454166UL, 0x5d9c2bacUL, 0x8cddd129UL, 0x7cce714fUL, 0xc0b06c72UL, 0x1f695566UL, 0xf0feac6UL, 0x245e8818UL, 0x95936691UL, 0x4483a65UL, 0x65b7a849UL, 0xa3f95aecUL, 0x6b2bd5b3UL, 0xdee1696aUL, 0xe86d15ffUL, 0x32b1dc6cUL, 0xb4ee0a49UL, 0x4ca69048UL, 0xc281910dUL, 0x894034ffUL, 0x4991c416UL, 0x9cc32ceUL, 0x883fe881UL, 0xc4850578UL, 0xc3ab3f43UL, 0xe9b68cc3UL, 0xc4ad2b26UL, 0xe8b6dcaaUL, 0x7285e6bUL, 0xbadef278UL, 0xdbcbc566UL, 0x14b96907UL, 0x314b8650UL, 0xaa4d332dUL, 0x2ca66006UL, 0x706bbf1aUL, 0xe4e46998UL},
};

static unsigned long f0(long a0, unsigned short a1, unsigned short a2);
static unsigned char f2(unsigned char a0, short a1, unsigned char a2);

static unsigned long f0(long a0, unsigned short a1, unsigned short a2)
{
    unsigned short v0 = 00;
    unsigned char i1, i2, i3, i4;
    (*p_u8) = 00;
    if (a1) {
        a1 = (unsigned short)(((short)(g_u32[2]) <= (unsigned char)(a0)) && ((unsigned char)(a0) < (unsigned long)(0x12345UL)));
    } else {
        if (g_u8[1]) {
            v0 = 00;
        } else {
        }
    }
    if ((unsigned char)((unsigned long)(*p_u16) == (signed char)(g_s32[1])) | (unsigned char)((unsigned long)(a1) + (unsigned long)(*p_u8))) {
        (*p_u32) = 01;
    } else {
    }
    return 00;
}

static unsigned char f2(unsigned char a0, short a1, unsigned char a2)
{
    long v1 = (long)0x7fffffffUL;
    long v2 = (long)0x80000000UL;
    short v3 = (short)0xffffU;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        if (f0(v1, t_u16[1 & 3], 0)) {
        } else {
        }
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (unsigned short)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (short)fz_in[j][7], (unsigned char)fz_in[j][8]);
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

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
    {0x37eUL, 0x2f6eUL, 0xe35dUL, 0x4854UL, 0x73ffUL, 0x104dUL, 0x16f84UL, 0x48b8UL, 0x186fcUL, 0x1adfeUL, 0x7fff98e6UL, 0x139d8UL, 0xb35fUL, 0xdd0aUL, 0x106a9UL, 0xa6f2UL, 0x9735UL, 0xe2f8UL, 0x7fff2191UL, 0xdead449bUL, 0x8000fbd3UL, 0x564fUL, 0xf812UL, 0x80001b5dUL},
    {0xf20aUL, 0xfaafUL, 0x69f9UL, 0x5be0UL, 0xc1dUL, 0x82fcUL, 0xc275UL, 0xc0e7UL, 0x5bfaUL, 0x596eUL, 0x1b06UL, 0xa8eUL, 0x826UL, 0xffffea4cUL, 0x7fff05f2UL, 0x18f54UL, 0xe7ebUL, 0x7bbeUL, 0xe90UL, 0x6e78UL, 0x4909UL, 0xed8dUL, 0x8066UL, 0xaeafUL},
    {0x6087UL, 0xfcd1UL, 0xdeada63fUL, 0xf931UL, 0xdead8b5aUL, 0xc9e5UL, 0xa0a9UL, 0x3092UL, 0xcf6cUL, 0xc2beUL, 0x439dUL, 0x75ceUL, 0xe172UL, 0x17136UL, 0xffffc33eUL, 0x79b7UL, 0x129ffUL, 0x9ea1UL, 0x34efUL, 0x73ebUL, 0x9eb5UL, 0x6200UL, 0x178fbUL, 0xa34UL},
    {0x1e666UL, 0x1c7eUL, 0xa00dUL, 0x800019acUL, 0x3809UL, 0x9a3UL, 0x2eadUL, 0xee7eUL, 0x3601UL, 0xdead1925UL, 0xf195UL, 0x8160UL, 0xb7c8UL, 0x3c97UL, 0xffffcaf7UL, 0x87abUL, 0x16823UL, 0xb671UL, 0x80005130UL, 0x7597UL, 0x6566UL, 0x36f0UL, 0x6b60UL, 0xd863UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x80f5b27cUL, 0x17c18917UL, 0x65ce6360UL, 0x9e43b06UL, 0x3cbdb447UL, 0x6dbebb0dUL, 0x7eb9bffUL, 0x21bc7bc7UL, 0x2e0950c1UL, 0x476a4fc2UL, 0x42b5ce2dUL, 0x7063b264UL, 0x9c07ac36UL, 0x7f74cccdUL, 0x14d0fc80UL, 0x6d8bf5d8UL, 0xf94c3d4dUL, 0xc357c687UL, 0x6b4263adUL, 0x79136384UL, 0x9ad5102aUL, 0x3b15d297UL, 0xb20c719fUL, 0xc1a66f0cUL, 0xbda6a5d4UL, 0x87868416UL, 0xf9486c5bUL, 0x268b54fcUL, 0xba7e5cabUL, 0xce86a1c2UL, 0x9b953829UL, 0x2b226f8UL, 0xe4d127eaUL, 0x9d3d3a9eUL, 0x53c86012UL, 0x7c45aa2bUL, 0xeabe3729UL, 0xb679994cUL, 0x9ce5cd5bUL, 0xe6fdd3b6UL, 0x111926d9UL, 0xb14beff9UL, 0x28112c85UL, 0x8e0e6aa0UL, 0xfe042e4dUL, 0x2a55e333UL, 0xa5646972UL, 0x96a3bd02UL},
    {0xccbb50d7UL, 0x2ab68e73UL, 0xa9089b49UL, 0xa12c0f8fUL, 0x3fc6db02UL, 0xd3765b2aUL, 0xb11d5d5UL, 0xde7d3b3cUL, 0xcc484f89UL, 0xb27883dcUL, 0x7da7b8a4UL, 0xb43337dbUL, 0x2f7a52a5UL, 0x6c702998UL, 0x19fe706eUL, 0x36682da1UL, 0xed3b436fUL, 0x9bf3f26cUL, 0x73ba5560UL, 0xaa8134edUL, 0xe158a1fdUL, 0x72222913UL, 0x986778f3UL, 0x102f4596UL, 0x9a6b7c54UL, 0xdac789abUL, 0xcc5d7c97UL, 0x4446f487UL, 0x4247a1d5UL, 0x64e235eeUL, 0xa21f310aUL, 0xbf7cb538UL, 0x3ad885cbUL, 0x3f5cc0f6UL, 0x1a68c68UL, 0x6faf26d8UL, 0x96d5a1c7UL, 0x52cbb5baUL, 0xdea9fc33UL, 0xef3c3b19UL, 0x3f0d466UL, 0xb458fabeUL, 0xeb47ae88UL, 0x4d62cdcfUL, 0x6c2148cdUL, 0x580120aeUL, 0xcdd3c6dUL, 0x58020c05UL},
    {0x6cf49fd1UL, 0xf5d44f37UL, 0xd837d120UL, 0x4e8a48baUL, 0x8103850eUL, 0x8bb2437dUL, 0xc28494edUL, 0xdcca253aUL, 0xd3561ccdUL, 0x5488c19cUL, 0x3137b195UL, 0x5eb44074UL, 0xae5db89fUL, 0x675535bdUL, 0xb9e09f2UL, 0xaced5200UL, 0xb1888485UL, 0xf1f6385fUL, 0x9bc51e17UL, 0xf2064583UL, 0xa16a8849UL, 0x38d22111UL, 0xda58c9aaUL, 0x512afc6cUL, 0x7b175bf8UL, 0xfa22057dUL, 0x79ec8c65UL, 0xdd7d00f7UL, 0xb1dd42d7UL, 0x8811c0ccUL, 0x3ceb5ea6UL, 0xe8f65aabUL, 0xa971a913UL, 0xb8e26376UL, 0x37a6695aUL, 0x4bf90186UL, 0xad7eac9eUL, 0x212062afUL, 0x533acfafUL, 0x415989a5UL, 0x16a24963UL, 0x78caee41UL, 0x3797cf6eUL, 0xe7082528UL, 0x9ce1dac3UL, 0x208ab729UL, 0xb3259c76UL, 0xdaaa6704UL},
    {0xae99f3faUL, 0x940692ecUL, 0x6a09d464UL, 0x64494424UL, 0x4b0a8bafUL, 0x934a62d2UL, 0x5f24cf11UL, 0x3fe949e4UL, 0x2601f598UL, 0xb7c45514UL, 0xade1761aUL, 0xf6c42c01UL, 0xf84d99b7UL, 0xed32201bUL, 0x9718e2b2UL, 0x2b37375dUL, 0x2642b9afUL, 0x58ccd544UL, 0x457242b8UL, 0xd8f7fd35UL, 0x6aaac183UL, 0xf74d9311UL, 0x60b01977UL, 0x68e6aae8UL, 0x1d54a23eUL, 0x73997207UL, 0x308ff27dUL, 0xe17f3a91UL, 0x8dadbb53UL, 0x53d70910UL, 0x5087c894UL, 0x7010c7b4UL, 0x6a1088a3UL, 0x16431a84UL, 0xeef8d997UL, 0x6179cc1eUL, 0x670e5d13UL, 0x31718883UL, 0x29769827UL, 0xb419b493UL, 0x311f646bUL, 0xd88c6318UL, 0xb11b7a06UL, 0x4f989100UL, 0x837b4ed0UL, 0x92e2529cUL, 0x387d62d3UL, 0x19b27aaUL},
};

static long f1(unsigned char a0, long a1, signed char a2);
static unsigned short f2(unsigned long a0, unsigned long a1, unsigned short a2);
static unsigned short f3(short a0, unsigned char a1, unsigned long a2);

static long f1(unsigned char a0, long a1, signed char a2)
{
    unsigned char i1, i2, i3, i4;
    t_u8[0 & 3] = 00;
    return 00;
}

static unsigned short f2(unsigned long a0, unsigned long a1, unsigned short a2)
{
    signed char v0 = (signed char)0x7fffffffUL;
    unsigned char v1 = (unsigned char)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    (*p_u8) += (unsigned char)(g_s16[1]);
    p_u16 = &t_u16[((unsigned long)(a0) >> ((*p_u8) & 31)) & 3];
    return 00;
}

static unsigned short f3(short a0, unsigned char a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)0xffffU;
    unsigned char i1, i2, i3, i4;
    (void)f2((-(unsigned long)(g_u16[1])), a1, 0);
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
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned char)fz_in[j][3], (long)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (unsigned long)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (unsigned char)fz_in[j][10], (unsigned long)fz_in[j][11]);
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

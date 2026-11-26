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
    {0xa967UL, 0xdead6f80UL, 0x3decUL, 0x9606UL, 0xd16eUL, 0x17942UL, 0xb9d6UL, 0x83d0UL, 0xffffd91fUL, 0x737cUL, 0x7fffbf66UL, 0x19bfUL, 0xfbfUL, 0x1a4UL, 0xbfbeUL, 0x8000114aUL, 0xce17UL, 0x8000f040UL, 0xcdeaUL, 0x81beUL, 0xb03eUL, 0xdbecUL, 0x1ae0UL, 0x61d9UL},
    {0xab50UL, 0x7fff8aeaUL, 0x8648UL, 0xbac8UL, 0xffff908cUL, 0x6f47UL, 0x9e7dUL, 0x1bee0UL, 0x6364UL, 0x103fUL, 0xd595UL, 0x19c71UL, 0x1ebUL, 0x57f7UL, 0xb0ffUL, 0xfd00UL, 0x3314UL, 0xffff992eUL, 0x6eabUL, 0x7fffd2bfUL, 0x8000a0c3UL, 0x1d066UL, 0x1185UL, 0x8000b496UL},
    {0x1e32UL, 0x7fffd6e8UL, 0x180e1UL, 0x8f78UL, 0xdeada78eUL, 0xb652UL, 0x7fff93e3UL, 0x8143UL, 0xdeadf355UL, 0x1d376UL, 0x6e41UL, 0xae6cUL, 0x80001556UL, 0x7fff95b7UL, 0x478bUL, 0xffffcf76UL, 0x7a1bUL, 0xd614UL, 0xdeadc707UL, 0x1e022UL, 0x673cUL, 0x15f50UL, 0x7fffc049UL, 0x1876eUL},
    {0x4e8aUL, 0xb22UL, 0x10aeaUL, 0x8000e852UL, 0xcc01UL, 0x17ebUL, 0x1ed3UL, 0xdce3UL, 0x1e285UL, 0x1711bUL, 0x7d49UL, 0xdeaddad9UL, 0x82ccUL, 0x80fdUL, 0x7fff3c3eUL, 0xa2ccUL, 0x105ebUL, 0x179eUL, 0xd635UL, 0x723bUL, 0x5288UL, 0x1df50UL, 0x7ee7UL, 0x2a3UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xf10c002cUL, 0x7652b0e1UL, 0xe1e125feUL, 0x8a58a010UL, 0xab1e22a7UL, 0x327e1147UL, 0x2f481650UL, 0x8042785fUL, 0xe1ad0164UL, 0xc067db44UL, 0x9433430dUL, 0xe4fc25aUL, 0xc48cf39dUL, 0x3f584ef4UL, 0x2ced94a3UL, 0xa1aa05e6UL, 0xe4c01018UL, 0x96b2730fUL, 0xa72a94cUL, 0x5f3f2f48UL, 0xc17b84ceUL, 0x456e2878UL, 0x39591116UL, 0x3f2370f3UL, 0xfd843f0UL, 0x1ede1629UL, 0x139cf956UL, 0xf430218UL, 0x377f7c9fUL, 0xa26bb429UL, 0x67fa81b8UL, 0x3955bd63UL, 0x99689d67UL, 0x4596b43bUL, 0xda36b847UL, 0xcb461e8bUL, 0x83a1a4e7UL, 0xb2edf2a8UL, 0x45725b6aUL, 0xfd46798aUL, 0x8d263449UL, 0xf1d14185UL, 0xb99f8d2dUL, 0x7e0f2cd8UL, 0x85dc26d5UL, 0x7b3ea31aUL, 0x3d5ea6b5UL, 0xe2c2615UL},
    {0x82a940e5UL, 0xba304523UL, 0x3115c2aaUL, 0x31110660UL, 0xf261f1fcUL, 0x63660eadUL, 0xf60f189dUL, 0x3422c7e5UL, 0x457fefc1UL, 0x7343bd4aUL, 0x5a4929fUL, 0xcc961b52UL, 0x284a9523UL, 0x8ad44076UL, 0x6958896eUL, 0x2a3140cdUL, 0xe7e762c4UL, 0x1400c8b7UL, 0x89255c95UL, 0x92e30429UL, 0xa7ae7b0fUL, 0x18b04aaUL, 0x8a91262dUL, 0xda046be7UL, 0x4d59ee39UL, 0xefc3ef6aUL, 0xd9968388UL, 0x6a421301UL, 0xd1bd30UL, 0x229d0dd0UL, 0x2934e768UL, 0xc1434a0UL, 0x112592a4UL, 0xe9d287e9UL, 0x47350a59UL, 0x99389d64UL, 0xd719900cUL, 0x9c5e2ddeUL, 0x9e325677UL, 0xfe321b1UL, 0x2848cd39UL, 0x44f1bb29UL, 0x6e99d82aUL, 0xd79bd30cUL, 0x2c21fa16UL, 0xbcacdb6dUL, 0xd96a84dUL, 0x947ffa17UL},
    {0xcb8ad90aUL, 0xc6c238ecUL, 0x377a4074UL, 0x3986093dUL, 0x922f7bccUL, 0xee32b002UL, 0x8fbd9ccdUL, 0xef945115UL, 0xecf35fc9UL, 0x80f6a55dUL, 0x9d54b782UL, 0x88af87dbUL, 0x8c36ec91UL, 0xfd4a1dfeUL, 0xedac27cbUL, 0x2c96f213UL, 0xa1c7338cUL, 0xc15c1ee6UL, 0x966a28f3UL, 0xa005eeb4UL, 0x1b02125UL, 0x9a56bea6UL, 0xc70089f0UL, 0x14cbaf1bUL, 0x9c41fe7bUL, 0x848c35f7UL, 0x4b97d023UL, 0x2ddeddb2UL, 0x79ffc75cUL, 0x439e5658UL, 0x5bd7b86eUL, 0xb1f56299UL, 0xfaffc33dUL, 0x1ac05069UL, 0xaa0b6d0cUL, 0x1ef80316UL, 0x8378b713UL, 0xb9a754a3UL, 0xdf1ef71UL, 0xc454ac3aUL, 0x574d0980UL, 0xa65c3cf7UL, 0x8ae30aafUL, 0x5849a102UL, 0x7a7af1edUL, 0x9dde57f5UL, 0x2f650817UL, 0xbfab776fUL},
    {0x2097f76aUL, 0xdea63704UL, 0xf2037884UL, 0x214a3fc4UL, 0xdd639171UL, 0x2575861bUL, 0x93251e64UL, 0xdf27d5a1UL, 0xf505a7f1UL, 0xa5924b7aUL, 0x2943b22aUL, 0xc6cb2fddUL, 0xd75a879dUL, 0x50d38abaUL, 0x3dffe3ebUL, 0xb454d6deUL, 0xf7b3c677UL, 0xbf0e72e5UL, 0x13412e15UL, 0xbf4e7de3UL, 0xe2ad1954UL, 0xb6f7095cUL, 0x87d8e73aUL, 0x4c7f618fUL, 0x83b2791UL, 0x1555812dUL, 0xa49a42d9UL, 0xab49184fUL, 0x636ccabUL, 0x51d7da06UL, 0xe1914d6cUL, 0x64d0cb7eUL, 0x2415a4edUL, 0x6c981d90UL, 0x69157ed0UL, 0xa7c74222UL, 0x491187d2UL, 0xf92444d6UL, 0xe3a853bfUL, 0x3850c810UL, 0xa40b86c7UL, 0x5a1a21a9UL, 0x9fbfc618UL, 0xaf8f23eaUL, 0x122df606UL, 0xa01ad779UL, 0xd63bfdb5UL, 0xea983c88UL},
};

static unsigned short f3(signed char a0, unsigned short a1, unsigned short a2);

static unsigned short f3(signed char a0, unsigned short a1, unsigned short a2)
{
    short v0 = 07;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
        if (t_s8[0 & 3]) {
            g_s16[1] = (short)(v0);
            v0 = (short)((signed char)((unsigned char)(g_s8[1]) * (unsigned char)(a2)) >= (unsigned short)((unsigned short)(g_s16[0]) & (unsigned short)(g_u16[2])));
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
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned short)fz_in[j][10], (unsigned short)fz_in[j][11]);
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

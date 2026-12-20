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
    {0xffff7a65UL, 0x971eUL, 0xf39UL, 0xcb9eUL, 0xddc2UL, 0xae3eUL, 0x8133UL, 0x4e3eUL, 0xc128UL, 0x9c7aUL, 0x43c5UL, 0x8124UL, 0x298cUL, 0xf55UL, 0xdead92d9UL, 0xd869UL, 0xe18aUL, 0xd452UL, 0x1f8c0UL, 0xeeUL, 0x5db1UL, 0x46beUL, 0x6d26UL, 0x9691UL},
    {0xa4a6UL, 0xd2baUL, 0x11e8UL, 0x1cbaUL, 0xd742UL, 0x6fbcUL, 0x8000994aUL, 0x100cUL, 0xffff4a3cUL, 0xeab0UL, 0x75d0UL, 0xc810UL, 0x8000af20UL, 0x6aUL, 0xdead42c9UL, 0xffff555dUL, 0xf399UL, 0x5c3cUL, 0x9be5UL, 0xdead1c80UL, 0x6988UL, 0x6421UL, 0xdead3c5bUL, 0xb233UL},
    {0x7fff195eUL, 0xb9edUL, 0x95afUL, 0x15847UL, 0xf61fUL, 0x2accUL, 0x44f6UL, 0x446UL, 0x8ef6UL, 0x9bf5UL, 0x590cUL, 0x179dUL, 0x30f9UL, 0xa03dUL, 0x6a75UL, 0x10a6cUL, 0x19d7fUL, 0xffff4159UL, 0xf7aUL, 0xde80UL, 0xd331UL, 0xdead25e3UL, 0x665UL, 0x6ab4UL},
    {0xe4eeUL, 0x91a6UL, 0x199d5UL, 0x2aa3UL, 0x260bUL, 0x354fUL, 0xf926UL, 0xe9e0UL, 0x40e3UL, 0x1d15UL, 0xf0d4UL, 0xffff3fe3UL, 0x80000e86UL, 0x7dcfUL, 0x423dUL, 0x1fa2UL, 0xdead80ffUL, 0x1549dUL, 0x1e816UL, 0x7a13UL, 0x1a7cUL, 0xe6e9UL, 0x8060UL, 0x1979cUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xdb42c89fUL, 0x343287f6UL, 0xe9b95443UL, 0x352e7117UL, 0xbe105a98UL, 0x8e06800dUL, 0x2b4708f1UL, 0xe76bbc03UL, 0xaebebcb9UL, 0xf80ba2abUL, 0x78a600bbUL, 0x70a9c9f8UL, 0xeaa60b10UL, 0xa3b566cUL, 0xaa81b02aUL, 0x52e5270cUL, 0xd87e26b9UL, 0x5e21af43UL, 0x223bd7efUL, 0x875eda12UL, 0xdc8ce6b7UL, 0x3c615d51UL, 0x7b6455fUL, 0x9febbcaaUL, 0xbdb46a3eUL, 0xfe5eac58UL, 0xc361081fUL, 0x8bd6897aUL, 0x647c3057UL, 0xd0933e7aUL, 0x4378a05eUL, 0x96411784UL, 0xc1289e22UL, 0xda42a81cUL, 0x3738f5b2UL, 0x4791cb37UL, 0x8fb1f290UL, 0xaa5ec380UL, 0x10f566e7UL, 0x6aa05035UL, 0xc1ed6403UL, 0x26998c4aUL, 0xf04265a0UL, 0x4ce6e52UL, 0xb616ce75UL, 0xe9c6d5d5UL, 0xc86f3fadUL, 0x9dd5bf3fUL},
    {0x2c62537eUL, 0x67ff07d8UL, 0x6c2cd37fUL, 0x5cff3915UL, 0xd7d363c2UL, 0xe04866fbUL, 0x91d664c1UL, 0x261308f0UL, 0xfba56fecUL, 0xd41a8170UL, 0xacd322d5UL, 0xd0d24877UL, 0xc3ce7e4dUL, 0x5acac12UL, 0x23551a0eUL, 0x55cd0b2cUL, 0x1572a3aUL, 0xdb699549UL, 0xf9584a35UL, 0x7fde72dfUL, 0xd6bb8830UL, 0x3f965a8dUL, 0xfda597d3UL, 0x94942517UL, 0x9681cb2UL, 0xdd8aec70UL, 0x29f9c4dbUL, 0xe572b170UL, 0x5a5387f6UL, 0xea3e88fbUL, 0xd5c28a9cUL, 0x8c927ba3UL, 0x16cab11bUL, 0x624cb046UL, 0x3ebc5205UL, 0xc86d795aUL, 0x3c657470UL, 0x66bff3ecUL, 0xa79ecb81UL, 0x92d7931eUL, 0x3ef40cbfUL, 0x816c3766UL, 0x8a608b15UL, 0x2fa684UL, 0x4e18af0bUL, 0xd5ce3947UL, 0x6e1bbe97UL, 0x4d7aa16fUL},
    {0xc799ade6UL, 0xf496bb57UL, 0xa76ec63dUL, 0xec5c167bUL, 0x7ab9ab9eUL, 0x7c300c61UL, 0x37b3d55eUL, 0x23bab93fUL, 0x5e158b46UL, 0x47c21d68UL, 0x4aa8ab79UL, 0x2f2254c6UL, 0x4cd0b014UL, 0xa265e50bUL, 0x8e8c9c5dUL, 0x43224d4UL, 0xaef316fcUL, 0xa507394eUL, 0xca0ffd1bUL, 0x7f4343edUL, 0x20299c79UL, 0x99b3a275UL, 0xa85367cfUL, 0x1a91f8cfUL, 0x21d72117UL, 0xf409b71dUL, 0x7fd40d24UL, 0xcadf28f5UL, 0xad13ec26UL, 0xc5f14455UL, 0x8f065422UL, 0x15e8aed4UL, 0xde478018UL, 0x1290598bUL, 0xf60e6239UL, 0x18e7faceUL, 0x993810a7UL, 0x1ab6c12UL, 0x248f329dUL, 0x44ac9cc9UL, 0xb679fe55UL, 0xbefc0f33UL, 0xcc812e14UL, 0xb5aed45bUL, 0x69aff3daUL, 0xda996351UL, 0xba32ec8UL, 0x4759c8d2UL},
    {0xf65692fdUL, 0xa7f23adaUL, 0x74b2d6b9UL, 0x26a74c13UL, 0xab9f5ba8UL, 0x1c73aaaeUL, 0x5be3c289UL, 0x8c21c72eUL, 0xc9328db6UL, 0x34b814e0UL, 0x7cd80ecUL, 0xa8316b7aUL, 0x5a846f8cUL, 0xe8fdc08UL, 0x8ccdc7b3UL, 0xd620c15dUL, 0x71595514UL, 0xfe41cdc2UL, 0xbbaa903cUL, 0x7582d19bUL, 0xb50cfdc7UL, 0xc7c90a78UL, 0x46c111b2UL, 0xe0bf14d6UL, 0x707d8d4fUL, 0x506b40a9UL, 0xffb5ea6aUL, 0x1aaf735cUL, 0xe4c8b176UL, 0xa058883dUL, 0x13a75b5cUL, 0x7914ef21UL, 0xaf299fdcUL, 0xb8b04e96UL, 0x728eb059UL, 0x4840f0d5UL, 0xe1dd5251UL, 0x246daa9dUL, 0xa12e7832UL, 0x84d5056bUL, 0xd8f13070UL, 0xf3a11dd3UL, 0xb288396fUL, 0xbf959850UL, 0xf8c1b1d6UL, 0xf0aba66eUL, 0xe333a2e8UL, 0x466d2c7aUL},
};

static signed char f0(unsigned char a0, short a1, long a2);
static signed char f1(short a0, short a1, unsigned long a2);
static unsigned char f3(unsigned short a0, unsigned long a1, unsigned long a2);

static signed char f0(unsigned char a0, short a1, long a2)
{
    unsigned long v0 = (unsigned long)0x8000U;
    unsigned long v1 = (unsigned long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    if (((unsigned long)(0) - (unsigned long)(t_u16[(*p_u16) & 3]))) {
        t_s16[(7) & 3] = 00;
    } else {
        g_s32[2] = 00;
    }
    g_s16[2] = (short)((unsigned short)(*p_u16) % ((unsigned short)((unsigned char)(t_u8[(00 < (unsigned char)(v1)) & 3]) / ((unsigned char)(g_s8[1]) | 1)) | 1));
    if ((unsigned char)(((unsigned short)(g_u8[3]) * (unsigned short)0)) & (unsigned char)((unsigned long)(*p_u16) ^ (unsigned long)0)) {
    } else {
    }
    return (signed char)((unsigned char)(v1) != 00);
}

static signed char f1(short a0, short a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[((01 << ((g_s16[2]) & 7))) & 3];
    return (signed char)(01 + (unsigned char)(f0(g_s32[0], 0, g_s16[0])));
}

static unsigned char f3(unsigned short a0, unsigned long a1, unsigned long a2)
{
    unsigned char i1, i2, i3, i4;
    if (1) {
        for (i2 = 0; i2 < 5; i2++) {
            (*p_u16) = (unsigned short)(f1(0, 0, 0));
        }
    } else {
    }
    t_s8[0 & 3] = (signed char)((unsigned short)1 * (unsigned short)(*p_u32));
    if (*p_u8) {
    } else {
    }
    return (unsigned char)(t_s8[0 & 3]);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (short)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((short)fz_in[j][3], (short)fz_in[j][4], (unsigned long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned short)fz_in[j][9], (unsigned long)fz_in[j][10], (unsigned long)fz_in[j][11]);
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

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
    {0xdb7aUL, 0x196b5UL, 0x5977UL, 0x943eUL, 0xd870UL, 0xabbbUL, 0xac50UL, 0x15b1UL, 0xdead43f0UL, 0x154c4UL, 0x64e6UL, 0x56c5UL, 0xdead6efcUL, 0xebb4UL, 0x19052UL, 0x7fffb543UL, 0x809cUL, 0x990cUL, 0xdead6557UL, 0x907bUL, 0x1a940UL, 0x23b3UL, 0x32dbUL, 0x741cUL},
    {0xbed9UL, 0x7fff08b8UL, 0x8000014eUL, 0x7fff6847UL, 0xc4faUL, 0x19940UL, 0xca42UL, 0x97eeUL, 0x2d92UL, 0x1359aUL, 0x68d9UL, 0xf19eUL, 0xffffa9b1UL, 0xde23UL, 0xdeaeUL, 0xf81bUL, 0x80002effUL, 0x8d6eUL, 0x66e4UL, 0x939eUL, 0x56aaUL, 0x4c97UL, 0x1a906UL, 0x87f8UL},
    {0x8000cb65UL, 0x6ab2UL, 0x52fcUL, 0x1b998UL, 0xffffe15bUL, 0x1b740UL, 0x5543UL, 0x1de6fUL, 0x3a02UL, 0x7fff65c9UL, 0xb42cUL, 0x53a5UL, 0x3a59UL, 0x80006e7eUL, 0xdeadeae4UL, 0x4435UL, 0x2ee1UL, 0x9f24UL, 0x7fff8697UL, 0xdeaddc1fUL, 0x5303UL, 0x8bdUL, 0x37UL, 0x7fff0f39UL},
    {0x9e8dUL, 0xe2b7UL, 0xbab0UL, 0x8000dfdeUL, 0x391UL, 0xf869UL, 0xffffb533UL, 0xb147UL, 0xd994UL, 0xffff5e0bUL, 0x5c2aUL, 0x80008528UL, 0x7fffa0d2UL, 0x7fff3a20UL, 0xb065UL, 0x13616UL, 0x8000a151UL, 0x5c50UL, 0x9c7eUL, 0xf15dUL, 0x164d7UL, 0xdead9636UL, 0x8000539fUL, 0xe3e5UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xa2f5598eUL, 0x4989917UL, 0x602b4240UL, 0xd3c85ce1UL, 0xedb66796UL, 0x83e401dcUL, 0x38990d16UL, 0x79f5c048UL, 0x5447e14aUL, 0xcd8d10f0UL, 0x2cb82af0UL, 0xab6ff87fUL, 0x5d962252UL, 0x6c738587UL, 0x250e823bUL, 0xa0923392UL, 0x7d87280cUL, 0x544ebf3UL, 0xd58bde9UL, 0x1d5c7552UL, 0x3e236e6fUL, 0x1c842525UL, 0xfa7ebad3UL, 0xf432b2ccUL, 0x354443d2UL, 0x6ee7e6d5UL, 0xd8c1a8b9UL, 0x65f95f84UL, 0x6ca1e9d2UL, 0x11bce6daUL, 0xd4bda60dUL, 0x41c93a9cUL, 0xb22f184UL, 0x80220e50UL, 0x1f9b9192UL, 0x50aded50UL, 0xf23aa96fUL, 0x5d4422cbUL, 0x49c31d3aUL, 0x8b3cb575UL, 0xabebfc2aUL, 0x7be3f2c5UL, 0x28ab2425UL, 0xc4a28ef7UL, 0xc2cac355UL, 0x87a42730UL, 0x5a568938UL, 0xee778b0cUL},
    {0x30f8a6b7UL, 0xab2a982fUL, 0xc1e04ca1UL, 0x729dc72fUL, 0x4a1d8062UL, 0x43a05fc1UL, 0x4cfb2018UL, 0x5fb56408UL, 0x1a3502f5UL, 0x55762968UL, 0xff248e79UL, 0xc9bd04eUL, 0xcc468afeUL, 0x6f6f360eUL, 0xce7832a0UL, 0x4c22fd75UL, 0x1c93c63UL, 0x6e2ec257UL, 0xe2371c50UL, 0x76acc705UL, 0x2bf1a1c1UL, 0xb1a9954bUL, 0x18227a22UL, 0xab4a108fUL, 0x875ba167UL, 0x9ce0887aUL, 0x21c7c9fbUL, 0x1e21a095UL, 0xd3a73f88UL, 0xc408f761UL, 0xce44415aUL, 0xeb7a0b7eUL, 0x26c344dbUL, 0xde27d328UL, 0x5361b7d1UL, 0xa327fee6UL, 0xfa8c9ecdUL, 0xcc9996b4UL, 0xa6d5fa69UL, 0x28ad81afUL, 0xf13514a6UL, 0x675bfca4UL, 0x3ecb412aUL, 0x5094b776UL, 0xf6e9e14aUL, 0xf2811a4aUL, 0x2921e6c5UL, 0x8da8b22fUL},
    {0xadb2a02cUL, 0xf8872e5UL, 0xdbc23ff1UL, 0x18cbd57aUL, 0xaab9f8c5UL, 0x939467aeUL, 0xaf339befUL, 0x23796f39UL, 0xecd3423cUL, 0x81688f8dUL, 0x1952149aUL, 0x8926530fUL, 0x49af36c9UL, 0xebeb68efUL, 0x2aac1618UL, 0x2de442b4UL, 0x95a88d8bUL, 0xddae8d4fUL, 0xace46a57UL, 0x8057b807UL, 0xf6c7fb1dUL, 0x2e314430UL, 0x688c5d5eUL, 0x88ef2384UL, 0xa207c537UL, 0x88db9b87UL, 0x4689f93cUL, 0x53cba671UL, 0x85305ee8UL, 0x1c60239bUL, 0xf88f5ea2UL, 0x5c6ea946UL, 0xc5d04ed2UL, 0x5018dc4cUL, 0x47423284UL, 0x2e53e18eUL, 0x56199d6cUL, 0x1ec02bc7UL, 0x6842df10UL, 0xb78e930fUL, 0x79a224f1UL, 0xb4fce2dcUL, 0x52f495f5UL, 0xc5ec2ee2UL, 0xbd76e88cUL, 0xdfed2593UL, 0x289d8f93UL, 0xcc6a6edbUL},
    {0x94dc2523UL, 0x5db1366dUL, 0x4d5718f9UL, 0x9bffd4d0UL, 0x6c978adcUL, 0xddcde0f9UL, 0x20569eceUL, 0xbddf943dUL, 0x7e2ffc05UL, 0x6901bf4bUL, 0xb45d2bf4UL, 0x12cb35ccUL, 0x95c9e1bbUL, 0xb1c029adUL, 0xb9e4b263UL, 0x53bc338fUL, 0x2a36d9a0UL, 0x3297b826UL, 0x31f139aeUL, 0x2605d533UL, 0x2771660fUL, 0x35861eaaUL, 0x2a281b39UL, 0x7a66d806UL, 0x600cd686UL, 0x8b790cbeUL, 0xa801d546UL, 0x655f27adUL, 0xf42c0257UL, 0x27f53ffaUL, 0x4521147UL, 0xda0e4f56UL, 0x61b9c521UL, 0xb2490c8aUL, 0xde882871UL, 0xeb31a5b7UL, 0x6dc44dadUL, 0x579b01b0UL, 0xd084d8dbUL, 0xbe7184cUL, 0xdce29d09UL, 0x25c7a584UL, 0x1be2010dUL, 0xdfd2117UL, 0x61f2c411UL, 0x780141b8UL, 0xd4edf495UL, 0x44724700UL},
};

static signed char f0(unsigned char a0, signed char a1, unsigned short a2);
static signed char f1(signed char a0, unsigned char a1, short a2);
static unsigned short f2(unsigned short a0, long a1, long a2);
static short f3(unsigned short a0, long a1, long a2);
static unsigned long f4(unsigned char a0, long a1, unsigned long a2);
static long f5(unsigned char a0, long a1, signed char a2);

static signed char f0(unsigned char a0, signed char a1, unsigned short a2)
{
    long v0 = (long)256;
    short v1 = (short)0x80000000UL;
    unsigned char v2 = (unsigned char)32767;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        a0 = (unsigned char)((unsigned long)((unsigned long)(a1) << ((127) & 31)) + (unsigned long)((unsigned long)(((unsigned char)((g_s16[2]) ? ((*p_u16)) : ((short)((*p_u8)) >> ((g_s8[0]) & 15))) % ((unsigned char)(v2) | 1))) >= (long)(t_s32[(t_u16[(g_s16[3]) & 3]) & 3])));
        if (((*p_u32)) & 7) {
        } else {
        }
    }
    if (g_u16[0]) {
        for (i2 = 0; i2 < 5; i2++) {
            t_s16[0 & 3] = (short)1;
        }
    } else {
    }
    if ((unsigned short)(v0) * (unsigned short)(g_s32[0])) {
    } else {
        if (0) {
            a2 = (unsigned short)0;
        } else {
        }
    }
    if ((0x80000000UL) & 7) {
    } else {
        if (2) {
        } else {
        }
    }
    return (signed char)((unsigned short)0 - (unsigned short)((t_u8[(((unsigned short)(g_u16[1]))) & 3]) ? 0 : (((unsigned short)(a0)))));
}

static signed char f1(signed char a0, unsigned char a1, short a2)
{
    unsigned long v0 = (unsigned long)32767;
    unsigned long v1 = (unsigned long)3;
    unsigned long v2 = (unsigned long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        if (((v1) ? ((*p_u32)) : (0x80000000UL))) {
        } else {
        }
    }
    return (signed char)(0xffffU);
}

static unsigned short f2(unsigned short a0, long a1, long a2)
{
    short v0 = (short)3;
    long v1 = (long)0xffffffffUL;
    unsigned char v2 = (unsigned char)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if (128) {
    } else {
    }
    (*p_u8) = (unsigned char)0;
    for (i1 = 0; i1 < 4; i1++) {
        if (0 & 31) {
        } else {
        }
    }
    return (unsigned short)0;
}

static short f3(unsigned short a0, long a1, long a2)
{
    short v0 = (short)256;
    unsigned char i1, i2, i3, i4;
    if (t_s32[((~(unsigned long)(127))) & 3]) {
        if ((t_s8[(f2(g_u16[2], a1, a0)) & 3]) & 15) {
        } else {
        }
    }
    if ((unsigned long)((*p_u32)) != (unsigned long)(g_s32[1])) {
    } else {
        if ((unsigned short)((*p_u8)) | (unsigned short)(g_u32[1])) {
        } else {
        }
    }
    return (short)0;
}

static unsigned long f4(unsigned char a0, long a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)128;
    unsigned char v1 = (unsigned char)255;
    unsigned char i1, i2, i3, i4;
    g_u32[0] += (unsigned long)(f3(a1, t_u16[(((128) && ((*p_u32)))) & 3], t_s8[(3) & 3]));
    return (unsigned long)0;
}

static long f5(unsigned char a0, long a1, signed char a2)
{
    signed char v0 = (signed char)0x7fffffffUL;
    unsigned short v1 = (unsigned short)0x8000U;
    unsigned long v2 = (unsigned long)2;
    unsigned char i1, i2, i3, i4;
    p_u8 = &t_u8[(7) & 3];
    if ((unsigned char)(v2) * (unsigned char)(g_u32[1])) {
        a1 = (long)((t_u8[(f4(32767, v2, 2)) & 3]));
    } else {
    }
    for (i1 = 0; i1 < 5; i1++) {
        g_s8[2] = (signed char)((unsigned short)(a2) < (unsigned short)((unsigned short)(f0(g_s16[0], t_s16[(0x8000U) & 3], (*p_u8)))));
    }
    return (long)0;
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (signed char)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (unsigned char)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (long)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned short)fz_in[j][9], (long)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (long)fz_in[j][13], (unsigned long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned char)fz_in[j][15], (long)fz_in[j][16], (signed char)fz_in[j][17]);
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

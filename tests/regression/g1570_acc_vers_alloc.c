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
    {0x7fff6086UL, 0x7fffe4a8UL, 0xdeadeff9UL, 0x80007331UL, 0xc3cUL, 0xdeada8f6UL, 0xf0c2UL, 0xa132UL, 0x9299UL, 0x6c7dUL, 0x5c3eUL, 0x7fff7575UL, 0x4c0bUL, 0x8689UL, 0xb02eUL, 0xbe28UL, 0xa85fUL, 0xe98cUL, 0xd9f8UL, 0x7c74UL, 0x354aUL, 0x115d0UL, 0x81b1UL, 0x4d2aUL},
    {0x2a75UL, 0xffff2574UL, 0x25e5UL, 0xa3ceUL, 0xac25UL, 0x139edUL, 0xc7f6UL, 0xf594UL, 0x7ffff64cUL, 0xfe6UL, 0xef5cUL, 0x46ffUL, 0xe454UL, 0x1946fUL, 0xaad3UL, 0x5caUL, 0x800044e9UL, 0xffff75c0UL, 0x338UL, 0xe18fUL, 0x1ae57UL, 0x7188UL, 0xffff11eeUL, 0x7bbdUL},
    {0xe7UL, 0x6542UL, 0x1a569UL, 0x3695UL, 0x1495cUL, 0xdeadbd3dUL, 0x7fffd1fdUL, 0x31b1UL, 0x817eUL, 0xedc6UL, 0xf46cUL, 0x1cf86UL, 0xeUL, 0xdead59b2UL, 0xf4fcUL, 0x29c6UL, 0x4617UL, 0x1111aUL, 0x8a33UL, 0x2903UL, 0xfd93UL, 0x80009646UL, 0xffff70a0UL, 0x539bUL},
    {0xdeaded61UL, 0xa888UL, 0xe48cUL, 0xffff00e2UL, 0x8993UL, 0x896fUL, 0xdeada8f0UL, 0x8940UL, 0x6e9aUL, 0x55e8UL, 0x7fffdbe1UL, 0x334UL, 0xf971UL, 0x5aeeUL, 0x295UL, 0xefceUL, 0xd0c2UL, 0xcb8bUL, 0x65feUL, 0x37afUL, 0xeafcUL, 0x80002adaUL, 0xffff6349UL, 0x33a2UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x8b5b17b7UL, 0x2f9b7655UL, 0xf10c2984UL, 0xdd6a4ddcUL, 0x3ae66fa9UL, 0x369910b4UL, 0xad5af86UL, 0xf687254dUL, 0xe0815bcfUL, 0x6a318a93UL, 0x48ab1859UL, 0xfed4a788UL, 0xf617cfddUL, 0x58090e13UL, 0xea84dfc1UL, 0x7af85050UL, 0x6147f0aeUL, 0xfae5abe2UL, 0xa01ee68eUL, 0x7b1d9285UL, 0x15bffb4aUL, 0x247abc7cUL, 0x3e373fbdUL, 0x57c3060cUL, 0x98359058UL, 0x226a425UL, 0x456e09c1UL, 0xa750a090UL, 0x6af2f115UL, 0x36c014eeUL, 0xdf6dfe25UL, 0x45bfef3dUL, 0x920c149cUL, 0x3bbc9beeUL, 0x98c8dd0dUL, 0xfaa5b3bfUL, 0x3906295dUL, 0xc34eca85UL, 0xb4ba3094UL, 0xfdd8255bUL, 0x64be1d0UL, 0xccb74e09UL, 0xb55f306bUL, 0x2cd9de33UL, 0x2d6a2312UL, 0x6321f8faUL, 0x5530240aUL, 0xb395d50eUL},
    {0xf8a9035bUL, 0xed04a9b0UL, 0x6d4dd3ceUL, 0xb3e870efUL, 0xd3dee88dUL, 0x7f3313aaUL, 0x119737baUL, 0xbbaf7d6aUL, 0x3e40c073UL, 0x75911d5UL, 0x8e97fe76UL, 0xbc7222f0UL, 0xc2fcf9fcUL, 0xeaa19a59UL, 0xbbffc4e6UL, 0xf34e5726UL, 0xdf3848d4UL, 0x52701a63UL, 0xaca5a617UL, 0xd55cebb4UL, 0x5466b04bUL, 0x22f6c331UL, 0x6a868f8fUL, 0x9068cea4UL, 0x71cbdf57UL, 0xaae9c5fcUL, 0xe73d9b51UL, 0xc1f0bd6fUL, 0x43af449bUL, 0xf15999a4UL, 0x1cf76ae8UL, 0x4a592e10UL, 0x53da9885UL, 0x9fc286e0UL, 0x827bf756UL, 0xfc9b5915UL, 0x8ce78e85UL, 0x585eb943UL, 0x15e7f7cUL, 0xd37e3226UL, 0x195bfdf7UL, 0xd7c81e05UL, 0x167c9678UL, 0xf9963d57UL, 0xa84d3e29UL, 0xf750134UL, 0x3150b926UL, 0xbbb99a3cUL},
    {0x108d8389UL, 0x9c98c0b7UL, 0xf467658aUL, 0x21ba1fbfUL, 0x255929c7UL, 0x7b506be5UL, 0xec885dbeUL, 0xaade01a2UL, 0xa1b49262UL, 0x7c05591aUL, 0x240c15e2UL, 0x6aac6608UL, 0xd2fb5c18UL, 0xd33c2d9eUL, 0xa5141e9UL, 0x5e255354UL, 0x9acac06eUL, 0x9175963fUL, 0x8a6598bcUL, 0x9c7b02d5UL, 0x77ba63d7UL, 0x8d61025bUL, 0x3ed4ec24UL, 0x466230d3UL, 0x3926dd5eUL, 0x23277251UL, 0xa3ee6c0UL, 0xe4e3d9edUL, 0xeba24e79UL, 0x6516813bUL, 0x46eedbd4UL, 0xcc7585f0UL, 0xb51d2ccdUL, 0x2a27ff50UL, 0xbfa0fe30UL, 0x7b3fa2dbUL, 0xaedbc744UL, 0x2f216631UL, 0xe850ee38UL, 0xeb2803a5UL, 0xc1dc6b24UL, 0x2ba92a6eUL, 0x928fb905UL, 0xe0bde43dUL, 0x4f334facUL, 0x49b80702UL, 0x56ba3fb9UL, 0xa4a57655UL},
    {0xd799dd54UL, 0x7b7698e1UL, 0x7048471fUL, 0x7a86a00UL, 0x30243fb0UL, 0x943589daUL, 0x33287dfUL, 0xeed8ecd8UL, 0xd18e6e04UL, 0xe8863a1bUL, 0xf120031eUL, 0xec4f6689UL, 0x37e7640bUL, 0xbda71ea2UL, 0x7f60729UL, 0x19b65d46UL, 0x1fd44723UL, 0xaca0429dUL, 0x53f9bc29UL, 0xf0cb1601UL, 0x5e607664UL, 0xb00b5153UL, 0x61b43281UL, 0xb03dd446UL, 0xec313a61UL, 0x98ba183eUL, 0x555052dcUL, 0xfc08966UL, 0x5d926920UL, 0x43980bb3UL, 0x5d9722f0UL, 0x4f0541a7UL, 0xd9bd5defUL, 0xbc31a678UL, 0x89415189UL, 0x2c23e45bUL, 0x46653ab2UL, 0x52235776UL, 0x3849edb0UL, 0xd424067UL, 0x741f4b1aUL, 0xacd7e9e3UL, 0x21a7d596UL, 0x5f2a842bUL, 0xe9df2977UL, 0xffdc4d17UL, 0x66ffa5efUL, 0xe44c56a0UL},
};

static unsigned long f7(signed char a0, unsigned char a1, unsigned short a2);

static unsigned long f7(signed char a0, unsigned char a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        if (t_u16[(g_s16[0]) & 3]) {
            (*p_u32) = (unsigned long)((unsigned short)((unsigned long)(00 - (unsigned long)(a2)) << (((unsigned long)(g_s8[2]) << ((a0) & 31)) & 31)) | (unsigned short)(a1));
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
        fz_res[j * 8 + 7] = (unsigned long)f7((signed char)fz_in[j][21], (unsigned char)fz_in[j][22], (unsigned short)fz_in[j][23]);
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

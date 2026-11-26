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
    {0xe7faUL, 0x966fUL, 0x93b7UL, 0x2d83UL, 0x17bd6UL, 0x18e3UL, 0x7c22UL, 0xaefdUL, 0x6f85UL, 0x29adUL, 0x47a4UL, 0x1f62aUL, 0xffffbf7aUL, 0x7fffd986UL, 0x463aUL, 0x7fffa0f4UL, 0xf559UL, 0x2239UL, 0x7fffad24UL, 0xa621UL, 0xb8d3UL, 0xb1f5UL, 0x8b90UL, 0xdf2UL},
    {0x9095UL, 0x8000e94cUL, 0x5575UL, 0x84b3UL, 0x15603UL, 0x357fUL, 0x7fa0UL, 0xffff2858UL, 0x8af6UL, 0x98beUL, 0x4b1cUL, 0xf869UL, 0xc1acUL, 0x634aUL, 0x153e0UL, 0xa8f8UL, 0xf698UL, 0x7fff8d7bUL, 0xf8a3UL, 0x1285aUL, 0x7fff8abaUL, 0xdead0a39UL, 0x10f0fUL, 0x9adfUL},
    {0xaef6UL, 0xae1fUL, 0x81eUL, 0x2feeUL, 0xd8c9UL, 0x456aUL, 0x1eeaUL, 0x80008b68UL, 0x4224UL, 0xddc9UL, 0x61a8UL, 0xf390UL, 0x2d88UL, 0x9e9dUL, 0x1bde7UL, 0x17ebcUL, 0xfed2UL, 0x72dbUL, 0x8c6bUL, 0x2e0dUL, 0x1f279UL, 0xffffa102UL, 0xd332UL, 0xb5aUL},
    {0xd82fUL, 0xb67fUL, 0x184d0UL, 0x5e23UL, 0x8749UL, 0x8000bfa6UL, 0x123f9UL, 0x90c3UL, 0x7fffb803UL, 0xbebUL, 0xf70dUL, 0xde35UL, 0xe7b6UL, 0xa9e8UL, 0x2549UL, 0xc086UL, 0xd9b7UL, 0x2428UL, 0xd45dUL, 0xcbaeUL, 0xffff4bd5UL, 0x6d84UL, 0x1191UL, 0x7dcUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xbd09626fUL, 0x5a375e9dUL, 0x17e73312UL, 0xd68eb41aUL, 0x255d8b2dUL, 0x443eb9b0UL, 0xfbad3f59UL, 0x6e17188dUL, 0x73aa129bUL, 0x4d6dd59fUL, 0xe5cdd765UL, 0xb7d93549UL, 0x99c77df1UL, 0xb488b688UL, 0x4eb525a6UL, 0x3ec0347eUL, 0x1ca98461UL, 0xbd6d3e07UL, 0xcc4a5669UL, 0x1cbfd04aUL, 0xa1c950c8UL, 0x61c7b9fUL, 0xeb98b5f2UL, 0x64275291UL, 0x63d59942UL, 0xa407bc0eUL, 0x5dd83603UL, 0x1cc229a9UL, 0xf4e4210UL, 0x1f39fe3cUL, 0x7c1d5b7eUL, 0x2f3999b5UL, 0x87b9186fUL, 0x6541e585UL, 0x695d8222UL, 0x393d7428UL, 0x18282b6eUL, 0x10eb96f1UL, 0xaf8343faUL, 0x2afd651dUL, 0xc13636eeUL, 0x3657ccd9UL, 0xc0f2ea01UL, 0x2a841f00UL, 0xf3a3d894UL, 0x30b71fceUL, 0x88598462UL, 0xd4c47ba5UL},
    {0x841326a2UL, 0xc44e2201UL, 0x41712704UL, 0x140d9513UL, 0xb38ea614UL, 0xa286936eUL, 0xaf269da4UL, 0xac8252bbUL, 0xfd7268a7UL, 0xf791e33eUL, 0x4778227UL, 0x68f8b971UL, 0x34049a91UL, 0xbd26073bUL, 0x3bf858abUL, 0xe409b68aUL, 0x8d20ad1dUL, 0x4874e933UL, 0xffceae10UL, 0x680108d0UL, 0xe8b00660UL, 0x50de84d1UL, 0xb8409b9aUL, 0x3c481a3dUL, 0x5fe169beUL, 0xc6c3c543UL, 0x15058bb6UL, 0x7503fce3UL, 0xefbbf822UL, 0x74e96f55UL, 0xda4860b1UL, 0x628e49fcUL, 0x8dddaf78UL, 0xb251274eUL, 0x1f4e4033UL, 0x859571adUL, 0x7f60d76fUL, 0xc8d8a21UL, 0xd0b19567UL, 0xdf239022UL, 0xd8874c4eUL, 0x1788a252UL, 0xb2bf8ce0UL, 0xfdc17c2bUL, 0x819a7cdcUL, 0x73d26b47UL, 0x2af49c72UL, 0xbf28f886UL},
    {0x4f5c58eaUL, 0x1e737ec0UL, 0xf0f25cbfUL, 0xb58b610cUL, 0x70c606e7UL, 0x5721152cUL, 0x7f6c1babUL, 0x4fbe491cUL, 0xd06d6739UL, 0x19479cf6UL, 0xc9535347UL, 0x1f58d588UL, 0x72235467UL, 0x17eb363aUL, 0xbe523540UL, 0x7bdfd7fUL, 0xf2f8cf58UL, 0x73ab2e8cUL, 0x5defade6UL, 0x1ab33720UL, 0x66f14bd8UL, 0xeaf468e4UL, 0xcdf586a2UL, 0x85c4ed19UL, 0x84ea5beeUL, 0x56599483UL, 0x66b4b8cfUL, 0x8f5d6bd9UL, 0xf7e83d4fUL, 0xb95393aaUL, 0x98788feUL, 0xb2a4410dUL, 0x9ae5e3d5UL, 0x5dbac332UL, 0xab39489aUL, 0xefd37469UL, 0x8ec287dbUL, 0x88e6fe34UL, 0xa345624eUL, 0x816f8a12UL, 0xebc3ce2fUL, 0x29c50b79UL, 0x5713d06cUL, 0x14f98a08UL, 0x37501798UL, 0xa74b6508UL, 0x73a9ea73UL, 0x2af01493UL},
    {0x72746371UL, 0x43c91425UL, 0xfcb4afe6UL, 0x424a7a48UL, 0xd1eba6c0UL, 0x3edf13b9UL, 0xe9eceb39UL, 0x1a2a52c0UL, 0x1eec4821UL, 0x63832c50UL, 0xc98477cUL, 0x881a49a7UL, 0x70d8b66bUL, 0xaddfd06dUL, 0x193f5688UL, 0x53d2578aUL, 0x961a7d6eUL, 0xcd261296UL, 0xcecbbde2UL, 0xe4c571fcUL, 0x999878c1UL, 0xedae526eUL, 0x46a8bfeaUL, 0x852e7d59UL, 0x3ce4e4f5UL, 0x9cd3a0acUL, 0x480bf8e8UL, 0x452a505bUL, 0x47b29e11UL, 0xa215bb36UL, 0x48a3e613UL, 0x862f3879UL, 0x6eba9eeeUL, 0xe0b6bb62UL, 0x59637c0bUL, 0x715dee28UL, 0x593bb9ecUL, 0x21b0baddUL, 0x905f5ae5UL, 0x3e40f1e0UL, 0xecc052d5UL, 0xaea0ed37UL, 0x595aaf96UL, 0x53892c2bUL, 0x96bfc71dUL, 0x18e16922UL, 0x218ef228UL, 0x1da1a72fUL},
};

static short f2(unsigned long a0, long a1, short a2);
static signed char f3(unsigned long a0, unsigned long a1, signed char a2);
static short f4(unsigned long a0, unsigned short a1, unsigned short a2);
static signed char f6(unsigned short a0, signed char a1, unsigned short a2);

static short f2(unsigned long a0, long a1, short a2)
{
    unsigned char i1, i2, i3, i4;
    if (*p_u32) {
    } else {
        p_u16 = &t_u16[(a2) & 3];
    }
    return (short)1;
}

static signed char f3(unsigned long a0, unsigned long a1, signed char a2)
{
    signed char v0 = 07;
    unsigned char i1, i2, i3, i4;
    (*p_u16) = (unsigned short)((unsigned short)(f2(g_u8[2], v0, a1)) & 00);
    return (signed char)(f2(g_u16[0], 0, a0));
}

static short f4(unsigned long a0, unsigned short a1, unsigned short a2)
{
    signed char v1 = (signed char)0x7fffffffUL;
    unsigned short v2 = (unsigned short)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        if (g_s8[0]) {
            g_s8[3] = (signed char)(f3(f2(t_u8[0 & 3], 0, 0), 128, 0));
            (*p_u8) = (unsigned char)((f3(g_s16[2], a2, 0x8000U)) & 7);
        } else {
        }
    }
    return 00;
}

static signed char f6(unsigned short a0, signed char a1, unsigned short a2)
{
    short v0 = (short)0xdeadbeefUL;
    unsigned long v1 = (unsigned long)0xffffU;
    short v2 = (short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    (*p_u32) = 00;
    return (signed char)((f4(0, 32767, a1)) & 7);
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
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (long)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (unsigned long)fz_in[j][10], (signed char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (unsigned short)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (signed char)fz_in[j][19], (unsigned short)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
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

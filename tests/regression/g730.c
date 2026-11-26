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
    {0xffff368bUL, 0xbc59UL, 0xffffb696UL, 0x57bbUL, 0x7fff9572UL, 0xe167UL, 0x9d3UL, 0x3e4eUL, 0x5d2fUL, 0xfcf1UL, 0x47a5UL, 0x1ea97UL, 0x39feUL, 0xa9c1UL, 0xffffa70fUL, 0x4e8eUL, 0x44d8UL, 0xb508UL, 0x5fedUL, 0xab04UL, 0x89ceUL, 0xa396UL, 0x3dc7UL, 0x16f6UL},
    {0x112dUL, 0x1903cUL, 0xef00UL, 0x96c3UL, 0xdead78d6UL, 0x1322UL, 0xe973UL, 0x1831fUL, 0x7f15UL, 0x6b1bUL, 0x7034UL, 0xfdUL, 0xd92eUL, 0x74c0UL, 0xe80bUL, 0x3688UL, 0xffff9b84UL, 0x9890UL, 0x854aUL, 0xffff05b1UL, 0x147adUL, 0xe085UL, 0xfc3cUL, 0x7fff340aUL},
    {0xdeada0f3UL, 0x7cb1UL, 0xacd3UL, 0x96f2UL, 0x7fffc7b8UL, 0x61eeUL, 0xf0d3UL, 0x1ddefUL, 0x7fff2032UL, 0x5c5eUL, 0x1dbf8UL, 0x8b19UL, 0xa45UL, 0xdeadd15fUL, 0xdead48a5UL, 0x1a801UL, 0x8f01UL, 0x5438UL, 0x8b73UL, 0x8b31UL, 0x21ddUL, 0xd23bUL, 0x80008c7cUL, 0x8023UL},
    {0x6e08UL, 0xcd25UL, 0x8000a5dbUL, 0x4b7fUL, 0xd840UL, 0x5f1fUL, 0xd0b1UL, 0xa3a3UL, 0xdeadaad9UL, 0x3d04UL, 0xdfb0UL, 0x6906UL, 0x61e0UL, 0x80005a62UL, 0xeef5UL, 0x7486UL, 0xa1c8UL, 0xdead5b1aUL, 0x3ffbUL, 0x6a3aUL, 0x8c0eUL, 0xc7c1UL, 0xa7d0UL, 0xddebUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x9bb78849UL, 0x9e73c09eUL, 0x4c9c40f1UL, 0x59351f50UL, 0xd0c527aUL, 0xb2e69609UL, 0xc36e21f2UL, 0x66030cfdUL, 0xa1861991UL, 0xe5904121UL, 0xda4443feUL, 0xa6d1ba82UL, 0x9577f988UL, 0x9b71d2daUL, 0x3ab40edeUL, 0x6bb48755UL, 0x7f3d72c9UL, 0xd284f06aUL, 0x29cc3f12UL, 0x902a677dUL, 0x7ed46a06UL, 0x6117bea2UL, 0xe09a6671UL, 0xbdc3aeb7UL, 0x41e915deUL, 0xb2939d89UL, 0x959d1531UL, 0x227f43b9UL, 0x2a68b5e3UL, 0xde1fcf76UL, 0x8d8e64f0UL, 0x60e3b276UL, 0x8db74b0fUL, 0x1022c666UL, 0xf6b92629UL, 0xf49707c1UL, 0x32cdf8c6UL, 0x7d7c697eUL, 0x91a6cea9UL, 0xb48ba318UL, 0xeccbb0f3UL, 0x36076c5cUL, 0x9311c508UL, 0x43748221UL, 0x12047515UL, 0xb4e96cb7UL, 0xb204918aUL, 0xa7022a6fUL},
    {0x4c4eb6edUL, 0x901f47e0UL, 0xcb20dd38UL, 0xc73d79c6UL, 0xdf2fcfc0UL, 0x7ab4f7c6UL, 0x793f8ffUL, 0x4642200bUL, 0xf0839fe6UL, 0x615abebdUL, 0xbaa5c1e0UL, 0xac4db9e7UL, 0x6ce0c2e7UL, 0xca92fd9fUL, 0x230c3f36UL, 0x43ff375aUL, 0x7ce22fedUL, 0xa2fb7c25UL, 0xaf6d14a9UL, 0x28488daeUL, 0xa2a02529UL, 0x1a824990UL, 0xee624cf0UL, 0x6c42dfd7UL, 0x37ce40c5UL, 0x9677f03dUL, 0xa4772231UL, 0x9751233fUL, 0x94a297b7UL, 0x40e5e69UL, 0x476b0237UL, 0x73c64b25UL, 0x5795dc6bUL, 0xd38d1fe7UL, 0x64530d19UL, 0xf7c1dad5UL, 0xa74c0572UL, 0xe7973ff4UL, 0x2e08943eUL, 0xd08bf0beUL, 0x1d3df024UL, 0xd3ff2c47UL, 0xa5f0b5fcUL, 0xb17830cfUL, 0x9d62c809UL, 0x1a81fd30UL, 0xf32c680bUL, 0x85bc5783UL},
    {0xf1125a15UL, 0x18032a6dUL, 0x6a901a59UL, 0x4b4f1baeUL, 0xfdac2370UL, 0x8fd60b24UL, 0xc725533dUL, 0x72e13609UL, 0x23e825ffUL, 0x7ab3a24bUL, 0x74ecb52dUL, 0xc4bdb4b4UL, 0xce30fdcUL, 0x9e6f378dUL, 0x44881211UL, 0xf995ac5bUL, 0x8979c915UL, 0x67eecc50UL, 0x7a125a21UL, 0x45e6c87UL, 0x4b90b2c9UL, 0x862e2d8dUL, 0x60cd5fc9UL, 0x80a0bc69UL, 0x37e6f785UL, 0x3ca7e07UL, 0xaaeb6f9bUL, 0x80bf7bf2UL, 0xdc5b4dd1UL, 0x4f06dc09UL, 0xf7254548UL, 0x3df175b2UL, 0xfe8b0a1dUL, 0x838ffb0dUL, 0x71f927eUL, 0x53a375f3UL, 0x57f61b1UL, 0x5a3b2258UL, 0x896fee7bUL, 0x389f368fUL, 0x56c5a282UL, 0x75c9b6bUL, 0xf4131b39UL, 0xc43a500eUL, 0xa6696e75UL, 0x2eccf602UL, 0x2a8417f1UL, 0x94465c02UL},
    {0xebe42059UL, 0xbcf2d9dUL, 0xb42f02baUL, 0xd86fdaceUL, 0xc3886ccbUL, 0xd4601d89UL, 0xc629cd57UL, 0x210e7aabUL, 0xa68cb4d3UL, 0xc92846f9UL, 0x936de595UL, 0x1cb477bbUL, 0x4f555a0fUL, 0xf32e8de3UL, 0xbfb88daeUL, 0x12efae07UL, 0x1dc33568UL, 0x7e93067cUL, 0x6650ec90UL, 0x9d84517eUL, 0x9f182ed4UL, 0x21dad965UL, 0xe0eb27f2UL, 0x9e614289UL, 0xe8cecefcUL, 0xe8ab65b0UL, 0xbbcbc016UL, 0x80dbe632UL, 0x66c9cb22UL, 0x5423e776UL, 0xc20d7fb9UL, 0xad66b745UL, 0xbfc93a85UL, 0x30d1b370UL, 0xa9400748UL, 0x6de92a7UL, 0x27fa301fUL, 0xf882d94dUL, 0x68dad41fUL, 0xefb6947UL, 0xf489f7b8UL, 0x5be05b3aUL, 0xfd2ec1b2UL, 0xc62560bUL, 0x8cbd89efUL, 0x28677117UL, 0xb3b95ae2UL, 0x4e058bfcUL},
};

static unsigned short f0(unsigned char a0, unsigned long a1, unsigned short a2);
static unsigned char f1(unsigned char a0, unsigned long a1, long a2);
static signed char f2(unsigned short a0, signed char a1, signed char a2);

static unsigned short f0(unsigned char a0, unsigned long a1, unsigned short a2)
{
    signed char v0 = (signed char)0x7fffffffUL;
    signed char v1 = (signed char)0x12345UL;
    unsigned short v2 = 1128;
    unsigned short v3 = 02;
    unsigned char i1, i2, i3, i4;
    t_u32[1 & 3] = (unsigned long)(256);
    if (t_u8[(0) & 3]) {
        if ((g_s16[0]) & 7) {
        } else {
        }
    } else {
    }
    return (unsigned short)((*p_u32));
}

static unsigned char f1(unsigned char a0, unsigned long a1, long a2)
{
    unsigned char v0 = 02;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static signed char f2(unsigned short a0, signed char a1, signed char a2)
{
    unsigned long v0 = (unsigned long)0x80000000UL;
    long v1 = (long)255;
    unsigned char i1, i2, i3, i4;
    if ((unsigned char)(((short)(g_u16[1]))) % ((unsigned char)((long)(a0)) | 1)) {
        if (g_s8[2]) {
            t_u16[(((unsigned long)0 << ((a0) & 31))) & 3] = (unsigned short)((unsigned short)((unsigned short)((signed char)(a2) >= (long)((*p_u8))) - (unsigned short)((unsigned short)(v0) != (unsigned long)(1))) / ((unsigned short)((unsigned char)((a0) ? (4660) : (a1)) % ((unsigned char)((g_s32[2])) | 1)) | 1));
        } else {
            a1 = (signed char)((unsigned short)((unsigned long)(g_u16[3]) ^ (unsigned long)(0)) >> (((long)((g_s8[3]) ? (a0) : (g_u16[1])) >> (((unsigned char)(v1) + (unsigned char)(t_u16[((unsigned char)(g_u16[2]) & (unsigned char)(t_u32[(t_s32[((unsigned short)(t_s32[((unsigned long)((*p_u16)) << ((v1) & 31)) & 3]) % 1) & 3]) & 3])) & 3])) & 31)) & 15));
        }
    } else {
        (void)f1(0, 0, 0);
    }
    g_u8[1] = (unsigned char)(((unsigned long)((*p_u32)) | (unsigned long)(0x12345UL)) ? ((unsigned long)((unsigned long)((*p_u16)) - (unsigned long)(t_u32[((unsigned char)(t_s8[((unsigned char)(v0) % 1) & 3]) ^ (unsigned char)(g_s8[0])) & 3])) ^ (unsigned long)((unsigned short)(g_s8[2]) << ((255) & 15))) : (t_s32[((unsigned short)(g_s32[1]) | 1) & 3]));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (unsigned long)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned char)fz_in[j][3], (unsigned long)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (signed char)fz_in[j][7], (signed char)fz_in[j][8]);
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

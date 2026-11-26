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
    {0x9b68UL, 0xe16bUL, 0x15374UL, 0xf58aUL, 0xc021UL, 0x14888UL, 0xaa28UL, 0x1261UL, 0x285bUL, 0x10766UL, 0x1f40UL, 0x286eUL, 0x9da6UL, 0x7fff5dfcUL, 0x1b23UL, 0x9f5fUL, 0x4516UL, 0xdead1828UL, 0xf59cUL, 0x5732UL, 0xa70UL, 0x800002afUL, 0x800085fbUL, 0xb13UL},
    {0x450bUL, 0x39d7UL, 0x6605UL, 0x6d7eUL, 0x2aecUL, 0xa0d1UL, 0x5515UL, 0xe688UL, 0x8efdUL, 0x7fff2524UL, 0x8988UL, 0x9d66UL, 0x1710UL, 0x7fff70bbUL, 0xf63UL, 0x13277UL, 0xd463UL, 0x8788UL, 0x4f40UL, 0xf88cUL, 0x315bUL, 0x4d17UL, 0x255cUL, 0xdeadc3c5UL},
    {0x8af1UL, 0xbcb1UL, 0x2e3bUL, 0x7fffc496UL, 0x7fff9b24UL, 0xb798UL, 0xbeafUL, 0xdead38a1UL, 0x1615UL, 0x52bdUL, 0xfc0aUL, 0xdc17UL, 0x12e8UL, 0x5de5UL, 0x4748UL, 0x7fff6993UL, 0xffff90f2UL, 0x15c4aUL, 0xfe55UL, 0x91e4UL, 0x7e3cUL, 0x4e74UL, 0x15e32UL, 0x11575UL},
    {0x3e58UL, 0xfaa8UL, 0x8000b653UL, 0x4cb3UL, 0xc0a0UL, 0x5b0eUL, 0x2045UL, 0x17f9bUL, 0xff11UL, 0xaa69UL, 0x2523UL, 0x7fff57f9UL, 0x7fff8fc3UL, 0x3af8UL, 0x7fff9ff7UL, 0xe4d3UL, 0x47e9UL, 0xffff3fa4UL, 0x66d3UL, 0x9809UL, 0x96daUL, 0x1fbUL, 0x21d3UL, 0xffffd79cUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xf598357aUL, 0x8173ee81UL, 0xf9675131UL, 0x9e5e06d8UL, 0x4909b16eUL, 0xbc6342d3UL, 0x8bcdb6a1UL, 0x1dc35c40UL, 0x565f7a7bUL, 0x7c69bb60UL, 0x6c4872b3UL, 0x208189aeUL, 0xeceed929UL, 0xbd4d810dUL, 0x627e5a57UL, 0x1e20a4e2UL, 0x151a0cUL, 0xeed8026dUL, 0x91bb6cb7UL, 0xa2e0171bUL, 0x2bf5e721UL, 0xc432dd8UL, 0x47a83c83UL, 0x6c62d7b1UL, 0xf5f363d2UL, 0xe1f93c24UL, 0xfeccf64UL, 0x3f256c7cUL, 0xb9b6300dUL, 0xa44f68dcUL, 0xbf01e2d6UL, 0xbd998deaUL, 0x77837353UL, 0xd53da9f4UL, 0x7defb054UL, 0xaf6b6776UL, 0x7ab62938UL, 0x2b499a0bUL, 0xb62c4181UL, 0x4fffb992UL, 0x584d5905UL, 0xdb14a738UL, 0x60b1e88fUL, 0xb33b6d23UL, 0xbbd6ba2UL, 0xd6842b50UL, 0xce8f2162UL, 0xaf06bf5bUL},
    {0x29cf17caUL, 0x7514deeaUL, 0x5316a7f4UL, 0xc9c78ce6UL, 0xf3af404eUL, 0x775fa612UL, 0x7c6364ebUL, 0x3fd6b0f6UL, 0xf63c06f0UL, 0x9e36d26bUL, 0xd6cccd62UL, 0xe41d6c38UL, 0x5aadf9e5UL, 0xcd0f3918UL, 0x8355c3bUL, 0xa9c1ba74UL, 0x2fe091baUL, 0x64e79eadUL, 0x5dbc0bebUL, 0xc0e2fca1UL, 0x95f33cbdUL, 0xf1d346e0UL, 0x50bcd4daUL, 0x7b92f938UL, 0xdda498cdUL, 0xf6e92a8eUL, 0xd851b379UL, 0x7d2c782dUL, 0xb1f1e19eUL, 0xce5e34baUL, 0xc2f8f891UL, 0xe767c4ecUL, 0x6163abe2UL, 0xd6716dc9UL, 0x4bbc72e1UL, 0x50234df2UL, 0xae4813abUL, 0x14d14e3bUL, 0x6ae1a7e9UL, 0x74ac5d73UL, 0x173dcd98UL, 0xcfcfffeUL, 0x1438604bUL, 0xcff7658eUL, 0xc68d199eUL, 0xff7816e8UL, 0x4d96a57bUL, 0x82e01342UL},
    {0xec1f6deUL, 0xb4d2aeefUL, 0xd2565da2UL, 0x5cc6c77bUL, 0x55d53252UL, 0xe5da4af8UL, 0xd05589c4UL, 0xf730435aUL, 0xf8edf468UL, 0x99ac475fUL, 0x58b949UL, 0xcadfa36UL, 0x43afbcc9UL, 0xe88c42c3UL, 0x4b07f98eUL, 0x2fbb584cUL, 0x6c13a86bUL, 0xbef55840UL, 0xd4d4b2bfUL, 0xd4d3fb1bUL, 0xf925b546UL, 0x30b3f8d9UL, 0x56098f36UL, 0x248c0a49UL, 0x26ed273bUL, 0x93d6d9a4UL, 0x50e2458aUL, 0x1301701UL, 0x458cb1b5UL, 0xd701a34eUL, 0x707653bcUL, 0x9dc16b9aUL, 0x97612618UL, 0x6a6766b3UL, 0xcaa72db5UL, 0x235ebf36UL, 0xf7d52eebUL, 0x2d680d8bUL, 0xb6713da5UL, 0xa03d0e8eUL, 0xbbffad1eUL, 0x478e007UL, 0xc97172c0UL, 0xd5458723UL, 0xab3b5b38UL, 0xc7dc5611UL, 0x437aa01eUL, 0x9447a523UL},
    {0x8cafb30eUL, 0xeba1af7aUL, 0xccd184a2UL, 0x6d7b4d43UL, 0xded8cb7UL, 0x78ef957aUL, 0xa6958265UL, 0x6963262aUL, 0x7f0744f1UL, 0x8c143891UL, 0xcc42ed73UL, 0x614158daUL, 0x7c8d4cfeUL, 0xaba9d0b0UL, 0xa2b43caaUL, 0xed487e6eUL, 0xcd6cf47bUL, 0x891443d2UL, 0x644391efUL, 0x3c66c500UL, 0xaae6d595UL, 0x8c7b8f6cUL, 0xe67420d8UL, 0xa21b8235UL, 0x3f2cce91UL, 0xb92d8c8fUL, 0x50ef2336UL, 0x54b653e7UL, 0xd2f8057bUL, 0xb8d101baUL, 0x9c530026UL, 0x942e2330UL, 0x6d6b518fUL, 0xb00c9a5fUL, 0xce616f94UL, 0x6aae3368UL, 0x930789d5UL, 0x1fadca8bUL, 0x1b9009deUL, 0x183b30bdUL, 0x7946a5e3UL, 0x33b9e61eUL, 0x57522fbeUL, 0x4bdcdf76UL, 0x2e376745UL, 0xe45256f9UL, 0x293e128dUL, 0x40745f81UL},
};

static short f0(signed char a0, short a1, signed char a2);
static short f2(short a0, signed char a1, unsigned short a2);
static signed char f3(signed char a0, short a1, long a2);

static short f0(signed char a0, short a1, signed char a2)
{
    unsigned char i1, i2, i3, i4;
    (*p_u32) -= 01;
    return 00;
}

static short f2(short a0, signed char a1, unsigned short a2)
{
    long v0 = (long)0x10000UL;
    unsigned long v1 = (unsigned long)0x8000U;
    unsigned char i1, i2, i3, i4;
    g_s32[1] = (long)(*p_u32);
    return 00;
}

static signed char f3(signed char a0, short a1, long a2)
{
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        t_u16[0 & 3] = (unsigned short)((unsigned long)((unsigned short)(t_u32[(f0(4660, 2, a1)) & 3]) << 0) - (unsigned long)(f2(g_s8[0], g_s16[0], a0)));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((signed char)fz_in[j][0], (short)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((short)fz_in[j][6], (signed char)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (short)fz_in[j][10], (long)fz_in[j][11]);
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

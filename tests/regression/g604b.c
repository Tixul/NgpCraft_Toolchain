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
    {0x793aUL, 0x9a6bUL, 0x12d1UL, 0xdead29c8UL, 0x16d9UL, 0x29e8UL, 0x1103aUL, 0x3d1dUL, 0x1d159UL, 0x1cdbfUL, 0xadfUL, 0xb1f3UL, 0xfc29UL, 0x149bUL, 0x60deUL, 0x366aUL, 0x2c3eUL, 0xfa79UL, 0xab3UL, 0x8000eb9dUL, 0xcfaaUL, 0xffff20e0UL, 0x49f3UL, 0x13703UL},
    {0x46ddUL, 0x7fff30acUL, 0xc52aUL, 0x16bd8UL, 0xa1dUL, 0x73abUL, 0x1f4cUL, 0x7fff7972UL, 0x7814UL, 0x584eUL, 0xdead8697UL, 0xdead43beUL, 0x632bUL, 0xe32eUL, 0xa0bUL, 0x1a65eUL, 0x27e4UL, 0x62baUL, 0x7fffad82UL, 0xf0ecUL, 0x899bUL, 0x8318UL, 0x7fffdb20UL, 0x12acdUL},
    {0xd366UL, 0x69a4UL, 0x80001f71UL, 0xffffc9dbUL, 0x8000469dUL, 0x5b40UL, 0xb0d7UL, 0x1689eUL, 0x3172UL, 0xa082UL, 0xd01UL, 0xcb11UL, 0x1ad31UL, 0x156adUL, 0xe464UL, 0xdead62b5UL, 0xdead2262UL, 0xb786UL, 0x5686UL, 0x18a74UL, 0x7641UL, 0x4c38UL, 0x2c8eUL, 0xd222UL},
    {0x9144UL, 0x7fff2a45UL, 0x954fUL, 0xffff32fcUL, 0xbc13UL, 0x686dUL, 0x6237UL, 0xfe94UL, 0x9feeUL, 0x7fff05c2UL, 0xeb39UL, 0xbef1UL, 0x7fff9098UL, 0x7fff383eUL, 0x183aUL, 0x4ccdUL, 0xf218UL, 0x136bdUL, 0x52b6UL, 0xfc75UL, 0xfa99UL, 0x7fff29c0UL, 0xd571UL, 0xdead7e2cUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x82698d31UL, 0x65843e15UL, 0xf95cf992UL, 0xeb5102feUL, 0x36cee34UL, 0x43a3a2b7UL, 0xcd933ad3UL, 0x9633c0fUL, 0x87ea8f58UL, 0x704c520dUL, 0x563f80f7UL, 0x9a5f7aa1UL, 0x66c6e7daUL, 0xbb987bdeUL, 0xa56e8946UL, 0x7863acf8UL, 0x764c5b3eUL, 0x65dcc7bdUL, 0x1b6604fdUL, 0xa704ea3UL, 0xa4267f59UL, 0x39d3dd98UL, 0xcddf7d3fUL, 0x25557acdUL, 0x89329d2bUL, 0x99ab23a3UL, 0x95830f16UL, 0xa98e0c34UL, 0x8362a95fUL, 0xce31e3c9UL, 0x6a684614UL, 0x213809cdUL, 0xeb1eab00UL, 0xb2747e0fUL, 0x4e99d204UL, 0x12b1d3ebUL, 0xe4adaedfUL, 0x62bbbb53UL, 0x9b096b64UL, 0x577af065UL, 0x6325aebfUL, 0xac8f70f7UL, 0x5de56f2UL, 0x2dd547e3UL, 0x5a5ec1f2UL, 0xc92462b8UL, 0xfa1ff4c5UL, 0xab992366UL},
    {0x97cdbc89UL, 0xffd6c2b8UL, 0xc7679522UL, 0x5a4cb4c9UL, 0xaf06cb6cUL, 0x9a1ed37bUL, 0xef443f28UL, 0x4d7a52f6UL, 0x79a53a66UL, 0x6eed5305UL, 0x517a0b50UL, 0x52379cbUL, 0xffafc28eUL, 0xfd8a1f66UL, 0xd5205d98UL, 0xbbc9c68UL, 0x19b967eaUL, 0x30e02d8cUL, 0xea8e6d62UL, 0x7fd91830UL, 0xb27acdeaUL, 0x4ac564fdUL, 0x4e560efcUL, 0x986e95f3UL, 0xc4d3e501UL, 0x1c74f7adUL, 0xbf7381fbUL, 0x3244830cUL, 0x1abd6517UL, 0x96010258UL, 0x3e9cb9deUL, 0xa63a1912UL, 0x58f68de1UL, 0x41df39caUL, 0x3e35829fUL, 0xbc135b7fUL, 0x63af01b2UL, 0x460f65aaUL, 0xd354ac77UL, 0x9173798dUL, 0x57bcfe74UL, 0xa0c69b0dUL, 0xafacc84fUL, 0x724afd71UL, 0xf0856ba0UL, 0x6c553296UL, 0x9df130dfUL, 0x642d8b1UL},
    {0xe6bd09c2UL, 0x914496a9UL, 0x5548d124UL, 0xd9392cf6UL, 0x8700557bUL, 0xe3745ed5UL, 0xf0a5ab6dUL, 0x4c3084bbUL, 0x1bd6a829UL, 0xa7d00af6UL, 0x512d0de6UL, 0x7df52a80UL, 0xf3b53dd8UL, 0xbb04e86UL, 0x41402b40UL, 0x70139146UL, 0x5ce11951UL, 0x4f3fa179UL, 0xcdb1174UL, 0x2f926208UL, 0x3407d31fUL, 0x5be249d6UL, 0xe0fbb472UL, 0x613bc012UL, 0x74f2da40UL, 0x5ec1d8f8UL, 0x9f07d7cfUL, 0x5d227f02UL, 0x1bca4de0UL, 0xa3be595cUL, 0x5201ec14UL, 0x4a7513cUL, 0xeaea04caUL, 0x90327658UL, 0x9891dc6cUL, 0xa0eefabaUL, 0xf5f579b5UL, 0x2e36a542UL, 0x6ae00138UL, 0xe77fa702UL, 0x61420822UL, 0xb0db7dc7UL, 0x389e22e7UL, 0xff02015aUL, 0x77296e34UL, 0x9a050e39UL, 0x1f053980UL, 0xedd5a7f5UL},
    {0x44052481UL, 0xa1424f78UL, 0x773b2e75UL, 0x48962304UL, 0x5532208aUL, 0xb83dbc83UL, 0xe57866a2UL, 0xc5241a55UL, 0xa309a1a4UL, 0xc17ebf7dUL, 0x7e8cd876UL, 0xc1402e87UL, 0xbb7ebd6eUL, 0x61909873UL, 0x76365be5UL, 0x7e76d77bUL, 0xf09c162fUL, 0x5ab2f093UL, 0x9cf04e13UL, 0xd6edc4b1UL, 0xa5d9e2ecUL, 0x5c0e6ae4UL, 0x6a8c110bUL, 0xc296c988UL, 0x1f8206ceUL, 0x1c468840UL, 0x3ac9a63aUL, 0x2b42d50aUL, 0xe3b562e2UL, 0x7dd65afdUL, 0xc485da45UL, 0x285a9f41UL, 0x89cd392aUL, 0x8117e95dUL, 0x5668705dUL, 0xcdf5d6d8UL, 0x4fc9b08UL, 0xa40861e2UL, 0x6fa1f0dcUL, 0x1ac4c1f9UL, 0xaabed618UL, 0xcf56e46UL, 0xa5fe51e3UL, 0x45f8974UL, 0x13d60ff6UL, 0x7fb8c6d6UL, 0x49eefa65UL, 0x1ee51d92UL},
};

static short f2(signed char a0, unsigned long a1, unsigned short a2);

static short f2(signed char a0, unsigned long a1, unsigned short a2)
{
    short v1 = 0256;
    unsigned long v2 = 03;
    short v3 = (short)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if (g_s16[1]) {
        (*p_u8) = (unsigned char)((unsigned char)(v2, v1, (*p_u32)) > (long)(0x10000UL));
    } else {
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
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (unsigned long)fz_in[j][7], (unsigned short)fz_in[j][8]);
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

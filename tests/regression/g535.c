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
    {0x8ebUL, 0xa2b8UL, 0x2264UL, 0xe4f6UL, 0x11a96UL, 0x7fffea50UL, 0x7472UL, 0xa3dbUL, 0xfdb0UL, 0x511dUL, 0x15975UL, 0x2265UL, 0xc247UL, 0x31f6UL, 0xffffb470UL, 0x7fff69d2UL, 0x46bbUL, 0xc86dUL, 0xb65dUL, 0x80001d03UL, 0x7fffd389UL, 0xb08fUL, 0xdeadca03UL, 0x793UL},
    {0x35f4UL, 0xab82UL, 0xd560UL, 0xdead2159UL, 0x2f2fUL, 0x186d5UL, 0xfe91UL, 0x8578UL, 0x97e0UL, 0x9305UL, 0x4cb5UL, 0x3aa7UL, 0x96b6UL, 0xfaf0UL, 0xb1bfUL, 0x834UL, 0xffff82ebUL, 0x9704UL, 0xd6cdUL, 0x26baUL, 0xf744UL, 0x6b91UL, 0x1721cUL, 0x451eUL},
    {0xffffde4eUL, 0x611eUL, 0x5077UL, 0xc937UL, 0xffffa3fbUL, 0xafbcUL, 0xdead9209UL, 0xdead4191UL, 0xdead3eaaUL, 0x9abaUL, 0x19f13UL, 0x66d7UL, 0xdead2847UL, 0xf117UL, 0xdc66UL, 0xa1f5UL, 0xca0eUL, 0xfffff49aUL, 0x7fff336bUL, 0xf975UL, 0x1ea85UL, 0x59f4UL, 0x15693UL, 0x1251UL},
    {0xa9eeUL, 0xd2c2UL, 0xffffc381UL, 0x9323UL, 0x107ceUL, 0xdead3bffUL, 0x1313UL, 0x86cdUL, 0xf53bUL, 0xc4c5UL, 0x86fcUL, 0xd464UL, 0xb30aUL, 0x4a1UL, 0x82dbUL, 0x26e2UL, 0x748eUL, 0xc384UL, 0x93a5UL, 0x7f44UL, 0x5e1UL, 0x13a39UL, 0x848dUL, 0x9ecdUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x4b49cd25UL, 0x66491c39UL, 0x841b8227UL, 0x9986b3c6UL, 0xf6c25071UL, 0x7850fe2UL, 0xe0161458UL, 0x7f5bc5acUL, 0xbbb2337bUL, 0x6096f80fUL, 0x854a191eUL, 0xb5d518e7UL, 0x8ac57518UL, 0x364e3b39UL, 0xab866cf7UL, 0x57fa0db3UL, 0x5f1ac4d4UL, 0xa8805546UL, 0x40e1da68UL, 0xaeadef9dUL, 0x8fa90793UL, 0x5648d6e3UL, 0xf02bb4caUL, 0xdeadc1a0UL, 0x850905d5UL, 0x29d46252UL, 0x958e3d7UL, 0x62c722bcUL, 0x71ba6e60UL, 0xb338dd2aUL, 0xb444b173UL, 0x3999b023UL, 0x31bf5e4fUL, 0xfca9a5fbUL, 0x3251c183UL, 0x77868460UL, 0xc3ae2c77UL, 0x6c629a64UL, 0x810d3861UL, 0xdebd21aaUL, 0x709c6230UL, 0x530375a3UL, 0xb167e112UL, 0x2c311251UL, 0x5e57f0eaUL, 0xaf8d4bb8UL, 0xac82b2b1UL, 0xf538b7UL},
    {0xe3cfd218UL, 0xcc75eaa7UL, 0xfc015210UL, 0x35bcc058UL, 0xef74a1feUL, 0x46b7f5e1UL, 0x8dc54264UL, 0x16494c1cUL, 0xbca8f2afUL, 0x169f9227UL, 0x7259dda7UL, 0x6663f5e7UL, 0x1c19da4eUL, 0x799b1403UL, 0xff286fceUL, 0xfd0692c4UL, 0xf5582b65UL, 0x226ed47cUL, 0x71cea0f2UL, 0x90b56a24UL, 0xb2a20fa7UL, 0xf48dca54UL, 0x16bd6045UL, 0x6437ba46UL, 0xfc3422f1UL, 0x903b355bUL, 0x2582bc8UL, 0x2104b259UL, 0x800069c8UL, 0x85e91c96UL, 0xc7ce4facUL, 0xa701d1d3UL, 0x6e62c67aUL, 0x2c96880UL, 0x2c910d72UL, 0x7e3aac1eUL, 0x45c487a2UL, 0xec310a2dUL, 0x4938e869UL, 0x9e9a9aedUL, 0x2a2d76ecUL, 0xd2ff7ce7UL, 0xac7b8976UL, 0xb49d01d6UL, 0x9f294980UL, 0xaf3f81c8UL, 0x5588aad2UL, 0x67fdf597UL},
    {0x113475dcUL, 0x9d5f5980UL, 0x7365587UL, 0x4f6e43cbUL, 0xae5265b1UL, 0x4c7a712eUL, 0xe52ae25UL, 0xb754cd0cUL, 0x86ac05feUL, 0x81e39c3bUL, 0x8662d553UL, 0x7601fbc9UL, 0xbaf154d6UL, 0xb892c517UL, 0xed6b425aUL, 0xaabd0401UL, 0x64aa42d6UL, 0xb25e21dUL, 0x52d052dcUL, 0x4a30ce18UL, 0xd1a40ef3UL, 0x9a162c8UL, 0x7c66596dUL, 0xa5a538b8UL, 0x627875dbUL, 0xb2faddacUL, 0x24efc435UL, 0x13e3df78UL, 0x8ec5ac46UL, 0x87a839b9UL, 0x324a8130UL, 0x19ad85a8UL, 0x62bff1ddUL, 0xf5e137b6UL, 0x909bf791UL, 0x8d9b69e0UL, 0x2285d3b3UL, 0x7a733de8UL, 0xc639e007UL, 0x763f361fUL, 0x1b26bdf8UL, 0x29ee9a1aUL, 0xcff2489eUL, 0xbef6b957UL, 0x4e9cc391UL, 0x16405e56UL, 0xe989b099UL, 0x7fb58191UL},
    {0xcbf3ef78UL, 0x9e9db043UL, 0x6405c33cUL, 0x2cc0be02UL, 0xdc239259UL, 0x86dcae53UL, 0x572d3b85UL, 0xaaa2b9d5UL, 0xde87d11aUL, 0xbf064bb2UL, 0xd19799dbUL, 0xf0cd6069UL, 0xb337d2bdUL, 0x2a71e647UL, 0x7840e165UL, 0xf1eb3889UL, 0x8692f5cbUL, 0xa6fabe3UL, 0x20d6acaUL, 0x5be2277dUL, 0x72cc53b7UL, 0x5ddda917UL, 0x29c56769UL, 0xfc795a99UL, 0xdcab4fbbUL, 0x591f657cUL, 0x1fc930e5UL, 0x9be8f7bcUL, 0xbf65ab7eUL, 0xf98bfbbdUL, 0x8f9d4469UL, 0x2226324UL, 0x50c09e08UL, 0x75db8d3UL, 0xbe160371UL, 0x4b52affdUL, 0x2c72456UL, 0xae5ff31bUL, 0x9d509e2dUL, 0xbd816d7eUL, 0xd27c5964UL, 0xd86164c3UL, 0x5038ad72UL, 0x8329ad00UL, 0x379a7bf5UL, 0x12dc6556UL, 0x43afae50UL, 0x66d5bb2aUL},
};

static long f2(unsigned char a0, long a1, signed char a2);

static long f2(unsigned char a0, long a1, signed char a2)
{
    unsigned char i1, i2, i3, i4;
    if ((unsigned short)((unsigned long)(g_u32[1]) + (unsigned long)(7)) ^ (unsigned short)(a2)) {
        for (i2 = 0; i2 < 3; i2++) {
            t_u16[0 & 3] = 00;
        }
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
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (long)fz_in[j][7], (signed char)fz_in[j][8]);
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

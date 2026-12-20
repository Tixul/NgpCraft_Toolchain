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
    {0xee03UL, 0x13cfUL, 0x6a97UL, 0x3049UL, 0xffff1d87UL, 0xf2f8UL, 0xc7d3UL, 0xe5e6UL, 0x80000854UL, 0x9806UL, 0xdb87UL, 0xefdUL, 0x81c1UL, 0x64b5UL, 0xdeade77eUL, 0xffff0f21UL, 0x13ecUL, 0xb95dUL, 0xa8feUL, 0x171cUL, 0x798UL, 0xdead212eUL, 0x8eb0UL, 0x8ca0UL},
    {0x1f511UL, 0x8000df84UL, 0x6d4cUL, 0x8000a11cUL, 0x7fffc47aUL, 0x8a2cUL, 0x9fc2UL, 0xffffbe1aUL, 0xe41UL, 0x58a1UL, 0x7fff33f1UL, 0x1fd3UL, 0x44b7UL, 0x7c9UL, 0xdeadce9bUL, 0xf435UL, 0x80000cf1UL, 0x665aUL, 0xf26fUL, 0x87dbUL, 0x80001bd3UL, 0x368bUL, 0x6316UL, 0x1daaeUL},
    {0x8385UL, 0x3266UL, 0xd974UL, 0x1f811UL, 0x3a85UL, 0x18c23UL, 0xc4e5UL, 0x54cdUL, 0xdeadb6cbUL, 0x2c29UL, 0x2bcaUL, 0x4e6fUL, 0x9b73UL, 0xb027UL, 0x17806UL, 0x7fff4a70UL, 0xabd8UL, 0xa5faUL, 0xf775UL, 0x1817dUL, 0x9883UL, 0x1f6abUL, 0xdead0b27UL, 0x89acUL},
    {0x4ffbUL, 0xf3f7UL, 0x406bUL, 0xb5a8UL, 0x921aUL, 0x267fUL, 0x853bUL, 0x3442UL, 0x1eda6UL, 0x4206UL, 0xdead0748UL, 0x15958UL, 0x298dUL, 0x7ffff2b5UL, 0x7fff7d3cUL, 0x7ffffe0aUL, 0xb07dUL, 0x3985UL, 0x5aacUL, 0x9540UL, 0xf0c1UL, 0xd9caUL, 0xdd3bUL, 0xc4b3UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x2369af62UL, 0x7a0ad015UL, 0x8e2f6f83UL, 0xb4bd68afUL, 0xbf2a249dUL, 0xb225f237UL, 0x3eed7b04UL, 0x5e75a383UL, 0x9232861bUL, 0x45de86d6UL, 0x867ae3a1UL, 0x168fb041UL, 0xc02497a8UL, 0xf2760d3bUL, 0x53e69483UL, 0x76261e4aUL, 0x3ba796f8UL, 0x7b3880d6UL, 0xeab7d48fUL, 0x7869a99cUL, 0x442f4598UL, 0x28c83191UL, 0x535cf3eeUL, 0x1cf60b04UL, 0x34edd30UL, 0xf65bf3bUL, 0x1eea7718UL, 0x6e1eb702UL, 0xf2095cffUL, 0x9a6397a2UL, 0x93ea50bcUL, 0x13fec7ffUL, 0xcc6ab175UL, 0x11581042UL, 0xb5e948c5UL, 0x24976bb8UL, 0x2e26bffaUL, 0x66e18071UL, 0xd86dbabdUL, 0xdee8f3c3UL, 0xfb91cb8eUL, 0x8775708fUL, 0xd92c7c9cUL, 0xd077f29eUL, 0x82b09c8eUL, 0x5bf9de4cUL, 0x833a9321UL, 0x528a8dd3UL},
    {0x9911e035UL, 0x37881e56UL, 0xdb46abbfUL, 0xbe7946aaUL, 0xcdfaf2daUL, 0x7e8bc360UL, 0xecdc3440UL, 0xf91f62c1UL, 0x976ce3a1UL, 0xbb525329UL, 0x946923f9UL, 0xeb45682dUL, 0x2ec8c9a0UL, 0xc4cb4195UL, 0xc710ff72UL, 0xc5c45672UL, 0x7a1edec7UL, 0x7bd28c9dUL, 0x16e2149eUL, 0x68da5497UL, 0xfde618e4UL, 0xd43ba282UL, 0xbe93201dUL, 0x19202f3UL, 0x464cbee2UL, 0x9f80f829UL, 0x284dd413UL, 0xbfbab192UL, 0x660ba047UL, 0x2faf6e50UL, 0x8450493fUL, 0xcb78f0b1UL, 0x76334dcfUL, 0x59c6f0a5UL, 0x715d7a87UL, 0x64d5562fUL, 0x790d7030UL, 0x22c56b37UL, 0x1048b2fbUL, 0xf7bd8784UL, 0x818d9a9eUL, 0x45c653e8UL, 0x8ecb825bUL, 0x354e6b7fUL, 0xba52a25dUL, 0xbd930901UL, 0x4d8b9a3UL, 0xd4dd9217UL},
    {0x4710e5dfUL, 0x6a6ba265UL, 0xe6e954d0UL, 0x3dcd0209UL, 0x884f4649UL, 0x9c38570bUL, 0x1a04e0feUL, 0x6c4fa819UL, 0x5a016c4UL, 0x211ddfb4UL, 0x56c64bf5UL, 0x156ca198UL, 0xf4f7a319UL, 0x357973a7UL, 0x689fee2aUL, 0x1943c3eeUL, 0x124b4477UL, 0xd78f3684UL, 0xefa61ea5UL, 0x5d4ca368UL, 0x31dfe8bfUL, 0xf6703a32UL, 0x2826ad4eUL, 0x3a6562e5UL, 0xef967a92UL, 0x275ec55dUL, 0x676ac285UL, 0xce31994dUL, 0x5bf999e8UL, 0xfbb64b24UL, 0xf0af1a80UL, 0x866b3565UL, 0xb0ae4f43UL, 0x5231d12eUL, 0x889612aUL, 0x71bfeed9UL, 0x96732379UL, 0x4588c456UL, 0x2371df8UL, 0xc81941a3UL, 0x61c8d383UL, 0x797fae2aUL, 0x6a38e6d9UL, 0x435687c7UL, 0x3d67bf5fUL, 0x5e704034UL, 0x25725397UL, 0x2af1a809UL},
    {0x9ba45a17UL, 0x19b053cdUL, 0xe978a2e3UL, 0x51f8b3fcUL, 0x9ee8d0b9UL, 0x56c88321UL, 0xc5c795cfUL, 0xa1acb59cUL, 0x45a6787dUL, 0x34b755f0UL, 0x9fe77dbeUL, 0xd5c53793UL, 0x1ecb0d11UL, 0xab2859a8UL, 0xa8c456a8UL, 0x51e43a36UL, 0x66ccce5fUL, 0x5a778bebUL, 0xa046d2f7UL, 0xdf6e2338UL, 0xb5f377fbUL, 0x993ccef7UL, 0xd936c336UL, 0xd40369acUL, 0x47d8b6b8UL, 0x2c5757fUL, 0x5b5fd996UL, 0x75b82550UL, 0xf320f4e8UL, 0xafe80ad5UL, 0xbd89067UL, 0x30ac254cUL, 0xd4382dacUL, 0xa89622a1UL, 0xdbbb0aa6UL, 0xc0c9f1ffUL, 0xedfe03bfUL, 0x96acb277UL, 0xd48d783cUL, 0x16ab46f7UL, 0xa194fc8UL, 0xf417475UL, 0xf0afa60aUL, 0xec099bdcUL, 0x539e7cbfUL, 0x8f1b8a95UL, 0xf91184bdUL, 0xc2ca3b04UL},
};

static signed char f0(unsigned long a0, unsigned char a1, signed char a2);

static signed char f0(unsigned long a0, unsigned char a1, signed char a2)
{
    signed char v0 = 0127;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 5; i1++) {
        a1 = (unsigned char)((unsigned long)((unsigned long)(00 + (unsigned long)(g_u32[1])) >> (((unsigned char)(*p_u16) % ((unsigned char)(*p_u16) | 1)) & 31)) | (unsigned long)(t_u8[(0xffffU) & 3]));
    }
    t_s16[0 & 3] = (short)(a1);
    if ((short)((unsigned short)(*p_u8) + 00) >= (long)(g_s16[3])) {
    } else {
    }
    return (signed char)(t_u32[(v0) & 3]);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (unsigned char)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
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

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
    {0x8820UL, 0x51ecUL, 0xba2cUL, 0x146e6UL, 0x47d1UL, 0x357UL, 0xd519UL, 0x393cUL, 0xeba3UL, 0x59bUL, 0x6aa6UL, 0x4bbeUL, 0x5a1fUL, 0xf8d9UL, 0x7fff6704UL, 0x11ccUL, 0x6cdaUL, 0xcb2cUL, 0x80003ed1UL, 0x7a75UL, 0x2c08UL, 0xc231UL, 0xdead5f92UL, 0x243aUL},
    {0x6256UL, 0x27e1UL, 0x18d7eUL, 0x572UL, 0x7fff10b5UL, 0x8515UL, 0xa996UL, 0xf11eUL, 0x13f6UL, 0x9a7fUL, 0x66b1UL, 0x1842fUL, 0xf1efUL, 0x8000c921UL, 0x8b0eUL, 0xfdc3UL, 0x2cf5UL, 0xae9cUL, 0xaa7UL, 0x13c2UL, 0xb4f4UL, 0xe243UL, 0xffffcc0bUL, 0xf75dUL},
    {0x7fff9172UL, 0xcd1fUL, 0x7fff7066UL, 0x7fff872cUL, 0xd14dUL, 0x7fffe31eUL, 0xdeadd009UL, 0x9d85UL, 0xdeade0b1UL, 0x77b6UL, 0x4f9bUL, 0x539dUL, 0xc467UL, 0xdeadbb3cUL, 0x8000d9d5UL, 0x4903UL, 0x7ba9UL, 0xdeadd28cUL, 0x7fff8516UL, 0xfb31UL, 0x3ba0UL, 0xe734UL, 0x8000220cUL, 0xd500UL},
    {0xffff19c6UL, 0x3da8UL, 0x9fceUL, 0x1c8cUL, 0x945aUL, 0x261UL, 0xffff4d5aUL, 0x7fff503dUL, 0x3256UL, 0xe7fdUL, 0x540bUL, 0x3a2fUL, 0x6fe2UL, 0x8000c217UL, 0x82e9UL, 0x48f4UL, 0xe19bUL, 0x320bUL, 0x6afbUL, 0x9e03UL, 0x9996UL, 0x31bcUL, 0x1fd80UL, 0x80003e72UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x83a021fbUL, 0x26137eaeUL, 0x28cd6bb9UL, 0x1be361a0UL, 0x2fe260b4UL, 0xed905deUL, 0xa68f119UL, 0x5cfc7fa8UL, 0x16eb0f28UL, 0x4331c095UL, 0x307ea3c7UL, 0xf5d79f93UL, 0x2c7dcf56UL, 0x796e98caUL, 0xe3fa2f29UL, 0x83115c5fUL, 0x3f6091eaUL, 0x31dbbf6aUL, 0xf4f42f87UL, 0x1c4aad09UL, 0x41f81c3dUL, 0xee03c788UL, 0x1d321984UL, 0x862b5690UL, 0xfaae18e4UL, 0xe8bb6f1eUL, 0x883b079aUL, 0x20c0c991UL, 0x14be2668UL, 0x7ec52728UL, 0x60f10220UL, 0xacd28217UL, 0xc61b42a6UL, 0x3608e333UL, 0x533e204eUL, 0x4ff480d9UL, 0x74000fb8UL, 0x942ed8b9UL, 0xd51f47b3UL, 0x1a3c6b05UL, 0x5c87078aUL, 0x38415033UL, 0x9ad667bcUL, 0xb09d80fbUL, 0xe5eb35c2UL, 0x9671d547UL, 0x173faa50UL, 0x69752c19UL},
    {0x20da8aaeUL, 0x418bc661UL, 0x8b62bd20UL, 0x9492f0d0UL, 0x17dff0fbUL, 0x1e71d026UL, 0x8e4a9d1UL, 0x726c279aUL, 0xb997eafbUL, 0xd20c954aUL, 0x8d5f3a50UL, 0xd0b8cfcbUL, 0x53f250bUL, 0xea9af1a4UL, 0x7533d9b4UL, 0x83d96865UL, 0x3aa8869bUL, 0xc80deab2UL, 0xafd56fb5UL, 0xe00b3b4UL, 0xfe537e4aUL, 0x6fa8d13dUL, 0x34e17d53UL, 0xc148e930UL, 0x3efc14ccUL, 0xbd66becfUL, 0xc1e1c8c8UL, 0x45c652f9UL, 0x6368f606UL, 0xacebabd5UL, 0xd0f9f4dfUL, 0x58769339UL, 0xe28b34daUL, 0x6a13cd69UL, 0xc0d6d916UL, 0x96e3dc88UL, 0x3d912089UL, 0x35a90e42UL, 0x1c133cUL, 0x183e1316UL, 0xf0dac3fbUL, 0x29c4df9UL, 0xcad65301UL, 0x54220d56UL, 0x360684bdUL, 0x775eedd1UL, 0x8af5ae4aUL, 0xe0109e7fUL},
    {0x5936a24dUL, 0x9936d754UL, 0x71d0cd2dUL, 0x94bb1f93UL, 0xd1a6a7e2UL, 0x1aeef26cUL, 0x3be65feUL, 0xb5a85991UL, 0xa760c568UL, 0x99ff69d2UL, 0x66c1da44UL, 0xac51bda6UL, 0xbd5c1805UL, 0x98f33064UL, 0x535c81eUL, 0xca79c916UL, 0x28c27ad2UL, 0xc7097579UL, 0xb962b593UL, 0xe578acf9UL, 0xf24b050aUL, 0x20429c78UL, 0x349a3b64UL, 0x8dc14e4bUL, 0x58e60756UL, 0x70862dd0UL, 0x9c6d593eUL, 0x2dedf54fUL, 0xd3fba89eUL, 0xbd6f8b7eUL, 0x89a441d1UL, 0x64d637aaUL, 0x90c3d395UL, 0x168f0e20UL, 0xd02f40dbUL, 0x5a4838b7UL, 0xd30061d5UL, 0xbedac9efUL, 0x27fb810UL, 0x85855f08UL, 0xeae97844UL, 0x1a59cf4cUL, 0xb1553b03UL, 0x8593b9bUL, 0x86bb2b11UL, 0xbcb23240UL, 0x4b606efaUL, 0xd90251daUL},
    {0x4e6f3c97UL, 0x72fdb1d1UL, 0xfb992524UL, 0xee9f6d72UL, 0x2f54b879UL, 0xaca77ef5UL, 0xdf7a39c2UL, 0x29fe5a35UL, 0xc5d64a02UL, 0x156fc92dUL, 0x24b4b945UL, 0x24ecf15cUL, 0x102e3659UL, 0x9fc66b7aUL, 0x2da53a55UL, 0x590c6a84UL, 0x8818ee3eUL, 0xbd8eb9bcUL, 0xf774b29bUL, 0xf00ab765UL, 0xfac49ce7UL, 0xad2927faUL, 0xc1948b09UL, 0x6c31972fUL, 0x8ba780c8UL, 0x4307ad19UL, 0x7d95008dUL, 0x2afd1e7dUL, 0x96a4726eUL, 0xd493ed40UL, 0x33210868UL, 0xaa984b45UL, 0xf146d5eUL, 0x5c5af785UL, 0xbb7ca043UL, 0xe11b307eUL, 0x4cdd437aUL, 0xd3c6facdUL, 0x51392a23UL, 0x52e38a07UL, 0x62c1cf06UL, 0xb158bf12UL, 0x988f041dUL, 0xea3bfa95UL, 0x8f91d86eUL, 0x1128e5e9UL, 0x993d94d9UL, 0xa4a5afb1UL},
};

static unsigned long f2(long a0, long a1, signed char a2);

static unsigned long f2(long a0, long a1, signed char a2)
{
    unsigned short v0 = (unsigned short)0x80000000UL;
    signed char v2 = (signed char)0x8000U;
    unsigned char i1, i2, i3, i4;
    return (unsigned long)((unsigned long)((unsigned long)((unsigned long)(32767) - (unsigned long)(a1)) ^ (unsigned long)(*p_u32)) | (unsigned long)(t_s8[0 & 3]));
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
        fz_res[j * 8 + 2] = (unsigned long)f2((long)fz_in[j][6], (long)fz_in[j][7], (signed char)fz_in[j][8]);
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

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
    {0xaf6dUL, 0x6947UL, 0x42dfUL, 0x7fff74acUL, 0x5021UL, 0x8000766cUL, 0xb1ceUL, 0xffff2560UL, 0xa0a4UL, 0xdbe9UL, 0xafe7UL, 0xf379UL, 0x7fff0073UL, 0xe23eUL, 0x13aa7UL, 0x3b0eUL, 0xc263UL, 0x17a16UL, 0x80000e29UL, 0x5ce4UL, 0x641eUL, 0x7fff28edUL, 0x7bbeUL, 0xdeadca21UL},
    {0xffff62e6UL, 0xdeadcf39UL, 0x2454UL, 0xe9f9UL, 0xe4f1UL, 0xffff46c4UL, 0x98UL, 0x2642UL, 0xf2eUL, 0x7fff6b90UL, 0xe980UL, 0x6086UL, 0xdeadccd8UL, 0xb82eUL, 0x5a1cUL, 0x31daUL, 0x85b5UL, 0x11555UL, 0xa56cUL, 0xa57cUL, 0xae03UL, 0x800047e6UL, 0x2510UL, 0x1e47cUL},
    {0xa143UL, 0x7fff0e09UL, 0x2d5aUL, 0x5acaUL, 0x23eaUL, 0xa79bUL, 0x12dcUL, 0x8000bed3UL, 0xbcabUL, 0x1cdbaUL, 0x1ada1UL, 0xe031UL, 0xa99UL, 0xaff5UL, 0xdbccUL, 0x4c9eUL, 0xb110UL, 0xdead1d85UL, 0x716bUL, 0x1ccf4UL, 0x9680UL, 0x7c4dUL, 0xc352UL, 0x18acUL},
    {0x4cc2UL, 0x516UL, 0xab82UL, 0x4f98UL, 0x6044UL, 0x5c4fUL, 0x9310UL, 0x80006198UL, 0x2064UL, 0x8000c524UL, 0xce6UL, 0x1d91fUL, 0x50aaUL, 0x80007dddUL, 0x37e2UL, 0x1d729UL, 0x337aUL, 0x423fUL, 0x3a0aUL, 0x1deb3UL, 0xf45eUL, 0xa0ebUL, 0xbe2dUL, 0x1d8UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x352118a8UL, 0xd2d024fbUL, 0xd3605e6dUL, 0x809dcd14UL, 0x4329fe98UL, 0xb3030f29UL, 0xfef608e2UL, 0xd1072385UL, 0x6b7c93f3UL, 0xafd61b1cUL, 0x4eed1663UL, 0xef5198f0UL, 0x6d7c029aUL, 0x1e215f11UL, 0xd8b4ee6UL, 0xb4da897eUL, 0xdafa138dUL, 0x5062e04dUL, 0xc2c38dd7UL, 0xea674cf4UL, 0xb2ca7efaUL, 0x6b963a6aUL, 0xdaccf7aeUL, 0xec2161e2UL, 0x1d76c281UL, 0x8ea48f22UL, 0x467244dbUL, 0x65d3b93bUL, 0x18b834e3UL, 0x1112281UL, 0x2b7393e5UL, 0x661c7504UL, 0xeb0c2da8UL, 0x5c1c7fa2UL, 0x152fd9f9UL, 0xcb7d62e0UL, 0xffb96fc3UL, 0x202c2046UL, 0x4fa37f87UL, 0x32ad5f62UL, 0xc94b64a5UL, 0x75b49cffUL, 0x9a83aa8aUL, 0x3e759d26UL, 0x2266439UL, 0x9b4dec24UL, 0x7de76f9UL, 0x24f7dcf1UL},
    {0x688b66acUL, 0x9ef68281UL, 0xc4c05215UL, 0x3004c231UL, 0x34f61962UL, 0xbdcc32a4UL, 0x8546d241UL, 0xb64d4405UL, 0x9a1478d6UL, 0x8ceaf8b7UL, 0xea59b4ceUL, 0xe8da9cb4UL, 0xc243fa3aUL, 0xfe04e274UL, 0x1c19f66aUL, 0x70b2f949UL, 0x5fb81bb2UL, 0x44606113UL, 0x7161d1e7UL, 0xdbe496daUL, 0xf5b08db8UL, 0x70d70cc6UL, 0xc8275fa0UL, 0xa3ee9c3aUL, 0x5c1fc39bUL, 0xcadf85c5UL, 0xde9117bfUL, 0xabf72220UL, 0x3a1f396UL, 0x960fc127UL, 0x58a45c87UL, 0x8cf9d794UL, 0x6fcc1582UL, 0x7a8a8440UL, 0xcaf769b3UL, 0x14bf5f81UL, 0xdca8d520UL, 0x6be5e7f0UL, 0xb71cbc62UL, 0xd0741755UL, 0x959067a3UL, 0x3c2b441cUL, 0x31e2df68UL, 0xa78b6c05UL, 0xaa8a790UL, 0x750cb6fbUL, 0x768f479bUL, 0x14249b15UL},
    {0x8886e240UL, 0x74808e54UL, 0xaee154c0UL, 0x67099b6aUL, 0xb70ec288UL, 0x173e59b9UL, 0x2ce1db16UL, 0xea260a70UL, 0x93bea0d5UL, 0x96417f0UL, 0xa77c7bb9UL, 0x43c51218UL, 0x471da7f6UL, 0xc5af9e75UL, 0x12617097UL, 0x8aad13e7UL, 0xca1b228fUL, 0x537913fcUL, 0xe253fe7cUL, 0xd65cc056UL, 0x54920de6UL, 0x9bbd5930UL, 0x77273620UL, 0xbd8b5c2bUL, 0x90999f41UL, 0x397270ceUL, 0xc83faaaUL, 0x4d9c78cdUL, 0xf7d5e47aUL, 0x96a2a5b2UL, 0x3f05e489UL, 0x15e6dbdcUL, 0x73cde7cfUL, 0x17b008c5UL, 0x3266258eUL, 0xe7d3b173UL, 0xa94775caUL, 0x1dc1913eUL, 0x7a86ebefUL, 0x19ced91dUL, 0x96d752b9UL, 0xd912df43UL, 0xae77fb4eUL, 0x309091adUL, 0xa6e8e47cUL, 0x5e7967beUL, 0xd535faf5UL, 0xb6c72aabUL},
    {0x8f40dd35UL, 0xb0575b99UL, 0x571a8ba6UL, 0xf15eb7deUL, 0x21d6365eUL, 0x84aa9122UL, 0xca0e57bcUL, 0x83666a5eUL, 0xd110cebbUL, 0x6fc0dd79UL, 0x8e684e6dUL, 0xfa42e4b1UL, 0x2d621c2fUL, 0x33d99df8UL, 0xdab969b8UL, 0xfef1828eUL, 0x4cb024a5UL, 0x42baa4b8UL, 0x8a3b0f41UL, 0x74a7bb8aUL, 0x9c1ab21cUL, 0x7d1706ceUL, 0x3b6b887fUL, 0x970f2fdbUL, 0xf2a1b2c2UL, 0xea264f3bUL, 0x3256f210UL, 0x9f22fe0fUL, 0x50bed6c9UL, 0x125e1057UL, 0xdce81664UL, 0x1c7f264cUL, 0xf213c772UL, 0x8566815eUL, 0xbdfda9e7UL, 0xa40992a7UL, 0x22e68b40UL, 0x1796516aUL, 0xa94a33beUL, 0xc86a06b0UL, 0x9cc4ea42UL, 0xb12e111bUL, 0x36c30ec9UL, 0x1c4eb943UL, 0xbfec6b68UL, 0xe5697835UL, 0xf3f93abfUL, 0x63016c26UL},
};

static short f2(unsigned char a0, signed char a1, unsigned long a2);
static short f3(short a0, signed char a1, unsigned short a2);

static short f2(unsigned char a0, signed char a1, unsigned long a2)
{
    unsigned short v1 = (unsigned short)0x8000U;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
        t_u8[(g_s16[3]) & 3] = 00;
    }
    return 00;
}

static short f3(short a0, signed char a1, unsigned short a2)
{
    unsigned char v1 = (unsigned char)0x8000U;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
        if ((short)(1) >> (((unsigned long)(*p_u8) < 01) & 15)) {
        } else {
            g_s8[0] = (signed char)((unsigned char)(00 - (unsigned char)1) >> (1 & 7));
        }
    }
    return (short)(0);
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
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (signed char)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (signed char)fz_in[j][10], (unsigned short)fz_in[j][11]);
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

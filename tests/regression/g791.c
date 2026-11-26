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
    {0xa498UL, 0x6eadUL, 0xaa3aUL, 0x1edaUL, 0x798aUL, 0x1f11cUL, 0xd805UL, 0x7312UL, 0x17fUL, 0xdead1114UL, 0x6097UL, 0x4f8UL, 0xa4f9UL, 0x2114UL, 0x1eefUL, 0xdeada4ffUL, 0x7fffcc8eUL, 0x76beUL, 0x203fUL, 0xf615UL, 0x1d58bUL, 0x670fUL, 0xc7a2UL, 0x7a09UL},
    {0x6996UL, 0x7fffa9eaUL, 0xdead20f0UL, 0x8000b12fUL, 0x11205UL, 0x800085a0UL, 0xa881UL, 0x5ae6UL, 0x6d21UL, 0x9fa9UL, 0x54f2UL, 0x9df3UL, 0x1658UL, 0x50e2UL, 0x1665UL, 0x8d5eUL, 0x12190UL, 0x1847UL, 0xffffd497UL, 0x1b5caUL, 0xdeadebd7UL, 0x80000c3aUL, 0xffff0b21UL, 0xbe43UL},
    {0x1e035UL, 0xffff0174UL, 0x703UL, 0x3f82UL, 0x2ec1UL, 0xd1ebUL, 0x3a7bUL, 0xdead8257UL, 0x46eaUL, 0x1d7cUL, 0xe9ccUL, 0x7b9aUL, 0x9716UL, 0xffffd188UL, 0x14ecUL, 0x7fff98bcUL, 0x522dUL, 0xd842UL, 0xffff731bUL, 0x800025daUL, 0x8b5cUL, 0x633eUL, 0x7fff6d09UL, 0xfffffb21UL},
    {0x91fcUL, 0x8000dba7UL, 0x92cdUL, 0xcbe1UL, 0x1346dUL, 0xe10cUL, 0x6423UL, 0x521fUL, 0xf121UL, 0x4877UL, 0x5cc1UL, 0xbfbeUL, 0xce5fUL, 0x894eUL, 0xbd71UL, 0x7b1eUL, 0xdc4eUL, 0x94f4UL, 0x15444UL, 0x15bfUL, 0xd469UL, 0x4122UL, 0xffff1715UL, 0xdff1UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x4e79359fUL, 0x9123f853UL, 0x86f64a95UL, 0x6ddc8a8dUL, 0x1e21bdd3UL, 0x63c0ea40UL, 0x85bc2ad8UL, 0xe7ced10eUL, 0x45ed2f01UL, 0x84611028UL, 0xdfe0f86aUL, 0xf0b02027UL, 0x5feac826UL, 0x318c11b8UL, 0x4fadc1faUL, 0xa30252edUL, 0xe0675a16UL, 0xa00fa2daUL, 0x4a04fc71UL, 0x2da44463UL, 0x530263d2UL, 0x6ce39772UL, 0x6789cab7UL, 0xf20b3406UL, 0x569a2e1aUL, 0xe454aab5UL, 0xba524953UL, 0x2d27cd67UL, 0xd9823c96UL, 0xd04e35acUL, 0xd8e5cb9dUL, 0x218cd6bdUL, 0x34b2d35cUL, 0x81fb352cUL, 0x1bac9171UL, 0xb3f7931UL, 0x7e56771dUL, 0x97d95b8eUL, 0x80814fccUL, 0xf23214d4UL, 0x92060c35UL, 0x71bd920UL, 0xed4b97dcUL, 0x6dcccd80UL, 0xa8ed158UL, 0xd3969c6dUL, 0x6d25d929UL, 0xd2021308UL},
    {0x196d8475UL, 0x53409c7cUL, 0x5414741dUL, 0xe8d5e57fUL, 0x4aa7d8daUL, 0x3d7f6daeUL, 0x680ecc83UL, 0xd2ea680UL, 0x35ecd21bUL, 0xb299c27fUL, 0x85877f2dUL, 0xd8e22bafUL, 0x874e10c6UL, 0x127dfc89UL, 0x96803839UL, 0xb3e147dfUL, 0x98ddf716UL, 0x7cb46545UL, 0x36bbac24UL, 0xe123a640UL, 0xbd2e4ffeUL, 0x45adaebUL, 0x9c5ae5a0UL, 0x421ffa8UL, 0x4d3702f6UL, 0xed7bb103UL, 0xc5723887UL, 0x21b8c797UL, 0x16176038UL, 0x8a16acb1UL, 0x2b9c6052UL, 0xa2b46f67UL, 0x86c87226UL, 0xea764ce1UL, 0x1c341634UL, 0xc9146d7aUL, 0x917b5642UL, 0x981d31caUL, 0x1ba9dcUL, 0x946f5bbcUL, 0xa4a9f40eUL, 0x6e61cf3fUL, 0x6f2820bfUL, 0xed0fe87eUL, 0x7763e655UL, 0x7f4d41b4UL, 0x178f1679UL, 0x3e9bcc8eUL},
    {0xf38f0a8fUL, 0x4243375eUL, 0x8bcc70c0UL, 0xf7834727UL, 0xd572e98bUL, 0x9e847d32UL, 0x88d92db1UL, 0x3ac80e45UL, 0xdb0fbcc2UL, 0xda3aaf65UL, 0x5a2fc1d9UL, 0x53d9ebe4UL, 0x582e5469UL, 0x33aeeb7cUL, 0x16c28f36UL, 0x2748639bUL, 0x3f5205a8UL, 0xdc8f06f6UL, 0x4ca1e6f9UL, 0xc43e4511UL, 0x50e08574UL, 0xbe08023fUL, 0xfe11a13eUL, 0x1502567bUL, 0x7deb7f5eUL, 0x4e3b8f34UL, 0x11fd7dd1UL, 0x68be301cUL, 0x8b3d35edUL, 0x60f0120cUL, 0x17836ffeUL, 0x2904be88UL, 0xa40194a3UL, 0x3a04249dUL, 0xd796b661UL, 0xef233250UL, 0xd6e89690UL, 0x5b586015UL, 0x2ae33efaUL, 0xdde2f4deUL, 0xaeffa6dcUL, 0xde0202aeUL, 0xebe94134UL, 0xa62b6d76UL, 0x2d31c0beUL, 0x15257dbcUL, 0xe4504edeUL, 0x19e03f4aUL},
    {0xc1f85b56UL, 0xf8b78076UL, 0xac697eafUL, 0xa94342d1UL, 0xfd5fed93UL, 0x2910ae9cUL, 0xff41a0e9UL, 0x5aa0af7fUL, 0xe5767b2UL, 0x5f663eUL, 0xcdb658beUL, 0x1ab97cf5UL, 0x894a921cUL, 0xbc4d0b7eUL, 0xa6eefa0dUL, 0x80b7e19UL, 0xb43c79a0UL, 0xdff2d3cfUL, 0xf101ac30UL, 0x2f337a8bUL, 0x7c20de1UL, 0x9247e32cUL, 0xc62ea071UL, 0xc41ad0e3UL, 0x9cbd3390UL, 0x9c13b42fUL, 0xe3ff395eUL, 0x3959e92fUL, 0xbab2d6cbUL, 0xc77736feUL, 0x9ee9f4dUL, 0x47543591UL, 0x626dee09UL, 0xe4fdd746UL, 0xe05c960fUL, 0x542d967cUL, 0xaab055d0UL, 0xd44b3cb6UL, 0x19e97dc3UL, 0x575f2b23UL, 0x3d1c6e98UL, 0xf41e6f05UL, 0xa0386940UL, 0x9622e973UL, 0x570f84a2UL, 0xd294fccfUL, 0xed0b790UL, 0x883a822eUL},
};

static short f5(long a0, signed char a1, unsigned char a2);

static short f5(long a0, signed char a1, unsigned char a2)
{
    unsigned long v1 = 00;
    long v2 = 00;
    unsigned char i1, i2, i3, i4;
    t_s32[0 & 3] = (long)((unsigned long)t_s32[(*p_u32) & 3] | (unsigned long)(t_u32[(3) & 3]));
    v2 = (long)((unsigned long)v2 - 00);
    for (i1 = 0; i1 < 2; i1++) {
        (*p_u8) &= (unsigned char)((unsigned long)(v1) >> ((g_u16[1]) & 31));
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
        fz_res[j * 8 + 5] = (unsigned long)f5((long)fz_in[j][15], (signed char)fz_in[j][16], (unsigned char)fz_in[j][17]);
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

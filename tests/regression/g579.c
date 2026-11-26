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
    {0xe57bUL, 0x1d491UL, 0xf8c6UL, 0x3d04UL, 0x3063UL, 0x4fcdUL, 0xffffa545UL, 0xcad5UL, 0xa049UL, 0xc1e0UL, 0x616UL, 0xc64aUL, 0x3284UL, 0x112f8UL, 0xdb19UL, 0x7fffc0faUL, 0x80000cb9UL, 0xabe3UL, 0x36a6UL, 0x1829UL, 0x8365UL, 0xdeadfdceUL, 0x6776UL, 0x3ff5UL},
    {0xa12dUL, 0xdead7c08UL, 0x72eeUL, 0xa6acUL, 0x2adUL, 0x24d7UL, 0x17cfUL, 0x1ffeeUL, 0x261eUL, 0x937aUL, 0x7447UL, 0xe318UL, 0xc1f6UL, 0xa560UL, 0x19645UL, 0x7fff97b4UL, 0xdead0467UL, 0x596cUL, 0xd81UL, 0x7ffffdb1UL, 0x6a0bUL, 0xffff9f95UL, 0x8000da87UL, 0x10a19UL},
    {0x57cdUL, 0x24d6UL, 0x6fdfUL, 0x7451UL, 0x42f7UL, 0x8000d113UL, 0x8000e9f9UL, 0x7d76UL, 0xed29UL, 0xf133UL, 0x7fff81e0UL, 0x229eUL, 0x3685UL, 0xe54aUL, 0xc7e8UL, 0x263aUL, 0x4ff9UL, 0x13a3UL, 0x80005fcaUL, 0x5b38UL, 0xe5c3UL, 0xcedfUL, 0x8000a5cfUL, 0xb7e1UL},
    {0x9bfdUL, 0x45c3UL, 0xffff06c4UL, 0x8d59UL, 0xe891UL, 0x7fffc61cUL, 0xb100UL, 0xdfb0UL, 0x1680bUL, 0xdead2f9dUL, 0x1d55fUL, 0x4cddUL, 0x1bccaUL, 0xffff1a66UL, 0xf465UL, 0x8b3dUL, 0x7b50UL, 0x49ddUL, 0x8f45UL, 0xbc2dUL, 0x7775UL, 0x194cbUL, 0x32a2UL, 0x84b5UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x34bb6608UL, 0x15176d8eUL, 0x4480afeeUL, 0xf8d8ec6dUL, 0x1db9beb1UL, 0x7507e510UL, 0x70bc6c03UL, 0xe32e028fUL, 0x9eb2f2e3UL, 0xde076664UL, 0x7e252686UL, 0x74fb49e0UL, 0x3a06bd2dUL, 0xc70f88aUL, 0x8250b3c8UL, 0x83538f1dUL, 0x328c17c3UL, 0xed6682daUL, 0x43a07f9bUL, 0x82b942c6UL, 0xffd7aaffUL, 0x4f83161dUL, 0x7b854cedUL, 0xf7e4d819UL, 0xa24d3c05UL, 0x91dd56aeUL, 0xfea27671UL, 0x4b99b400UL, 0xbe500755UL, 0x4815f286UL, 0x2ede6ddfUL, 0x10059b8UL, 0x62262f36UL, 0x8d027fb1UL, 0xf19847a1UL, 0x13ac6a1cUL, 0xf288e41eUL, 0xf875322UL, 0xa120645bUL, 0x4e6459c8UL, 0x9af0294cUL, 0x1d199ad8UL, 0xd49e5faaUL, 0xadd279b1UL, 0xcd7e0835UL, 0xf5cefe1eUL, 0x7f33ea8aUL, 0xada79e4eUL},
    {0xcbf8d070UL, 0x775c5ebbUL, 0x851339f6UL, 0xc9e4d184UL, 0x4100198dUL, 0xcab8714fUL, 0xc1d936eUL, 0xb1f4f848UL, 0xe25493fcUL, 0x1ad9e72bUL, 0x2f08850dUL, 0xed918b51UL, 0xedb654ffUL, 0x8344e021UL, 0x62d46d19UL, 0x5c8d9e19UL, 0x978ea735UL, 0x6bb11039UL, 0xb9d38474UL, 0x70879e40UL, 0xd52374ecUL, 0x9290d8bcUL, 0xe6dfb3ceUL, 0xefc0753cUL, 0x56abad3bUL, 0xcdfe5d7eUL, 0x5119363fUL, 0xe6721a38UL, 0xd4c66ee8UL, 0xf7d5752cUL, 0xed7de693UL, 0x5f4c726fUL, 0x7ad76d27UL, 0xbdc2c796UL, 0xf09b79adUL, 0xb744e592UL, 0x87e98024UL, 0xfea6bec3UL, 0xa2a03feUL, 0xe2b94376UL, 0xbc8a2addUL, 0xb70d1811UL, 0xeb467eeaUL, 0xf1f337cfUL, 0xc8ccf33fUL, 0x95eca0d0UL, 0xd245cd97UL, 0x2b24bdf0UL},
    {0x8440041bUL, 0x4d47feeeUL, 0x67c13920UL, 0x987c1037UL, 0x3b0337a3UL, 0x72de817fUL, 0x346309b3UL, 0x43a03633UL, 0xcc8ae9c5UL, 0xcd73f4eUL, 0x696ed3c2UL, 0x66dbfa00UL, 0xfdd970a3UL, 0x379f5f33UL, 0x95eabccfUL, 0x13a641eUL, 0xa4e3cde6UL, 0x7c9fb2bUL, 0xf3e45b5eUL, 0x8e38762aUL, 0xb7e396b1UL, 0xf2d55467UL, 0x915ce24fUL, 0x85f854ceUL, 0xaf71ed73UL, 0x7ac30eceUL, 0x5538c905UL, 0x489d7327UL, 0x4d837e47UL, 0xafdb9974UL, 0x106e4f0fUL, 0xaf562b9UL, 0x64afb0e6UL, 0x39b45bafUL, 0x73a9f967UL, 0xc5ba6b1bUL, 0x3544029aUL, 0x7949ec12UL, 0x4218c2dbUL, 0xcd4c154cUL, 0x9693ab1fUL, 0x729f86f1UL, 0xd2926e52UL, 0x15832d64UL, 0xfa51f194UL, 0xd1e4e326UL, 0xd7d8ab99UL, 0x164e12f3UL},
    {0x41eec27bUL, 0xa31043b0UL, 0xbd97317fUL, 0xd7a2890fUL, 0xe61fb5abUL, 0x763dc1e4UL, 0xc67ac925UL, 0x485fad81UL, 0x66ef82afUL, 0xef243a8cUL, 0xcabc10deUL, 0x6d84ac01UL, 0xe8604db3UL, 0x7e21985aUL, 0x76ce28bbUL, 0xbdc0c29bUL, 0x249d0b34UL, 0xa8149742UL, 0xa1f673e9UL, 0x36535b4UL, 0xe3d11394UL, 0x2b204b3dUL, 0xa0e0aef9UL, 0x807db5b5UL, 0x3dc466f9UL, 0xdb9b6c35UL, 0x9efc5bd9UL, 0x6dc1d56UL, 0x2d8688f2UL, 0xeea0187UL, 0xfebb095UL, 0x4599abe0UL, 0xc3830f2aUL, 0x5745ceb5UL, 0xabe9f09eUL, 0xdd5cfe0dUL, 0xd5c8c0d2UL, 0x943fe4bUL, 0x53695c1UL, 0xdbddf53aUL, 0xd0a6e97bUL, 0xa9b72f84UL, 0x81753bf9UL, 0xbc0511c3UL, 0x94ef83a8UL, 0x8fc8fc16UL, 0xc242f90aUL, 0xdee0b58bUL},
};

static unsigned short f1(unsigned long a0, signed char a1, long a2);
static short f2(unsigned long a0, short a1, short a2);

static unsigned short f1(unsigned long a0, signed char a1, long a2)
{
    unsigned char i1, i2, i3, i4;
    t_u8[1 & 3] = (unsigned char)(a0);
    return 00;
}

static short f2(unsigned long a0, short a1, short a2)
{
    unsigned short v0 = (unsigned short)0x8000U;
    short v1 = (short)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    t_u16[(01 << ((t_u8[1 & 3]) & 7)) & 3] = (unsigned short)((unsigned long)(f1(0, 0, 0)) >= (unsigned char)(((g_u16[1]) & 7) ? 0 : (00 >= 00)));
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
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (signed char)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (short)fz_in[j][7], (short)fz_in[j][8]);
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

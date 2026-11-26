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
    {0xdead576cUL, 0x6d14UL, 0xb4abUL, 0xf43fUL, 0x814dUL, 0xd338UL, 0x167eUL, 0x480cUL, 0x6e75UL, 0xf747UL, 0xdead69b1UL, 0xdeade934UL, 0x116baUL, 0xbc5bUL, 0x6958UL, 0xdeadc16cUL, 0xfffffb1dUL, 0x7764UL, 0x2d46UL, 0xe22cUL, 0x4309UL, 0xdead7919UL, 0x5481UL, 0x4dfbUL},
    {0x4e08UL, 0x6ed3UL, 0xf693UL, 0xdead65d0UL, 0x455dUL, 0xcef2UL, 0x6e20UL, 0x653eUL, 0x8000e9e2UL, 0xffffee18UL, 0xd962UL, 0x86d5UL, 0xd6f9UL, 0xe154UL, 0x22e6UL, 0xd426UL, 0x3dbbUL, 0x16d68UL, 0xb9fbUL, 0xdead24fdUL, 0xeeb7UL, 0xf1fcUL, 0x1efaUL, 0x195fUL},
    {0x12d7UL, 0x4948UL, 0x94e5UL, 0x80009630UL, 0x9930UL, 0x1a87UL, 0x80001c01UL, 0x13ecUL, 0x90eaUL, 0x15c4UL, 0xc45fUL, 0x80006512UL, 0xdeade10bUL, 0x69b1UL, 0xbb99UL, 0x433UL, 0x10bfUL, 0x8c54UL, 0xa304UL, 0x15b82UL, 0x1370UL, 0xf765UL, 0xdead19c5UL, 0x80005eadUL},
    {0x40e8UL, 0x9ae1UL, 0x1777UL, 0x8c56UL, 0xffff48a1UL, 0x7fff9185UL, 0x547cUL, 0xdead3276UL, 0xfdd7UL, 0xdb00UL, 0x6804UL, 0xdb4fUL, 0x80003c0bUL, 0x10c1UL, 0xb0ffUL, 0xdead7abfUL, 0x80009566UL, 0x3764UL, 0xe78eUL, 0xfe33UL, 0x16ed5UL, 0xde81UL, 0x29a6UL, 0x1eae9UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xa1f68680UL, 0x15caad8aUL, 0xd2988c10UL, 0xf3010eaeUL, 0x2f019a6UL, 0x4b64daUL, 0x573a0b3UL, 0xd6f3433UL, 0x297863a9UL, 0x5e5896aUL, 0x2b0751b8UL, 0x4eced8ccUL, 0xa58fd7acUL, 0xc353b3dcUL, 0xb718ff6fUL, 0xd3c59b4bUL, 0x1b61e07fUL, 0xdfa9c6edUL, 0x6ebe61f2UL, 0x7051b79UL, 0x56219bf5UL, 0x31fbf825UL, 0x903d83fdUL, 0x8973be2bUL, 0x3d48dd85UL, 0xc764d3b9UL, 0xd090e479UL, 0x20230a7cUL, 0x746b9a5cUL, 0xb6f9c0dcUL, 0x7d314f3fUL, 0x11f52009UL, 0xb6dc6e6aUL, 0x848be5d1UL, 0x54ba3d30UL, 0x225151e1UL, 0x462d6572UL, 0x4030eca5UL, 0xdbd00928UL, 0x46d73a2aUL, 0xb996d720UL, 0xa15ae9b1UL, 0x188f27c4UL, 0x62cf5d7fUL, 0x7b7b3f5bUL, 0x33be46ecUL, 0xc677ee5bUL, 0xd3472cfbUL},
    {0xfb5733ecUL, 0x7361b8dbUL, 0x38de7ffaUL, 0xa61ccf80UL, 0x57375177UL, 0xf7e391cbUL, 0x8fa3425eUL, 0x2dd8dcfbUL, 0x6e2fb663UL, 0xc5a3c97dUL, 0xae6c3fe1UL, 0xf4a55da5UL, 0xb56625f9UL, 0x709aac28UL, 0x92f8b7b4UL, 0x880a0adUL, 0x49e2c23aUL, 0x551ec718UL, 0x4eb4cccdUL, 0x93d0ee65UL, 0xf6dbdb79UL, 0xe84760cfUL, 0x36a8059UL, 0x83ecfeabUL, 0x2ecc08eUL, 0xebb88b9fUL, 0xb611633eUL, 0x8a964d05UL, 0x197f1cb2UL, 0x34af67e2UL, 0x803ad9e5UL, 0x23822b11UL, 0x2dccf375UL, 0x485415cbUL, 0x85b3233aUL, 0x5e0e54fdUL, 0x5d4262aeUL, 0x45318398UL, 0xe46116efUL, 0x3782515bUL, 0xd67ad7b1UL, 0xc47384UL, 0x299f4754UL, 0x8bbbd3c8UL, 0xecd7ba01UL, 0xc9f817aaUL, 0xdea6fc9UL, 0xe5b3fe41UL},
    {0x9c7fcfb5UL, 0x8e0c7160UL, 0x9f93898bUL, 0x81213da2UL, 0x52fb229dUL, 0x73abc705UL, 0xa2b31be4UL, 0x85eb49f7UL, 0x872e2e3cUL, 0xee0d6ac4UL, 0x1c76fad8UL, 0xabb6b6bdUL, 0x284fcbcaUL, 0x71c597f2UL, 0xc774e59dUL, 0x60d6b30aUL, 0x35ed320aUL, 0xbe4c6fb1UL, 0x20453c33UL, 0x48f5c96eUL, 0xd115ff1eUL, 0xa3d6341dUL, 0x50e0e0b3UL, 0x7642a8f8UL, 0xd6329cacUL, 0x9a76be2dUL, 0x193a033cUL, 0x43ad0978UL, 0xf26f6999UL, 0x93213537UL, 0xe0967d9eUL, 0x5bcb10cbUL, 0x2ab49202UL, 0x15fd43a2UL, 0xad783bccUL, 0x5b9a69b3UL, 0xc5336931UL, 0x46707811UL, 0x9f562dceUL, 0x46003e62UL, 0x19fcb752UL, 0x141bb1b7UL, 0x84a1acc6UL, 0x4e563d40UL, 0xee61c0a8UL, 0x1d561450UL, 0x69d5b96dUL, 0xe8d0c2feUL},
    {0x7a3c8d3eUL, 0xc6e1324UL, 0x7ac1df32UL, 0x21d3797aUL, 0x73a13500UL, 0xfc989f2aUL, 0x9da81d7aUL, 0xb122dcabUL, 0x198a3467UL, 0xdfcedf78UL, 0xf61f7ecaUL, 0x71b42aeUL, 0xe5527f49UL, 0x8cdd1c24UL, 0x1fca9157UL, 0xd01694daUL, 0xfe72c90fUL, 0xff2bfUL, 0x6ddd9c65UL, 0xb21d49bfUL, 0xbab1b011UL, 0x5ef0321dUL, 0xd23e2847UL, 0x28de63afUL, 0xd63a448UL, 0x24c10d7fUL, 0x6cee2414UL, 0xa5e5322bUL, 0x29d26d66UL, 0x85cf97f2UL, 0x2dc24a5bUL, 0xed6b8e93UL, 0xe29f6876UL, 0xa8bb238aUL, 0x8923cb2dUL, 0x67dc077eUL, 0xfb6e428UL, 0x98e6ed8dUL, 0xb31c235dUL, 0x9dd11e50UL, 0xe281eac4UL, 0xe8c41fe3UL, 0xe84d911dUL, 0x9830538aUL, 0x1ab26bf2UL, 0xca1a635eUL, 0x5b99e4faUL, 0x732b3fdaUL},
};

static signed char f7(short a0, unsigned char a1, unsigned long a2);

static signed char f7(short a0, unsigned char a1, unsigned long a2)
{
    long v0 = (long)0x80000000UL;
    unsigned long v1 = 1128;
    short v2 = (short)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    t_s32[(a0) & 3] = (long)((unsigned long)((unsigned char)((long)(v2) >> ((v1) & 31)) | 1) - (unsigned long)(00 - (unsigned short)(g_u32[3])));
    t_s8[0 & 3] = (signed char)(v0);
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
        fz_res[j * 8 + 7] = (unsigned long)f7((short)fz_in[j][21], (unsigned char)fz_in[j][22], (unsigned long)fz_in[j][23]);
        fz_emp[j * 8 + 7] = fz_empreinte();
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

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
    {0x5c67UL, 0xdead1bf0UL, 0x8f56UL, 0x79f8UL, 0x9239UL, 0x80006c0eUL, 0x7471UL, 0x418aUL, 0xdead05eeUL, 0xa89bUL, 0x8000c8a3UL, 0xe69UL, 0x80008548UL, 0x3eeaUL, 0xcab6UL, 0xe2d4UL, 0x7fff7454UL, 0x4ffeUL, 0x6006UL, 0x7fff02e0UL, 0xffff0a5eUL, 0x2aa9UL, 0x7076UL, 0xce4dUL},
    {0xca5fUL, 0xac5cUL, 0x8d0UL, 0xe8c9UL, 0x7fff2b72UL, 0xa32bUL, 0xfd74UL, 0xd8ebUL, 0x6a14UL, 0x1a70UL, 0xffff62e0UL, 0x130b7UL, 0x8269UL, 0x10fdUL, 0x80000fc6UL, 0xb500UL, 0xaf41UL, 0x54bdUL, 0xcdb2UL, 0x1513aUL, 0x2c40UL, 0xfd6fUL, 0x3798UL, 0xdeadb032UL},
    {0xffff9626UL, 0x6b26UL, 0x375bUL, 0x13b2bUL, 0x9e2UL, 0xaf66UL, 0x17bdUL, 0xffffca9bUL, 0xf89UL, 0x7cc5UL, 0xdead2d1fUL, 0x11769UL, 0x5658UL, 0x8000900dUL, 0xffff3defUL, 0xc6dfUL, 0x6b6aUL, 0xe57eUL, 0x15c1UL, 0x3707UL, 0xb12eUL, 0x8cecUL, 0x97beUL, 0xe17bUL},
    {0x86a4UL, 0x1b497UL, 0xf5ceUL, 0x1f5cbUL, 0xdeada87dUL, 0x80006a99UL, 0x7fff7fceUL, 0xb38cUL, 0x1f636UL, 0xdfdcUL, 0x7fff2c2aUL, 0x6ec9UL, 0xdeaddf3bUL, 0x4868UL, 0xfffffe98UL, 0x8000118eUL, 0x3537UL, 0x291fUL, 0x7ffffd16UL, 0x951bUL, 0xd0b4UL, 0x3d0bUL, 0x3496UL, 0x7fffadffUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x6d4804a6UL, 0x36eebb2dUL, 0xe5722927UL, 0x219a3d90UL, 0x644414eUL, 0x6fec4c18UL, 0x9409563cUL, 0x672320d1UL, 0xb3e03851UL, 0x391af10eUL, 0xba4dba3eUL, 0x39176704UL, 0x2d117feaUL, 0xa8e570b0UL, 0x3e21323aUL, 0xf67003f4UL, 0x51328fe0UL, 0x1961f45bUL, 0x63c619f2UL, 0xf1ed2301UL, 0x1b5533a2UL, 0x8ae94a6bUL, 0x431e1862UL, 0xc72e3bebUL, 0x7dc85ce7UL, 0x1f79368eUL, 0xc1fe58dUL, 0x973a8074UL, 0xaf28b223UL, 0x259f3299UL, 0xc0eaab95UL, 0xe337d88UL, 0x1e472e28UL, 0x9cac350fUL, 0x37b13b56UL, 0x1d317c5fUL, 0xac3b62c9UL, 0xd19fb9ebUL, 0x5f938a30UL, 0xbaf785c2UL, 0x3e8c698eUL, 0x5a0f2887UL, 0xfd593730UL, 0x480f22bcUL, 0x9562bac1UL, 0x482cdeabUL, 0x6723ed26UL, 0x5a3b5cf6UL},
    {0xfd62ef3UL, 0x78dd1aeeUL, 0x65528010UL, 0x17ca1bebUL, 0xa2bd9799UL, 0xf9e3b4efUL, 0xab0d9ef9UL, 0xf68c8ed8UL, 0xa8919870UL, 0xe78bdcaUL, 0x94d2814bUL, 0x7024aeeeUL, 0x397e48d3UL, 0xfd0a5329UL, 0xf2a0502cUL, 0x57a8f44cUL, 0xa3e20cacUL, 0x5b13204aUL, 0xffe77c9dUL, 0xcb497f4fUL, 0x2abd1a79UL, 0xe32319ccUL, 0xfe9c4080UL, 0xf2671d32UL, 0xfb768da8UL, 0xc8f3008cUL, 0x50aa30a5UL, 0xf74ef0e0UL, 0x9c501cdfUL, 0xf826283dUL, 0x54996b9bUL, 0x5b2d2608UL, 0x25d639caUL, 0x88f33588UL, 0xe0cce98cUL, 0x9c9b9b0bUL, 0xbd03c1f7UL, 0x94ea20cdUL, 0xdc5750ddUL, 0xc9660c3bUL, 0xc7482999UL, 0x166810a9UL, 0xf9b62c03UL, 0x1c93733dUL, 0x6f6af18UL, 0x4512b17dUL, 0xe9042a2aUL, 0xadbaf3eaUL},
    {0x7b196bd5UL, 0x7c4f162dUL, 0x6bce2037UL, 0x20dffa4eUL, 0x9a6d1e68UL, 0x3f46568UL, 0x3cfcb000UL, 0xfbaf0823UL, 0x64053e64UL, 0x990fac52UL, 0x53839e89UL, 0x6c10c59bUL, 0x430278feUL, 0x97af035fUL, 0xe16443ffUL, 0x3c4dba7fUL, 0xb318020dUL, 0x787f4e8cUL, 0xe607fa1dUL, 0xa8d99e89UL, 0xe181e7e6UL, 0x965436b0UL, 0xbe011f0UL, 0xbda93d6dUL, 0x7c443a53UL, 0x9d499f99UL, 0x11029276UL, 0x30f5fcb3UL, 0x4aa09faUL, 0x83ceceb3UL, 0x93ac6bbfUL, 0x246583a1UL, 0xcf43c497UL, 0xe7ade69cUL, 0x7ad11c28UL, 0xa487ef11UL, 0x1950a6a1UL, 0x6d771bddUL, 0xfcddec1eUL, 0xb78af9d9UL, 0x385529c6UL, 0x3305da22UL, 0x26674713UL, 0x287a0070UL, 0x3f451d9dUL, 0xa187419cUL, 0x7c3d53f6UL, 0xb9270381UL},
    {0x11675719UL, 0xa22ad120UL, 0xfb65df5UL, 0x6942e158UL, 0xec4aa999UL, 0xdfdd9816UL, 0x6f922b3cUL, 0x9c7e9ac7UL, 0x18297d22UL, 0xe8beb7b9UL, 0xb81dcfa9UL, 0xd3163157UL, 0x6b4b83a9UL, 0x2da46836UL, 0xbde52987UL, 0xca27b240UL, 0x775c27b4UL, 0x435986c5UL, 0xb007098eUL, 0x14766ae2UL, 0x5b3f710bUL, 0x1dcced19UL, 0x76bfb15eUL, 0x3e7cede9UL, 0xcb2c10c4UL, 0x4959dd04UL, 0x49f954b1UL, 0x2fc1b9c2UL, 0x468e4f7UL, 0x7ba928ebUL, 0xf0332c8dUL, 0xfbb94259UL, 0xe6ae80ceUL, 0xbebe94b3UL, 0xd3c09e82UL, 0xa0681ae0UL, 0x3f918cedUL, 0x5ae8238dUL, 0x2eeba807UL, 0x39cd2242UL, 0xe3a6043eUL, 0xc1726932UL, 0x5839a389UL, 0x674424acUL, 0x98204d0dUL, 0x20e1523cUL, 0xa0087c4aUL, 0x6169dc69UL},
};

static unsigned long f1(short a0, long a1, unsigned long a2);
static short f7(unsigned short a0, signed char a1, signed char a2);

static unsigned long f1(short a0, long a1, unsigned long a2)
{
    unsigned char i1, i2, i3, i4;
    return (unsigned long)(a0);
}

static short f7(unsigned short a0, signed char a1, signed char a2)
{
    long v0 = (long)0x80000000UL;
    unsigned short v1 = 1128;
    unsigned long v2 = 0256;
    unsigned char i1, i2, i3, i4;
    g_u16[0] = 00;
    return (short)((unsigned long)(~(unsigned short)(t_s8[1 & 3])) & (unsigned long)(f1(((signed char)(v2) >> (0 & 7)), (v1), 0)));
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
        fz_res[j * 8 + 1] = (unsigned long)f1((short)fz_in[j][3], (long)fz_in[j][4], (unsigned long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned short)fz_in[j][21], (signed char)fz_in[j][22], (signed char)fz_in[j][23]);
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

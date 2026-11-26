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
    {0xdead5352UL, 0xdead1345UL, 0x1c38fUL, 0xbf16UL, 0x134e9UL, 0x18f95UL, 0xa6c5UL, 0x9306UL, 0x7fff728eUL, 0x183cfUL, 0xdead4d78UL, 0x12dceUL, 0xe461UL, 0x54ddUL, 0x1482UL, 0xb378UL, 0x64d3UL, 0x6c24UL, 0xdead3203UL, 0x669eUL, 0x1903cUL, 0x26f3UL, 0x5a3cUL, 0x8000b3d4UL},
    {0xd451UL, 0x1aa2eUL, 0xb499UL, 0xb3d0UL, 0xc9fcUL, 0x141deUL, 0x1650bUL, 0x1176eUL, 0xe598UL, 0x8936UL, 0xffff2aa3UL, 0xc5afUL, 0xd7b7UL, 0xc612UL, 0x4f64UL, 0x80003adcUL, 0x1fb75UL, 0x7de8UL, 0x377fUL, 0x1ed4UL, 0xcae1UL, 0x21d3UL, 0xd0e2UL, 0xb7abUL},
    {0x19b5aUL, 0xde79UL, 0x80001da1UL, 0x6182UL, 0xd7e3UL, 0xdead2f6fUL, 0x4389UL, 0x49fdUL, 0x84a8UL, 0x16a91UL, 0xebc3UL, 0xb801UL, 0xf7aaUL, 0xa5b8UL, 0xdead5fb4UL, 0xb11UL, 0x1cc9UL, 0xdcd9UL, 0xe352UL, 0xf00fUL, 0x9b06UL, 0xc018UL, 0x195c6UL, 0xdead624fUL},
    {0x19bcfUL, 0x5f8eUL, 0x4378UL, 0xa48aUL, 0x80004094UL, 0xe5dbUL, 0x398UL, 0x894bUL, 0x80001ca4UL, 0xf544UL, 0x45beUL, 0xdee8UL, 0xdeadea35UL, 0x6094UL, 0xdeadde06UL, 0x15a9UL, 0xbeecUL, 0x7d68UL, 0x8fe5UL, 0x1ff1UL, 0x77e3UL, 0xdb70UL, 0xb2e9UL, 0x2967UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x66e63b34UL, 0x23433f2UL, 0xa880aa17UL, 0x2d4fc3dUL, 0x70e1a773UL, 0x53240145UL, 0xe1efacccUL, 0x255993deUL, 0xc3a24ad0UL, 0xbf2dc320UL, 0x1155dfacUL, 0x5dedb566UL, 0xe86c6701UL, 0x567d71d8UL, 0x4433eaecUL, 0x900a587dUL, 0xa3e4008dUL, 0x953663f1UL, 0x3f3e4e0UL, 0x156d12aUL, 0xbed73c06UL, 0xb6258e9cUL, 0x46ec61eaUL, 0xf67b39a6UL, 0x63133718UL, 0x5b7df028UL, 0x607039e6UL, 0xbc711a69UL, 0xaaad1301UL, 0xca27f423UL, 0xad229b7fUL, 0x13640a40UL, 0x6f0d6460UL, 0xe540b59cUL, 0x288be78eUL, 0x9b1a40dbUL, 0xb9dca553UL, 0x1bb2d90aUL, 0x169715aaUL, 0xaacb2e60UL, 0xabe8f2aaUL, 0x869e0abcUL, 0xb55de6e2UL, 0x963a9714UL, 0xfd719ef0UL, 0x44fa6eaUL, 0xdaf39f69UL, 0xb9182b1fUL},
    {0x1d193814UL, 0xb33ee80eUL, 0x54c7c4deUL, 0x19afaea4UL, 0xee828d54UL, 0x934f6ea7UL, 0x289198c9UL, 0xb0a2f6a7UL, 0xc0172a30UL, 0x4e456fa2UL, 0x8d37ba67UL, 0x926ae39eUL, 0x248c07a1UL, 0xcae97c0fUL, 0x80db6506UL, 0x73dee26bUL, 0xd7edb28bUL, 0x435281e2UL, 0x38b49521UL, 0x6f217e2cUL, 0x35a85bc5UL, 0xfdd2a284UL, 0xfda87fa0UL, 0xb43d335aUL, 0xa646840bUL, 0x1474ba12UL, 0xc5029fb2UL, 0xe2532ba3UL, 0x8dee1834UL, 0x5c7f525dUL, 0x331cb9cfUL, 0x70b2fd49UL, 0x9a522630UL, 0x6754ae0cUL, 0x2819f3a5UL, 0x7f1364abUL, 0x5bca6826UL, 0xcb9a41ecUL, 0x671ccc00UL, 0x475a99c5UL, 0x865c2bd1UL, 0xf4d60d77UL, 0xe296a78bUL, 0xc1224213UL, 0xd8a32be0UL, 0x9ba8066bUL, 0xad03e0c7UL, 0x865daf43UL},
    {0x685f01eUL, 0x9645d0eeUL, 0x91e3163aUL, 0x31ef82a8UL, 0x7063ea63UL, 0xe31bc65dUL, 0xea9b0dcdUL, 0x6581b5ddUL, 0xa0c8b6e2UL, 0x31602e3cUL, 0x83d011fcUL, 0x1fdfe690UL, 0xefd93b4dUL, 0xbf64a61dUL, 0xa3b689d1UL, 0xcd173947UL, 0xc873c8e7UL, 0x5611a231UL, 0x19adafeeUL, 0xec550a2eUL, 0x6e9dfbc6UL, 0x3acb282eUL, 0x29f64982UL, 0x4efafd71UL, 0x2fce70ffUL, 0x1cf9229cUL, 0x5ee886fdUL, 0xdf999fa0UL, 0xcc5c6b0UL, 0x69b05604UL, 0x55da2f89UL, 0x31c626c6UL, 0xae3b8913UL, 0xdc36fc2bUL, 0x6375337cUL, 0xf058fd68UL, 0xf7195dacUL, 0x99ec520bUL, 0x87e75859UL, 0x685bc7d7UL, 0xff82882eUL, 0x15a1a5c0UL, 0x5e844e0UL, 0x2162637dUL, 0x1fb75d71UL, 0xf4229922UL, 0xc24ff483UL, 0xf6734664UL},
    {0x67de22c9UL, 0x8ee4cd8aUL, 0x92548f18UL, 0xb7d50dc0UL, 0x4cbfb4d2UL, 0xc1d5f0b4UL, 0xe3260c5dUL, 0x422634a5UL, 0xcc946b97UL, 0x2137a946UL, 0xbc54d2bdUL, 0xc29bcc28UL, 0x25db086fUL, 0xeaaf634bUL, 0xa1e10f4eUL, 0x40a67bbeUL, 0x1b1b903dUL, 0x8178ebd8UL, 0x6c1e9650UL, 0x7806322fUL, 0xad677d92UL, 0x583de5ccUL, 0x9f654045UL, 0x35e70d3fUL, 0xfb30d232UL, 0xe4653af8UL, 0x2138e1f5UL, 0x783e33f2UL, 0xf081e69UL, 0x83cbc517UL, 0x7bedbab3UL, 0x395dee6cUL, 0xf87f668cUL, 0x55ea31e2UL, 0x325545d8UL, 0xf5212e9UL, 0x88fd80c2UL, 0x2144b50dUL, 0x53bac9ddUL, 0x786a352fUL, 0xb356b83aUL, 0xeca281bfUL, 0xda9ad402UL, 0x56d60dadUL, 0xd535bb1dUL, 0x1beb1aeaUL, 0x831a38a1UL, 0x9579e52aUL},
};

static unsigned long f4(signed char a0, signed char a1, short a2);
static unsigned long f5(unsigned long a0, unsigned short a1, short a2);

static unsigned long f4(signed char a0, signed char a1, short a2)
{
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned long f5(unsigned long a0, unsigned short a1, short a2)
{
    long v0 = (long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (0) {
    } else {
        (*p_u32) = (unsigned long)(f4(g_u16[0], 4660, a0));
    }
    if (00 >= 00) {
        for (i2 = 0; i2 < 3; i2++) {
            a0 = (unsigned long)(t_u32[1 & 3]);
        }
    } else {
    }
    return (unsigned long)(a0);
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
        fz_res[j * 8 + 4] = (unsigned long)f4((signed char)fz_in[j][12], (signed char)fz_in[j][13], (short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned long)fz_in[j][15], (unsigned short)fz_in[j][16], (short)fz_in[j][17]);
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

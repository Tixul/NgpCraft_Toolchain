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
    {0x4047UL, 0xd098UL, 0xffff445dUL, 0x5d84UL, 0xc945UL, 0xffff2407UL, 0xea46UL, 0x8ab8UL, 0xfa2aUL, 0x800048f4UL, 0x85a1UL, 0x11d3bUL, 0xe1c3UL, 0xc87aUL, 0xfb1eUL, 0x54dUL, 0x7fff6eafUL, 0x9eaUL, 0xed15UL, 0x10449UL, 0x80007179UL, 0x11073UL, 0xd18dUL, 0xa621UL},
    {0x5aa0UL, 0xa3faUL, 0x16ef1UL, 0x13d75UL, 0x66e1UL, 0x7fffb8f5UL, 0x7987UL, 0xffff2b5aUL, 0x3d35UL, 0x1db18UL, 0xb8c3UL, 0x1b08UL, 0xe5cfUL, 0x7d59UL, 0x17a6UL, 0x7131UL, 0xbf22UL, 0x891eUL, 0x1c9bUL, 0xa372UL, 0x5382UL, 0x6e79UL, 0xcde5UL, 0xb418UL},
    {0xd6afUL, 0xda93UL, 0x1500UL, 0x6358UL, 0x14c54UL, 0xbab5UL, 0x807bUL, 0x5c72UL, 0xc935UL, 0x4472UL, 0x7cb2UL, 0x1d1fUL, 0x962dUL, 0xdead8035UL, 0x6f0fUL, 0x4eccUL, 0x8f57UL, 0x6098UL, 0xefe7UL, 0x93baUL, 0xe9a5UL, 0x9f75UL, 0xce0cUL, 0xd927UL},
    {0xffff2252UL, 0xdeadcbcaUL, 0x8d31UL, 0xa9c4UL, 0x902dUL, 0x7a3UL, 0x4e4cUL, 0x1c801UL, 0x7fff6b9eUL, 0xebb7UL, 0x1a30cUL, 0x1c800UL, 0x1ff49UL, 0x4605UL, 0x7fff0110UL, 0x7fffe30dUL, 0x438dUL, 0x7fff330cUL, 0xdeadde0aUL, 0x98a9UL, 0xf9ccUL, 0xdca9UL, 0x6a44UL, 0xdead5c72UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x66bcea9cUL, 0x5fafd4f2UL, 0xf505b523UL, 0x4c05a02bUL, 0x13c161aUL, 0x739b2b47UL, 0xaf827bfUL, 0xbe2c1a90UL, 0x6761ff56UL, 0x8ba2120eUL, 0x10ee5e03UL, 0x1e9548efUL, 0x21279c29UL, 0x949c2872UL, 0x5fb989a5UL, 0xed230512UL, 0x81088da8UL, 0x9cfc71a2UL, 0x98007eaeUL, 0x559a2aadUL, 0x330ec623UL, 0xaf30035bUL, 0xe4132523UL, 0xfc7f1dbfUL, 0xf91513c3UL, 0x309ba738UL, 0x521d0a66UL, 0xd75307deUL, 0x5f4348c4UL, 0x817bdd66UL, 0xfa098c4cUL, 0x55559b6UL, 0x75c28ee5UL, 0x53a3e77bUL, 0x95721b17UL, 0xf3e71e95UL, 0x7b61e85eUL, 0x4e84660eUL, 0x97c31f2aUL, 0x83afc490UL, 0xb0f431b0UL, 0x4861db65UL, 0x424c4fbeUL, 0xb58957c1UL, 0xcb92188cUL, 0x168d2c4fUL, 0x6a96d533UL, 0xc1968b5aUL},
    {0x9b0afafdUL, 0x2a59e01dUL, 0xcfc09c15UL, 0x8e7934acUL, 0xac3c6af4UL, 0x6cab5573UL, 0x5e588912UL, 0xfcf57986UL, 0x9d7a6882UL, 0x79c7437fUL, 0xf8b36cfUL, 0x73b6f85eUL, 0x11d10fb4UL, 0xb2121176UL, 0x2b65f155UL, 0xb92fa33UL, 0x8a09d9d1UL, 0x9d95ef65UL, 0x77f7824UL, 0x8f693284UL, 0x127605acUL, 0xd825a431UL, 0xfa3f34bbUL, 0x471afddeUL, 0xabd508b2UL, 0x100875f7UL, 0x35e85818UL, 0xf0a789deUL, 0xe31f408cUL, 0xe944db39UL, 0x7238eb19UL, 0x2d4aba1aUL, 0xb03780d4UL, 0x944c700dUL, 0x498d6019UL, 0x9f557dc5UL, 0xd2b7614aUL, 0x42b98ed4UL, 0x3ad7e4baUL, 0x13f02fbUL, 0x7786c5a2UL, 0x786e4130UL, 0x420b7252UL, 0x17ade8a0UL, 0x158aa634UL, 0x315299e8UL, 0xbe1e5465UL, 0xd298f1faUL},
    {0x35784c3bUL, 0xc7c0c6eeUL, 0x276563d4UL, 0xa75191caUL, 0x1abf6218UL, 0x446e2dc4UL, 0x5d3e7ccfUL, 0x48e13ddaUL, 0x2db0a476UL, 0xc6ae4c04UL, 0x303325eUL, 0xae7a08cbUL, 0x16395d11UL, 0xe9203e7UL, 0xf8c7edaeUL, 0x6ea0b9aaUL, 0x6dea20deUL, 0x174527ecUL, 0x7ba83af2UL, 0x62b91102UL, 0x76f3aa2fUL, 0x1a6a9958UL, 0xda224cf7UL, 0x57b9a870UL, 0xd8612678UL, 0xd6aa9572UL, 0x19661a5UL, 0x8609ba3aUL, 0xffb99243UL, 0xfc6d16fUL, 0x20042fb9UL, 0xe3c81015UL, 0xd502e3aaUL, 0x1e86b0e3UL, 0x660c1247UL, 0x485e457bUL, 0x8ba0c229UL, 0x81cf4714UL, 0xc3c8aef2UL, 0x66bb9b06UL, 0xb495ec6dUL, 0xe2e4271eUL, 0x3206ad1eUL, 0xa13bf144UL, 0x53cb996eUL, 0x84b419baUL, 0xb7e7277UL, 0x71d409b9UL},
    {0x8ffe2043UL, 0xf3d8466fUL, 0x1e4a5047UL, 0x3e1a99fbUL, 0xaab0b08fUL, 0x204c7c9eUL, 0xd5ce0c2eUL, 0x7fae8f23UL, 0x1dae0c11UL, 0xa8907a73UL, 0xc5ea660aUL, 0x9fbf1f21UL, 0x4620d659UL, 0x3584c7feUL, 0x5cc7f230UL, 0x2e552d69UL, 0xd4e10b21UL, 0x47fc5e20UL, 0x8a3c5016UL, 0xd7a79fa7UL, 0x3c0c05b0UL, 0x37558095UL, 0xce5afb95UL, 0x3b300176UL, 0x7dc0d991UL, 0x4996b302UL, 0xe77791fbUL, 0x8886b205UL, 0x2f9b3f5eUL, 0xf1200a13UL, 0x2c97ce3dUL, 0x3579903eUL, 0x5ece6616UL, 0x392acc4UL, 0xf8312d15UL, 0x44d1a786UL, 0x36cb5947UL, 0x396f0882UL, 0x7de476c1UL, 0x726a6244UL, 0xefd6b877UL, 0xb999a65eUL, 0x30645e25UL, 0x94ae0fdbUL, 0xb2026f5cUL, 0xa8f09ff2UL, 0x845f82daUL, 0x5ce0e9ebUL},
};

static short f3(signed char a0, short a1, unsigned long a2);

static short f3(signed char a0, short a1, unsigned long a2)
{
    long v0 = (long)0x10000UL;
    unsigned char v1 = 032767;
    unsigned char i1, i2, i3, i4;
    t_u32[0 & 3] += (unsigned long)(00 - (unsigned long)(-(unsigned long)(v1)));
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
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (short)fz_in[j][10], (unsigned long)fz_in[j][11]);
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

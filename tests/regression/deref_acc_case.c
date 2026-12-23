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
    {0xdeadf96dUL, 0x51c1UL, 0x2c74UL, 0x80000be0UL, 0xffff2154UL, 0x6dbeUL, 0x151d0UL, 0x80007387UL, 0x20f1UL, 0xec73UL, 0x35dbUL, 0x8cc9UL, 0x6ecaUL, 0x8415UL, 0x7fff4c99UL, 0x4181UL, 0xffffaadaUL, 0xdead8070UL, 0x1eadUL, 0x3e0fUL, 0xffff77f3UL, 0x666aUL, 0xcf60UL, 0xc4d0UL},
    {0x604bUL, 0x72c3UL, 0xcfacUL, 0x8000f067UL, 0x34d7UL, 0x8168UL, 0xfb5aUL, 0x9e8cUL, 0x12e8UL, 0x1bc5bUL, 0xdeada309UL, 0x7002UL, 0x93cdUL, 0x9386UL, 0xebf3UL, 0xb111UL, 0xb291UL, 0xd4eUL, 0xbfeeUL, 0x7e73UL, 0xcb1UL, 0x80000d17UL, 0x8a8eUL, 0x1c7a3UL},
    {0x8d34UL, 0xa0e1UL, 0xb1deUL, 0x7aedUL, 0x7fffdb52UL, 0xaaa6UL, 0x736aUL, 0x1bce4UL, 0x6a03UL, 0xdeade614UL, 0xffff02f3UL, 0x577UL, 0xcf60UL, 0xde6bUL, 0xacc4UL, 0x7fff0017UL, 0xc1faUL, 0x6751UL, 0x48b0UL, 0x7adeUL, 0xb9ebUL, 0x6515UL, 0x5608UL, 0xfa53UL},
    {0x4b3eUL, 0x3aefUL, 0xd07dUL, 0xffff250aUL, 0x1e700UL, 0xedf4UL, 0xffffca81UL, 0xa568UL, 0x800085a5UL, 0x7fffbda2UL, 0xaba5UL, 0x7fffe6b8UL, 0x2745UL, 0xffff12e2UL, 0xcf8UL, 0xdead3870UL, 0x14105UL, 0xffff2be9UL, 0x1416bUL, 0xa1a3UL, 0xdead9039UL, 0x8e89UL, 0x18cceUL, 0xd4d7UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xc922cf15UL, 0xb4363b9fUL, 0xbe075183UL, 0x5146fe4cUL, 0x569ee055UL, 0xf40d7184UL, 0x2c4048e7UL, 0x5b45d80cUL, 0x51a8b6c8UL, 0x355b0d81UL, 0x52753acbUL, 0x26701a59UL, 0x6d7a80c1UL, 0x94aa9056UL, 0x819538f4UL, 0x295a3e34UL, 0x7f10e42bUL, 0x2128078dUL, 0x38c7a3bdUL, 0xe8b9669UL, 0x9a1d7778UL, 0x36e4b331UL, 0x5b8d4175UL, 0x85167150UL, 0xc3eb8da0UL, 0x8eb853c7UL, 0x2276a067UL, 0xbbf9029bUL, 0x5dda0a8cUL, 0x82346432UL, 0x2104c3a6UL, 0xbd75608UL, 0x33b4e376UL, 0xe77f578UL, 0xfda8f3aeUL, 0x250899bbUL, 0xc4058bcdUL, 0x157fb574UL, 0xb4c5c722UL, 0x1d21ee89UL, 0x16d2cf45UL, 0x8564501cUL, 0xff838e27UL, 0xc4423ac6UL, 0x6ca9f1feUL, 0xbcd9c860UL, 0x730caa28UL, 0x66808baeUL},
    {0x3aed454dUL, 0x4d71dfaeUL, 0x3109e1e4UL, 0xb703e28bUL, 0xa77e3c82UL, 0xaf7e30bfUL, 0x808860f0UL, 0x9b5188aUL, 0xd74cc94UL, 0xf7cf55f9UL, 0x38e700dcUL, 0x98da3110UL, 0x47867f33UL, 0x9d45af4aUL, 0x69169478UL, 0x62a3f924UL, 0x5b28ae64UL, 0x15165ef1UL, 0xa06a86a7UL, 0x13f2d8c3UL, 0x868745dfUL, 0xc8ad0662UL, 0xb7074f13UL, 0x3b669883UL, 0x83fe99aUL, 0x31542454UL, 0x4542cfdbUL, 0xbe2f2e9aUL, 0xb486444cUL, 0x7155789aUL, 0x5c02bbc3UL, 0x66280eefUL, 0x626d6679UL, 0x23286f43UL, 0xe39705c7UL, 0x1f002744UL, 0x39a12678UL, 0xcaab02f5UL, 0xdaee5aaaUL, 0xd94c5be2UL, 0x2744f621UL, 0xd9fccdc2UL, 0xf765e767UL, 0xef130499UL, 0xe202b033UL, 0xf457aa1bUL, 0x65ba96b0UL, 0x73ac4503UL},
    {0x9b7aceeaUL, 0x5793cf0cUL, 0x852df204UL, 0x22397a4UL, 0x94c6d201UL, 0xba48190UL, 0x282b7bb1UL, 0x3eab861fUL, 0x1cdfd15cUL, 0xe2e34ed4UL, 0x32a1f28UL, 0x602c0d3dUL, 0x5846ac8bUL, 0x1da443d6UL, 0xb534d10dUL, 0xde3bf408UL, 0xd4d98150UL, 0xff6186cUL, 0x1d284e47UL, 0xb3ff83ecUL, 0x5144b199UL, 0x2524af19UL, 0xa52376b0UL, 0x4535c9e2UL, 0x92301889UL, 0xe59420c8UL, 0x9be8ba82UL, 0xef9dd8faUL, 0x10f058f6UL, 0x7029df02UL, 0xd023f1f1UL, 0x1ada6bfUL, 0xb02155d7UL, 0x348182baUL, 0xe0f28ff0UL, 0x59ee729cUL, 0xec179666UL, 0x180a9d2fUL, 0x240a904aUL, 0xe228f1bcUL, 0xeb6d3433UL, 0xfa79a040UL, 0xa2d51e44UL, 0x39c5818fUL, 0xde599f73UL, 0x1fcbf7d6UL, 0xc189a81UL, 0x8e822686UL},
    {0x122d779cUL, 0xda6b8778UL, 0x4b550618UL, 0xef738197UL, 0x68092aa2UL, 0xe88074c6UL, 0x4d3bc902UL, 0x295b292UL, 0x21728e01UL, 0x29cb38UL, 0xf010138bUL, 0xd83557e7UL, 0x1d74aeb4UL, 0x79585903UL, 0xe4ae6516UL, 0x8a2d028bUL, 0x225aec41UL, 0xfb2e0156UL, 0xa2491b58UL, 0xee97641bUL, 0xc8be3e64UL, 0x4d53e479UL, 0x9cc2c396UL, 0x9a63dea1UL, 0x33b5f081UL, 0xba0af563UL, 0x701c79c2UL, 0x9d78a7abUL, 0xe1626f62UL, 0x95373345UL, 0xc696b100UL, 0xba633e5dUL, 0x4a479555UL, 0xbc59795cUL, 0x7826316bUL, 0x8fcefedcUL, 0x524ee0f9UL, 0x9af9a66fUL, 0xdf01ac9cUL, 0x516cce00UL, 0x6c807fe3UL, 0x106e9287UL, 0x3230975cUL, 0xb585ddabUL, 0xb1d04850UL, 0x5024ef20UL, 0xfc372d90UL, 0xc63b4ac7UL},
};

static long f0(unsigned short a0, signed char a1, unsigned short a2);

static long f0(unsigned short a0, signed char a1, unsigned short a2)
{
    short v0 = 0255;
    short v1 = (short)0xffffffffUL;
    signed char v2 = 02;
    unsigned char i1, i2, i3, i4;
    g_u16[0] = (unsigned short)(00 + (unsigned long)(*p_u32));
    for (i1 = 0; i1 < 3; i1++) {
        if ((unsigned short)((t_u8[((unsigned char)(v2) % 1) & 3]) & 31) ^ (unsigned short)(00 > (short)(v1))) {
        } else {
        }
    }
    if (v0) {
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (signed char)fz_in[j][1], (unsigned short)fz_in[j][2]);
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

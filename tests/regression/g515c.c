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
    {0x8000ce74UL, 0x718dUL, 0x7fffd1d0UL, 0xaf15UL, 0xe4f1UL, 0x1745UL, 0xe4cUL, 0x8b24UL, 0xc8adUL, 0x59ebUL, 0x8825UL, 0xc6bdUL, 0xffffaeadUL, 0xd973UL, 0x4fb3UL, 0x800007edUL, 0x686aUL, 0x61a1UL, 0xffff05abUL, 0xc4e5UL, 0xffffa148UL, 0x6ed9UL, 0x8000bf47UL, 0xffff1e9aUL},
    {0x6c4fUL, 0x1787UL, 0xdf81UL, 0xd21bUL, 0x4f6eUL, 0xf2d2UL, 0xf773UL, 0x7ffff081UL, 0x8f3dUL, 0xffffa008UL, 0x81e6UL, 0x39feUL, 0xa614UL, 0xd4e9UL, 0x7ffff0b1UL, 0x2e03UL, 0xd35bUL, 0xdead2e6bUL, 0xc1a5UL, 0xe979UL, 0xcaedUL, 0xffff0218UL, 0x173a1UL, 0x8acaUL},
    {0xfffff07cUL, 0x1061eUL, 0xdead89b3UL, 0xfa55UL, 0xd9ccUL, 0xdead8daaUL, 0x24dUL, 0x275UL, 0x7d34UL, 0x57bdUL, 0xb58eUL, 0x8000840fUL, 0xeca3UL, 0x890dUL, 0x2942UL, 0x61bdUL, 0x478cUL, 0x1d901UL, 0x1ba7UL, 0x1532cUL, 0xb1aaUL, 0x96b0UL, 0xeb68UL, 0x5a88UL},
    {0x77faUL, 0xc3dfUL, 0x6b8fUL, 0xdeadeadfUL, 0x7fffcf9aUL, 0x11bcdUL, 0x7ee0UL, 0xb09UL, 0x360bUL, 0xdb8cUL, 0x11cfUL, 0x3126UL, 0x80001ebeUL, 0x56a2UL, 0x7e8aUL, 0x1875UL, 0xb511UL, 0x3b16UL, 0x6526UL, 0x8190UL, 0xc68fUL, 0xf06dUL, 0x867UL, 0xbbbaUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xfcaa9debUL, 0x7d46c12bUL, 0x364086a6UL, 0x15f244c2UL, 0xdb63085aUL, 0xd8123d49UL, 0x9f779b00UL, 0x2276c909UL, 0xa3df1200UL, 0xda0664bcUL, 0xbcf7081fUL, 0xa132af8eUL, 0xca9b444UL, 0x582d0455UL, 0xb7b0cdfcUL, 0xbe4d031fUL, 0x5dda9a93UL, 0x4f6b6029UL, 0x76949955UL, 0xe1439adeUL, 0x8b5773caUL, 0x9c88a265UL, 0x52bb5da9UL, 0x5ca64d46UL, 0xebe8554cUL, 0x6eafd7b0UL, 0x432fff0cUL, 0x5d3c185dUL, 0xe82ff79cUL, 0x86785520UL, 0x554dbca4UL, 0xe64e76ffUL, 0x651f799UL, 0xbd8dec5aUL, 0xbdda51a6UL, 0x6e3ba896UL, 0xa5a3babeUL, 0xd336c0eaUL, 0xa038cb9bUL, 0xdf548e20UL, 0x162de1e8UL, 0xe9008fedUL, 0xb82b6f6fUL, 0x88438b6cUL, 0x76630f5UL, 0xa14ab7f4UL, 0xbe723af8UL, 0x37554410UL},
    {0x3b3769c9UL, 0x62e2c866UL, 0x7e2b5485UL, 0x44a30991UL, 0xe80e5409UL, 0xb007982bUL, 0x542acc7fUL, 0x8a2a944UL, 0x4c6ed144UL, 0x39104465UL, 0xfabb1a10UL, 0x318c6cb3UL, 0x9ff6ae58UL, 0xddada15cUL, 0x3c2cf278UL, 0x9333491dUL, 0x7bb67623UL, 0x6024fbfcUL, 0xd87f11f1UL, 0x97d79385UL, 0x5e7d58bcUL, 0xb4e0d35cUL, 0xb34887ecUL, 0xf5ff227dUL, 0x44b8159cUL, 0x5933f932UL, 0xc2830c8fUL, 0x37aaef49UL, 0xe65b3b91UL, 0x7f0d780aUL, 0x67178126UL, 0x9a32a5faUL, 0x3020ecbdUL, 0xb3a1197fUL, 0xd6c063b5UL, 0x3bf88d5aUL, 0xf1eb72f6UL, 0xd43a8aadUL, 0x1c9c04e4UL, 0x4791966dUL, 0x4fc95b99UL, 0xc8c57670UL, 0x95b61b1fUL, 0xf183aeacUL, 0xc7ecd7UL, 0x6e6f0777UL, 0x38243b2dUL, 0xa553f0dbUL},
    {0xa65b1413UL, 0x78b8beb4UL, 0xcea70472UL, 0x39338bfcUL, 0xa67d9f8dUL, 0x1db88c30UL, 0x14bdc3cdUL, 0xef9752fUL, 0x667fcfa9UL, 0x7987bb2cUL, 0x15a52769UL, 0x745259d9UL, 0x4fdfa205UL, 0x684671c9UL, 0xa8596438UL, 0x1e1c553cUL, 0xe08280c1UL, 0xade9e6a1UL, 0xc2aad154UL, 0x14f4234dUL, 0x71f2032bUL, 0x83819a55UL, 0x3e51e9eeUL, 0x470a159eUL, 0x9d6d92a8UL, 0x437a6744UL, 0xd1409c04UL, 0x2826665UL, 0x7a4959b5UL, 0xdb6e8bacUL, 0xba61fa2eUL, 0x2ef5b9abUL, 0x36769ad1UL, 0xe8ba02d4UL, 0x88e1dfabUL, 0x549f22a4UL, 0x6d9efcb7UL, 0x8e59caaUL, 0xbd207eb2UL, 0x98eee480UL, 0xc052defdUL, 0xb6c454bdUL, 0x670a5af1UL, 0x63abf891UL, 0xed12a70bUL, 0xe023a3ebUL, 0x6f771ca5UL, 0x258a4669UL},
    {0x48192c17UL, 0xac4457f6UL, 0x9d2f294bUL, 0xe4b104bbUL, 0xa619071bUL, 0x30212b40UL, 0x23681b4eUL, 0xd015791aUL, 0x17596cd9UL, 0xad6cdcd9UL, 0x43e36955UL, 0x42a15d25UL, 0x6ca703UL, 0xdb19f8e5UL, 0x26f2de8dUL, 0xebf908c6UL, 0x231692a1UL, 0x2dcb3853UL, 0x821ffaa1UL, 0x3d4b368cUL, 0x85c1ccc3UL, 0x259306e8UL, 0x81cb523bUL, 0xe7d9997bUL, 0x2d40f6a2UL, 0x1c40a2ebUL, 0x145b8c24UL, 0x60c10e71UL, 0x382ea7b2UL, 0xf2c63690UL, 0xcccfcfe6UL, 0x3a74947cUL, 0x72360f09UL, 0xde64fd52UL, 0xa1b9ee8eUL, 0x68e33c20UL, 0x3231e77fUL, 0xb1984cf3UL, 0x288372c9UL, 0x7ba197afUL, 0x3550e28cUL, 0xe0cb30d6UL, 0xcc9873e4UL, 0x9e50d6ffUL, 0xfa66063fUL, 0xcdacfcbeUL, 0x770309f7UL, 0x9d85ce34UL},
};

static unsigned long f6(long a0, unsigned long a1, signed char a2);

static unsigned long f6(long a0, unsigned long a1, signed char a2)
{
    signed char v1 = (signed char)0x8000U;
    unsigned char i1, i2, i3, i4;
    if ((unsigned char)0 & (unsigned char)0) {
    } else {
    }
    g_u32[0] = (unsigned long)((unsigned long)((unsigned long)0 | (unsigned long)(*p_u8)) + (unsigned long)((unsigned long)(g_u32[0]) | (unsigned long)(g_s16[0])));
    return (unsigned long)0;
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
        fz_res[j * 8 + 6] = (unsigned long)f6((long)fz_in[j][18], (unsigned long)fz_in[j][19], (signed char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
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

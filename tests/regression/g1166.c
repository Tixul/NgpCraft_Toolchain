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
    {0x295cUL, 0xe394UL, 0x5689UL, 0xb778UL, 0x8000e4b6UL, 0x1e039UL, 0xdeade087UL, 0x153e7UL, 0xe3f8UL, 0xa4d4UL, 0x3149UL, 0xd633UL, 0xb94bUL, 0x1d383UL, 0x1b2dUL, 0xd4d0UL, 0xffffb0faUL, 0x986aUL, 0xffff0091UL, 0xffff6552UL, 0x5317UL, 0xdeadd397UL, 0x32c6UL, 0xc45fUL},
    {0x2fabUL, 0xc336UL, 0xcd23UL, 0x653fUL, 0xb2eaUL, 0x55ffUL, 0x62abUL, 0xc58bUL, 0x127d7UL, 0x4f0bUL, 0xb36fUL, 0x78ebUL, 0xfafcUL, 0x8fa1UL, 0x80005d3cUL, 0x1be7UL, 0xf573UL, 0x7fff68a8UL, 0x17be6UL, 0x7fffd6a3UL, 0x9f4fUL, 0xaf9eUL, 0x3585UL, 0x12ecUL},
    {0x7fffeeccUL, 0x80007049UL, 0xffff83daUL, 0x2163UL, 0x5f9UL, 0xabf6UL, 0x1ae56UL, 0x24e9UL, 0xc6c6UL, 0x35b4UL, 0x8b0dUL, 0x11d12UL, 0xa970UL, 0x90edUL, 0x7fff0eddUL, 0x557dUL, 0x10045UL, 0xffff1069UL, 0xcf0fUL, 0x2e95UL, 0x50ccUL, 0x3994UL, 0xaa7bUL, 0x1e869UL},
    {0x704dUL, 0x7fffd2a0UL, 0x69bUL, 0xe947UL, 0x35d3UL, 0xee5dUL, 0x45d8UL, 0x234eUL, 0xa0ccUL, 0xdeada220UL, 0xedc0UL, 0x26e4UL, 0xdead3e06UL, 0x5da3UL, 0xbd5bUL, 0xec43UL, 0x861fUL, 0xd6eUL, 0x8272UL, 0xa66cUL, 0x5261UL, 0x14f5fUL, 0x3f81UL, 0x863dUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x3ef089d5UL, 0xcf28d9adUL, 0xc92a6973UL, 0x4aa1d285UL, 0x800147d3UL, 0xc73bde98UL, 0x2f045d5eUL, 0xbd0fe228UL, 0xf6b5f856UL, 0xfb3e4f33UL, 0xeaf106a2UL, 0xc729b4efUL, 0xf884fe6fUL, 0xe4f47911UL, 0xa1a06a9UL, 0x4c63f666UL, 0x510a4a57UL, 0x73838e91UL, 0x5a1b231fUL, 0x3a20132fUL, 0xdfcaaaffUL, 0xc5ec56bbUL, 0x696a8e12UL, 0xddfc4b6dUL, 0x5e6632dbUL, 0x6c1d1c85UL, 0xa8024f08UL, 0x8ffaf6b6UL, 0xf74daf04UL, 0xc55f0d43UL, 0x52f94c53UL, 0x83722bd0UL, 0xaa8e954cUL, 0x3e6300dfUL, 0x946eb450UL, 0x9b71de3dUL, 0x1fcc8b4dUL, 0x7be4e031UL, 0x8efa663bUL, 0xac0c2984UL, 0x2da889b9UL, 0xc2c0a7b5UL, 0xd1c133faUL, 0x446e880aUL, 0xb59ddadbUL, 0xcb311268UL, 0x45c258feUL, 0xfc42c83eUL},
    {0x1b655c62UL, 0x63b5144cUL, 0x8dd9c610UL, 0x6914221bUL, 0x4f669f45UL, 0xaa3badecUL, 0xc13fcfbUL, 0x1b000f42UL, 0x2f2ab187UL, 0x299725a2UL, 0x7805a50eUL, 0x225dfabbUL, 0x9c4edcbfUL, 0x11754467UL, 0xd76813b1UL, 0xb444e75fUL, 0xe5a06ea0UL, 0x8690f696UL, 0xb5524a34UL, 0x83f2c859UL, 0x98637fb7UL, 0xc48aef58UL, 0x1f81138cUL, 0x2d54c9abUL, 0x220eac25UL, 0xc67f71d7UL, 0x21e132c7UL, 0xe0df901dUL, 0x88b65a9UL, 0xa5bc8369UL, 0xf6fb79abUL, 0x12d20e10UL, 0xc37c43a5UL, 0xe51089f4UL, 0xe6f445edUL, 0x861103c0UL, 0x5362e513UL, 0xc68db2b5UL, 0xb631623cUL, 0x2bb0cb13UL, 0x19d7537bUL, 0x14d22a93UL, 0x4b693849UL, 0x33c454c1UL, 0xe4c66eb3UL, 0x39516eeUL, 0x76ba6275UL, 0xadff77f6UL},
    {0x7fad4981UL, 0xe397431aUL, 0xbe0a9d99UL, 0xe81bc771UL, 0xbd1aa449UL, 0x812001b0UL, 0x960d1ddeUL, 0x3a506b50UL, 0x49cb30cfUL, 0x12a3cb60UL, 0x59f9fa5bUL, 0xa46a47faUL, 0xb3f4ddfdUL, 0x8cb79889UL, 0x2166fd81UL, 0x10f2830fUL, 0xcd795c31UL, 0x6ba6298UL, 0xc3645d99UL, 0x6001725aUL, 0xb369ae2fUL, 0x3abc119eUL, 0xf0437d23UL, 0xb29e8f8bUL, 0x5d310554UL, 0x2a4c2d88UL, 0x8b7e8f1bUL, 0x1cffd630UL, 0x9a237faaUL, 0xf0e741caUL, 0x657911b1UL, 0x72a4272cUL, 0xea4fd5d6UL, 0x7c05dde1UL, 0xe693237eUL, 0x82e12cccUL, 0x75fbd7b2UL, 0x8ff7aee7UL, 0x87ae7379UL, 0x94107733UL, 0x47db6222UL, 0x46be49dcUL, 0xc1446f64UL, 0x2d0f6aa4UL, 0x54a781a0UL, 0x5e9dc153UL, 0x2c98383fUL, 0x6990efb6UL},
    {0xbb2cade1UL, 0x81d25c00UL, 0x341c3224UL, 0x230165d0UL, 0xb66792f0UL, 0x79339cb3UL, 0xbf669223UL, 0x7134ae10UL, 0x8917cee6UL, 0x759a4638UL, 0x24d7b907UL, 0xf854c39bUL, 0x9c3ba4b1UL, 0x31386f49UL, 0x9a6f171fUL, 0xd09f65c7UL, 0x57f5c17UL, 0x3ce076deUL, 0x8e893dc7UL, 0xcc1ae075UL, 0x82140d9aUL, 0xb742b846UL, 0xc1303af8UL, 0xd2a09a9eUL, 0x4587160UL, 0x423b763aUL, 0x63258b9cUL, 0xfdfbbecbUL, 0x8fae14a9UL, 0x28df2116UL, 0xed6366a6UL, 0x3e4500b9UL, 0x9d8b2ec9UL, 0x469ded88UL, 0x39dacf02UL, 0xd4c9d999UL, 0x5ea9eb15UL, 0x1db006f1UL, 0xd1e91088UL, 0x1eb1d708UL, 0x2af78011UL, 0x7da31ed2UL, 0xa51cfba0UL, 0xda9e2110UL, 0x2797ac8fUL, 0xccb11b0bUL, 0x1245b555UL, 0xf0beb1f8UL},
};

static long f7(long a0, unsigned short a1, signed char a2);

static long f7(long a0, unsigned short a1, signed char a2)
{
    short v0 = 0256;
    unsigned char i1, i2, i3, i4;
    if (g_u8[1]) {
        v0 = (short)((long)(a2) >> ((t_u32[(-(unsigned short)(*p_u16)) & 3]) & 31));
    } else {
    }
    return (long)((unsigned char)(v0) & 01);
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
        fz_res[j * 8 + 7] = (unsigned long)f7((long)fz_in[j][21], (unsigned short)fz_in[j][22], (signed char)fz_in[j][23]);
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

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
    {0xc146UL, 0xc31eUL, 0xdead73ceUL, 0x5689UL, 0xa311UL, 0xc482UL, 0x5d89UL, 0xb3f9UL, 0xc0b6UL, 0xe423UL, 0x7fffc7a4UL, 0x70d1UL, 0x7fffeb1dUL, 0x8000289fUL, 0xa0d4UL, 0x3b1dUL, 0x7bdUL, 0xffffc6c9UL, 0xc38fUL, 0x7fff01b4UL, 0x8000c655UL, 0x9ca6UL, 0xdeadb81aUL, 0x5c5UL},
    {0x9721UL, 0xa3aeUL, 0xc601UL, 0x7fff06eaUL, 0xdb38UL, 0xa0c4UL, 0x1b370UL, 0xad6dUL, 0x314aUL, 0xdeadbc41UL, 0x63c4UL, 0x9cffUL, 0xdeadfb27UL, 0xfca7UL, 0x5e42UL, 0x7efcUL, 0xdead9f06UL, 0xe216UL, 0x80003c35UL, 0x555aUL, 0xd936UL, 0xa4e2UL, 0xa088UL, 0xfd07UL},
    {0x80007a35UL, 0xbc11UL, 0xffffd18cUL, 0xcf67UL, 0xffff51c0UL, 0x9d9dUL, 0x3624UL, 0xc1a3UL, 0x1b736UL, 0xb549UL, 0x7fff5bf5UL, 0x7c7cUL, 0x4335UL, 0xffffcabbUL, 0x1f3d9UL, 0x5d9cUL, 0x84beUL, 0x7e10UL, 0x7f76UL, 0xb1fdUL, 0x2804UL, 0x60c1UL, 0x8000ae65UL, 0x4477UL},
    {0xc1a6UL, 0xfabbUL, 0xb53dUL, 0x7619UL, 0xad32UL, 0xbb85UL, 0x7fffe70dUL, 0x71bdUL, 0xacb0UL, 0xf42aUL, 0x16dcUL, 0x3474UL, 0xff32UL, 0x8000dc13UL, 0xf320UL, 0x7fffdb4dUL, 0x8c91UL, 0x800069adUL, 0xdead17a4UL, 0xd53cUL, 0x13d35UL, 0x7fff8000UL, 0xd53cUL, 0xfc55UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xea6e4e02UL, 0x1fd682aaUL, 0x9ece0299UL, 0x39b8ad0eUL, 0x66810471UL, 0x7390fccdUL, 0x106c3f7UL, 0x7a2736d7UL, 0x66b92296UL, 0x416493afUL, 0xff335612UL, 0x7092e7c7UL, 0x628eaf32UL, 0x6cce8d9aUL, 0x1bd02513UL, 0x5212352eUL, 0xc6236ad5UL, 0x678af789UL, 0x6c95c6c7UL, 0x6047685bUL, 0x824ce54aUL, 0x3dce2e70UL, 0x4c30e27cUL, 0x3957ef54UL, 0x8343ab6bUL, 0xdb4c3fa8UL, 0x48ab48bcUL, 0xc7d6979cUL, 0xa38b3409UL, 0x1c5f917aUL, 0x51ef42b9UL, 0xd3ac0c21UL, 0xfd088ae2UL, 0x20d33a64UL, 0x1c135a3UL, 0x5a295a53UL, 0xb1375913UL, 0xff6ad166UL, 0xe1d88d74UL, 0xb070a605UL, 0x3149ce2bUL, 0x757f11f1UL, 0xa7b11236UL, 0x9ff8b484UL, 0x9448899bUL, 0x72570c64UL, 0x52a6b639UL, 0x279c836bUL},
    {0x72b199a0UL, 0x83e2a731UL, 0x6cf14c93UL, 0xb2ffd1cfUL, 0xd2d258a7UL, 0xce486404UL, 0xd1436ef8UL, 0x28d6255UL, 0x5382223UL, 0xcc776a2UL, 0xae946a04UL, 0x4bf98a0aUL, 0x1b28a3a8UL, 0xa465b96dUL, 0x8359d1c3UL, 0x23144b3fUL, 0xa543ce46UL, 0xda351984UL, 0xec20c3d4UL, 0x2469d0f0UL, 0x6c48effUL, 0x69373ac4UL, 0x75bb8772UL, 0x5c0166c9UL, 0x8d7a12a3UL, 0x7f93f670UL, 0x579063d7UL, 0x6298d4a9UL, 0x30c3a600UL, 0xbf1a91abUL, 0xf9158aUL, 0x4d408e4eUL, 0x17ff4dd1UL, 0x18f67e92UL, 0x62b94072UL, 0x566d8bbbUL, 0xe88da2f2UL, 0x1876eafdUL, 0x7cf03bfdUL, 0x4098b177UL, 0x64fabf04UL, 0x89fd13a6UL, 0xbbb157e6UL, 0x84e548ddUL, 0xa9224086UL, 0xc7386e10UL, 0xcae302e9UL, 0xe1151569UL},
    {0x510a88f3UL, 0xc07a7a01UL, 0xd7d23eUL, 0x4f973365UL, 0xcedc20d9UL, 0xc1d53e12UL, 0x757dfcfdUL, 0x5f5be483UL, 0xffc3249aUL, 0x67956a30UL, 0xb6c8b076UL, 0x445f29a5UL, 0x45fcff23UL, 0x4bd5bc99UL, 0xc58548edUL, 0x6701531UL, 0x8771b2ffUL, 0xc9bebd7cUL, 0xf1e9d888UL, 0x3306dcf6UL, 0x1b06d470UL, 0x11e883f1UL, 0x89918815UL, 0x19db506eUL, 0xe016c352UL, 0xa55c470dUL, 0x2b8bf13aUL, 0xd1e34e5bUL, 0x394f861cUL, 0x4da29cf6UL, 0xb9aba763UL, 0xe12972caUL, 0x5242713bUL, 0xcf1b7e8UL, 0xb41d99baUL, 0x5763765UL, 0x2488031eUL, 0x51f6176fUL, 0x2f0368ddUL, 0xe269ceecUL, 0xe0d78112UL, 0x40511daaUL, 0x20f54021UL, 0xbf8addffUL, 0xeb26913UL, 0xfc5f1753UL, 0x82c23019UL, 0x822b1ceUL},
    {0x404f4164UL, 0x6464dd6dUL, 0x3d84bf0UL, 0xb369a976UL, 0x40161fbeUL, 0x88ba5a18UL, 0x61f8fbdfUL, 0x70c493cdUL, 0x31fe261UL, 0xacc166a9UL, 0x7380f2eUL, 0xcaf6a878UL, 0x418f411fUL, 0xe8c1c1d4UL, 0x672bba89UL, 0xe1fdbf18UL, 0xb2a50eb1UL, 0xc5663889UL, 0x8ade04b4UL, 0x3f8afb50UL, 0x4bcb358cUL, 0x8ff00656UL, 0xcbe96c91UL, 0xd9202289UL, 0x9ec8fb73UL, 0xe290f072UL, 0x5610d8a8UL, 0x2aa9f61fUL, 0x546fb0a2UL, 0x55ad12c1UL, 0xbe328ec1UL, 0xde25c163UL, 0xb86e1661UL, 0xe0fe7c06UL, 0x47bf835bUL, 0x2df42e59UL, 0xaffbdf0fUL, 0x2aaa94beUL, 0x5e807b46UL, 0x227e85feUL, 0x9725aa11UL, 0xa9929161UL, 0x8908f8deUL, 0x133d50d6UL, 0x27a31d01UL, 0xdcf3d373UL, 0x6d4ef67eUL, 0x3ca70709UL},
};

static signed char f4(unsigned char a0, unsigned char a1, unsigned short a2);

static signed char f4(unsigned char a0, unsigned char a1, unsigned short a2)
{
    unsigned char i1, i2, i3, i4;
    g_s8[3] = (signed char)((short)(0xffffU) <= (unsigned char)(00 - (unsigned short)(g_s16[3])));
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
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (unsigned char)fz_in[j][13], (unsigned short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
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

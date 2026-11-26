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
    {0x7fffb6beUL, 0x49d7UL, 0xaf3eUL, 0x318fUL, 0x4abbUL, 0x14b9bUL, 0x1c520UL, 0xdbfaUL, 0x3642UL, 0x141beUL, 0xb714UL, 0xc2eaUL, 0x7fff7ec6UL, 0x650eUL, 0xb9f7UL, 0x7615UL, 0xbd47UL, 0xf596UL, 0x4f4bUL, 0x12cbaUL, 0xe82cUL, 0x8f05UL, 0x7fff223eUL, 0x4a17UL},
    {0xf266UL, 0x6723UL, 0xc146UL, 0x4a43UL, 0x2e4dUL, 0x80000a64UL, 0x80005d34UL, 0xcd99UL, 0x84UL, 0xe3f8UL, 0x1b61UL, 0x7fff51a5UL, 0x89e0UL, 0x47bcUL, 0xd865UL, 0x3367UL, 0x1cdfUL, 0x7fff3a19UL, 0x219dUL, 0x44fcUL, 0xc273UL, 0x61eUL, 0x8000bc58UL, 0x9366UL},
    {0x1de20UL, 0xf181UL, 0x1b65cUL, 0x1645cUL, 0x6459UL, 0xdeadefcaUL, 0xffff4333UL, 0xe0e9UL, 0xe1caUL, 0xfffffb9eUL, 0x1b653UL, 0x1b7f5UL, 0x1a0bUL, 0xffff485bUL, 0x4185UL, 0x5df1UL, 0x105fUL, 0x7fff1ca6UL, 0xae5bUL, 0x8000be39UL, 0x1b551UL, 0x9463UL, 0x80007900UL, 0xae2fUL},
    {0xf5ecUL, 0x6374UL, 0x68acUL, 0xa4e8UL, 0x6b8fUL, 0x8000ed49UL, 0x17054UL, 0x69a0UL, 0xfba6UL, 0x8422UL, 0x14964UL, 0xdeadd67aUL, 0x1ab7UL, 0x1509UL, 0x6095UL, 0x1c630UL, 0xf137UL, 0xafa7UL, 0x14ca4UL, 0xc9d5UL, 0x34c3UL, 0x829bUL, 0xdead3720UL, 0x1f41aUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x38ead1d2UL, 0x8d8a257cUL, 0xe6cda176UL, 0x163c7480UL, 0x2a4b3063UL, 0x333b4c25UL, 0x618681e3UL, 0xbdc670b1UL, 0x6c17a144UL, 0x63c98635UL, 0x9836b79eUL, 0xb9a3d7bfUL, 0x4f6bf481UL, 0x5fb9e1d0UL, 0xd1c14819UL, 0xadca4e23UL, 0xd0730e67UL, 0x88811d62UL, 0xf4e19614UL, 0x7efdc052UL, 0x35b93035UL, 0x16bf654bUL, 0x94e490d6UL, 0xa53f21a1UL, 0xa5570aa3UL, 0xb5dbcfd7UL, 0x40bb1492UL, 0x4fcf7d73UL, 0xf536c7e3UL, 0x54038e29UL, 0x861e92UL, 0xd0688722UL, 0x17493ddbUL, 0x229cb738UL, 0x46dec56aUL, 0x56102d53UL, 0xc91e30d3UL, 0xf8248352UL, 0x53f7b67eUL, 0x8356ab7UL, 0x576e497cUL, 0x71e3a93fUL, 0x19840723UL, 0x5b29347UL, 0xc054cb84UL, 0x56d672e2UL, 0x64ee8fb4UL, 0x487c9765UL},
    {0xd0e36e11UL, 0x49534816UL, 0x47fd764cUL, 0x53eb5509UL, 0x67b120d3UL, 0x4aa4943cUL, 0x48f3a87bUL, 0x6ae3f395UL, 0xdb483383UL, 0x8ae2ebbdUL, 0x1ffa44b7UL, 0xcbfdb79aUL, 0x82b01670UL, 0x3aa6581UL, 0xcbdc6692UL, 0xde0b6798UL, 0x353d5c76UL, 0x2ec173b5UL, 0x79f084d5UL, 0xa30340fcUL, 0x8e6a51afUL, 0x49f0e83bUL, 0x1b6a1caUL, 0xa6d7c896UL, 0xa4b0492fUL, 0xbab0ea4cUL, 0x4f7b396UL, 0x191cc390UL, 0x5a2f76b4UL, 0x816d6a39UL, 0x7c5e291cUL, 0xd7a82217UL, 0x8ce4caa0UL, 0xb6cefeaaUL, 0x7ed10f35UL, 0x5e9db30bUL, 0xacf33e60UL, 0xa564132aUL, 0x4f3f90f0UL, 0xcf07fb1fUL, 0x103201deUL, 0xf0ea2fdeUL, 0x9e4d4b1UL, 0x30deb4e1UL, 0x68a72190UL, 0x63a62681UL, 0x249cd686UL, 0xf728fa33UL},
    {0x513c2c6cUL, 0x4378f7ffUL, 0xfdb55206UL, 0xce072255UL, 0x2acb5038UL, 0xecf7a54cUL, 0xffb1eefcUL, 0x6fcc5870UL, 0xef7a46a5UL, 0xf76042caUL, 0x9e2a2c6UL, 0x3ed39374UL, 0x3b39e40UL, 0x958c7aafUL, 0xdc42dd52UL, 0xeb4300d6UL, 0x925cbcf9UL, 0x70f191d9UL, 0x107674cUL, 0xf5d64651UL, 0xdf3dd9ceUL, 0x74bcc53bUL, 0x4f6bdc2aUL, 0x5c69a4edUL, 0x37ab5ecaUL, 0xa2e56640UL, 0x21c8789UL, 0x19598275UL, 0x2c5c65b1UL, 0x36c07e94UL, 0xc458c35UL, 0x57250dcaUL, 0x876ab13dUL, 0xc6fe088UL, 0x5221206fUL, 0x10f25be5UL, 0xe3c68689UL, 0xd0b346c6UL, 0x9ba7310UL, 0xd574ed93UL, 0x8498634cUL, 0x7a3b90d4UL, 0xd413cfa9UL, 0xf52997bbUL, 0x832f1dfaUL, 0xaa5d9fa5UL, 0xd32a58ecUL, 0x2896968bUL},
    {0x8ca832d2UL, 0x2a4171f8UL, 0xd001f3a0UL, 0x4112d83aUL, 0x133458d7UL, 0xd0b841beUL, 0xe99ee4aaUL, 0x75e203c9UL, 0x1c3db457UL, 0x289463fcUL, 0xe300a4c7UL, 0xb1a65c2cUL, 0x6ca372eUL, 0xcd4e4fbUL, 0x96efd561UL, 0xded5728cUL, 0x8ffdf31bUL, 0x4ebddfddUL, 0x3500e1e9UL, 0x53047bc5UL, 0x274d9161UL, 0x5ceceaafUL, 0xd34a6ce5UL, 0xdd8fa95bUL, 0xde9e1ae8UL, 0x4ab871e9UL, 0xefa97b64UL, 0xdf2c9abfUL, 0x3c0a46f7UL, 0xbee0f266UL, 0x4a98487cUL, 0x5f13d416UL, 0x1feec27eUL, 0x97109489UL, 0x7bf67cf3UL, 0x6cd756ccUL, 0xe9eb8363UL, 0xbf85400bUL, 0xd827008dUL, 0xfae73facUL, 0xced435d7UL, 0xfe8a4676UL, 0xfa545bf8UL, 0x7f6155e3UL, 0x49d8bd8eUL, 0x867ed49aUL, 0x3f578630UL, 0x277ae074UL},
};

static signed char f6(unsigned long a0, short a1, unsigned long a2);

static signed char f6(unsigned long a0, short a1, unsigned long a2)
{
    signed char v0 = (signed char)0x12345UL;
    unsigned short v1 = (unsigned short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (01 + 00) {
        g_u16[0] = (unsigned short)((short)(0x8000U) <= (unsigned char)(00 & (unsigned long)(v1)));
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
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned long)fz_in[j][18], (short)fz_in[j][19], (unsigned long)fz_in[j][20]);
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

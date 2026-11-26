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
    {0xda56UL, 0xf448UL, 0x6360UL, 0x451eUL, 0xdead5ed4UL, 0x1611UL, 0x1684UL, 0xca66UL, 0x92f5UL, 0xdead2dbdUL, 0xffffa3bdUL, 0xdead988fUL, 0xba7fUL, 0x8925UL, 0x800082fdUL, 0xffffc019UL, 0xdead9be9UL, 0x1adffUL, 0x80005aadUL, 0xa9efUL, 0xfbaUL, 0x38dcUL, 0x8c2eUL, 0x4976UL},
    {0x101f0UL, 0xffff690eUL, 0xb8e0UL, 0xfef7UL, 0x13708UL, 0xdd74UL, 0x19a7UL, 0x1a18cUL, 0x2440UL, 0xb870UL, 0x401aUL, 0xf45aUL, 0x8d1cUL, 0xb642UL, 0x6966UL, 0x80008c51UL, 0x84dcUL, 0x9c95UL, 0x8ff6UL, 0x633bUL, 0x13784UL, 0x1ea0bUL, 0x3528UL, 0xdead9d88UL},
    {0xd7dfUL, 0xdb0bUL, 0x7fff7508UL, 0x1ba43UL, 0x7fffc2f7UL, 0x147e1UL, 0xdcaaUL, 0x1848cUL, 0x11ba8UL, 0xf446UL, 0x51cdUL, 0x13c21UL, 0x7fff5b20UL, 0xdb8aUL, 0x14d7UL, 0x1c875UL, 0x61fUL, 0x199cdUL, 0x215UL, 0x8b44UL, 0xd69dUL, 0x4925UL, 0xe908UL, 0x7e07UL},
    {0x1744dUL, 0xe59eUL, 0xcb63UL, 0xc632UL, 0x92f2UL, 0xdead23a2UL, 0x7fff5279UL, 0xd04fUL, 0xc068UL, 0x8000167cUL, 0x7fffcf8bUL, 0x14cd9UL, 0x7fffff29UL, 0xf891UL, 0xe4b4UL, 0x80004c67UL, 0x8000c350UL, 0xbbecUL, 0x10ddeUL, 0x6d8UL, 0x998aUL, 0x5d7cUL, 0xffff9e88UL, 0x86caUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x55a23304UL, 0xc126a373UL, 0x85bdfbaUL, 0xb559068UL, 0xeaf97a2bUL, 0xf512c515UL, 0xe255007UL, 0x9f19b211UL, 0x987206cbUL, 0x72508c99UL, 0x3ac83d57UL, 0x19091e4aUL, 0xf841aef0UL, 0x6ab7abc1UL, 0xfabdba22UL, 0xd3a3e0eUL, 0xb9fcc55aUL, 0x80a96d52UL, 0xd1ad0200UL, 0xfc196144UL, 0x5bc7122dUL, 0x82d7ea79UL, 0x64c3489eUL, 0x31fd4e98UL, 0xad43f01cUL, 0xf22fad4bUL, 0xe2c76b6fUL, 0x4f06b99cUL, 0xfeb4cc25UL, 0x40cbe895UL, 0x993f9dd0UL, 0x6d6e643cUL, 0x498508bUL, 0xc72078ceUL, 0x6c999ddcUL, 0xf01908b6UL, 0xddbf17cfUL, 0x55288162UL, 0xa02519e5UL, 0xd04da4cfUL, 0xd64a5b5eUL, 0x17ffa05bUL, 0x1d3cb534UL, 0x7d1dbfb9UL, 0x3eaa12f1UL, 0x3432aa6bUL, 0x59f0fdbUL, 0xba9c1eaaUL},
    {0x8d6ce96fUL, 0x44018caUL, 0x753d5e31UL, 0xa87b2e6fUL, 0xcaff0219UL, 0x3dc0707UL, 0x7c46863dUL, 0x762478e3UL, 0x42501b67UL, 0xad7d609UL, 0xc9c654daUL, 0xa87ef138UL, 0x844f7d30UL, 0xb2a5607bUL, 0xdb8a5a35UL, 0xdb452a2aUL, 0x4ae20eb1UL, 0x21be1d60UL, 0x6d3c848bUL, 0xe93d2752UL, 0xae3fd6f2UL, 0xfc521ab6UL, 0x29c2080eUL, 0x2f72b7bdUL, 0x282a4f1cUL, 0x5e4e1bf1UL, 0x6a7b858UL, 0xa0faaeb4UL, 0x62be6d03UL, 0x432d5810UL, 0x95466d50UL, 0xe569b0e4UL, 0x88f6ee9UL, 0xe3954ab0UL, 0xb8f466eaUL, 0xb96cc272UL, 0x293072daUL, 0x7bd2ddb2UL, 0xa637369fUL, 0x906fec2dUL, 0x14aad197UL, 0x3238f08cUL, 0x829a6627UL, 0xaf595e0aUL, 0xc0a42622UL, 0xa071a5c4UL, 0xe0e1afd8UL, 0xb6275e72UL},
    {0x287e90a3UL, 0x8d279aadUL, 0x87eca81fUL, 0xcf1c225bUL, 0xa7acaa8UL, 0x82c5c010UL, 0x28132e4fUL, 0xc3b4e966UL, 0x5aa649b1UL, 0x83a5a736UL, 0x56bc037dUL, 0x33334bfdUL, 0xd4f67678UL, 0x97931136UL, 0xbffe5dccUL, 0x90fb8a65UL, 0xea352b62UL, 0x6d1927bdUL, 0xc3c89469UL, 0x5bfbb18aUL, 0x6c997947UL, 0x75d5d25eUL, 0x7ad84a15UL, 0xf2d99066UL, 0xe5294b8fUL, 0x2f1fb784UL, 0xa39f61f1UL, 0x3c3d4ec2UL, 0x935cfb5cUL, 0xc73257b2UL, 0xb5b0d04aUL, 0x36af89e4UL, 0xa35a7e6cUL, 0x6ec648fdUL, 0x480893a2UL, 0xaa2e393UL, 0x8f6be37cUL, 0x65af2cf4UL, 0xefeedbf0UL, 0x891c6c03UL, 0xcbb3493cUL, 0xaf7384f2UL, 0xbb5be160UL, 0xc977a075UL, 0x4f9ada8bUL, 0xd60abea9UL, 0x3cace2a5UL, 0x83d584fdUL},
    {0x2a2f09b3UL, 0x94884140UL, 0x2bf4ad11UL, 0x4d54eeaeUL, 0x79c613d3UL, 0x340675acUL, 0x342de237UL, 0x2fda9e4UL, 0x8444e7c0UL, 0x658f50c6UL, 0x3ccdf3edUL, 0x5c6978e5UL, 0x3d5f643UL, 0x4d8d1431UL, 0xf07d3ac0UL, 0x72e22320UL, 0x3914cd0eUL, 0x1e9773e5UL, 0x91bf3e7eUL, 0x2c4823a0UL, 0x4efe9ebeUL, 0x3cd0f084UL, 0x599fe584UL, 0xbeab66e6UL, 0x89b961d9UL, 0xae3d2e8fUL, 0xf714db69UL, 0x79dead91UL, 0xcd02bebfUL, 0xbedf7ce2UL, 0xd1dbaab1UL, 0x2dab9eaeUL, 0xa8d067feUL, 0x6dd2824UL, 0x67db9103UL, 0x9e5b0bdeUL, 0x20db5817UL, 0x13d12de7UL, 0xa584ca21UL, 0xe38a7d93UL, 0x1525dee1UL, 0x6ca573e5UL, 0x6064e34UL, 0xb45edbb2UL, 0xbe90965UL, 0x5be93addUL, 0x6448cb5bUL, 0xcec1e746UL},
};

static short f4(signed char a0, unsigned char a1, signed char a2);

static short f4(signed char a0, unsigned char a1, signed char a2)
{
    unsigned char v0 = (unsigned char)0x80000000UL;
    unsigned char v1 = (unsigned char)0x80000000UL;
    long v2 = (long)0x80000000UL;
    short v3 = (short)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    return (short)((unsigned long)(t_s8[0 & 3]) + (unsigned long)((unsigned long)(0) + (unsigned long)(~(unsigned short)(g_u8[1]))));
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
        fz_res[j * 8 + 4] = (unsigned long)f4((signed char)fz_in[j][12], (unsigned char)fz_in[j][13], (signed char)fz_in[j][14]);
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

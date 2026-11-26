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
    {0x1e244UL, 0xffff7795UL, 0x171ebUL, 0x6918UL, 0x5fa0UL, 0x80007539UL, 0x1bc88UL, 0xde21UL, 0xec08UL, 0x4501UL, 0xfca3UL, 0x96a6UL, 0x7fff7b7aUL, 0xdeadea66UL, 0xffffe3a1UL, 0x70e6UL, 0x156c2UL, 0x7f6dUL, 0xf052UL, 0x28cdUL, 0x7802UL, 0x65UL, 0x2a58UL, 0x1a9aUL},
    {0xf9eUL, 0xffff397dUL, 0x6d97UL, 0x2411UL, 0x1e598UL, 0x86bdUL, 0xf2b1UL, 0xc75bUL, 0x17cf2UL, 0x419eUL, 0xffacUL, 0x16e01UL, 0x5ad1UL, 0x53cUL, 0xffff7460UL, 0x4f87UL, 0x1e4d8UL, 0xc145UL, 0x487dUL, 0x7fffa138UL, 0x872UL, 0xc5adUL, 0x3fbcUL, 0x18127UL},
    {0x3495UL, 0xfe4fUL, 0x2179UL, 0x11424UL, 0x7ffbUL, 0x33c6UL, 0x44b7UL, 0x5057UL, 0x8000ceb5UL, 0x5d58UL, 0x3599UL, 0x7fff499cUL, 0xffffa5abUL, 0x4454UL, 0x80000a44UL, 0x441cUL, 0x7fff33f4UL, 0x1dde1UL, 0x6195UL, 0xeb00UL, 0x19310UL, 0x206fUL, 0x135eeUL, 0x444bUL},
    {0x34a0UL, 0xc8fdUL, 0xb89bUL, 0x800064d6UL, 0xf4f4UL, 0xb488UL, 0x2a3cUL, 0x9a64UL, 0x1be36UL, 0x2b1bUL, 0x8d30UL, 0xdeadde5eUL, 0xd3c6UL, 0x100bcUL, 0x4f08UL, 0xffff562dUL, 0xf00bUL, 0x894UL, 0x60f5UL, 0x977eUL, 0xaf44UL, 0xde58UL, 0x7fffdecfUL, 0x17b4UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xbf57333cUL, 0x85de1dd0UL, 0xbe7ab3a1UL, 0x3ed6ed7fUL, 0x954c377bUL, 0x420d065cUL, 0x466f421aUL, 0xf083ab94UL, 0xd2ce83fUL, 0x2507fa51UL, 0x1d44e987UL, 0xde61f9d4UL, 0x9912dce8UL, 0x2068fbb0UL, 0x7dc707f5UL, 0x1b6af39aUL, 0x57f1e673UL, 0x40803c2fUL, 0xd377b2d6UL, 0xfcfc5808UL, 0x8022f328UL, 0xf4434fe8UL, 0x22c14556UL, 0x98b2be43UL, 0xfcd7d5a3UL, 0x784c04f5UL, 0xab44fee5UL, 0xbb626aa3UL, 0x328aa279UL, 0xdb9be6aaUL, 0xf16fd543UL, 0xfebd28eUL, 0xe735c40fUL, 0x3373f002UL, 0x1c0d01b4UL, 0x9a79ca19UL, 0x6154675bUL, 0xfe98de27UL, 0x717d9273UL, 0x17f0bc46UL, 0x5f6dc494UL, 0x5fd521a7UL, 0x70789a7eUL, 0xdad9e2b6UL, 0x1aacc68eUL, 0x49933e0fUL, 0xff29f81UL, 0x73f802a2UL},
    {0xd3f64df9UL, 0x16870f2bUL, 0x594016eUL, 0x31666e60UL, 0x657cb1acUL, 0x2410436eUL, 0x5ed3fb6aUL, 0xc77992eUL, 0x57e84fdbUL, 0x2e3ea35eUL, 0xeba12c6eUL, 0xef59921aUL, 0x3d844f13UL, 0x12d72616UL, 0x20b431b0UL, 0x61fddc4fUL, 0xbc7e9700UL, 0x663d5f89UL, 0xa1ae1755UL, 0xb983cfd9UL, 0x1438a624UL, 0x27d4dee7UL, 0x488bdbffUL, 0x36166048UL, 0x6cc86d8aUL, 0xd86fd776UL, 0xf030d05cUL, 0xd26b1032UL, 0x63eceeafUL, 0x8331b0a4UL, 0x72f0afafUL, 0x7a011d95UL, 0xf5bdb8a6UL, 0xbd1104b9UL, 0x11c7b485UL, 0xba7d0579UL, 0x65dd14c9UL, 0x26e2b8bfUL, 0x8e2a2e09UL, 0x382813cdUL, 0xc3308f2UL, 0x85a73bd0UL, 0xba3427a9UL, 0xaa2ee66eUL, 0xae31d43cUL, 0x2b381ea2UL, 0x2eb2e01cUL, 0x963307a1UL},
    {0xe6128b24UL, 0x25ef760aUL, 0xfb2bea23UL, 0x4288224aUL, 0x161a2820UL, 0x741318d2UL, 0x9b3c0575UL, 0xe34d579UL, 0x1febc2bdUL, 0xe03a3241UL, 0x70114df4UL, 0xc03f15b3UL, 0xfa197fd6UL, 0x2bdde42UL, 0x8bfb72b0UL, 0x48ca1cebUL, 0xe3bc3213UL, 0xd561528aUL, 0x6536ca4cUL, 0x32ccf4edUL, 0x71499c5UL, 0x586e9830UL, 0x63a41df2UL, 0x80474f5dUL, 0x2019ab7bUL, 0xaceaf96eUL, 0x5b5cb94bUL, 0x7d2e3b99UL, 0x6a2fe5efUL, 0xc4439e5bUL, 0x31be8853UL, 0xf6260da7UL, 0x64e96871UL, 0x30c13770UL, 0xac397646UL, 0x7f7a0e67UL, 0x4e634ba1UL, 0xf4f91902UL, 0x9be1f14UL, 0xf7712c70UL, 0xc65e95e5UL, 0x982b1a48UL, 0x91ccb8bdUL, 0xcbf1e02cUL, 0xdb98b449UL, 0x60f6f85fUL, 0x13cf7a2eUL, 0xfff75bbaUL},
    {0x78b04b72UL, 0xb29dd431UL, 0x44cc4606UL, 0xa562032fUL, 0x9a65a3bdUL, 0x82d46f9bUL, 0x2dacc0acUL, 0x2e3bf34cUL, 0xd874aecUL, 0xe0c789b6UL, 0xafc98e03UL, 0x2ccb9819UL, 0x553cd6b0UL, 0x2cf63221UL, 0x1a4a8824UL, 0x6f1dfebcUL, 0x7b09de43UL, 0x16237134UL, 0x2af4eff6UL, 0x288e999aUL, 0x94a7aacdUL, 0x344c0422UL, 0x8b10b372UL, 0x3fd222b0UL, 0xd3399887UL, 0x4ad3eb24UL, 0x5bc333c8UL, 0xf1707a82UL, 0x1a211f68UL, 0xb1844edbUL, 0xdefeed4eUL, 0x77da5882UL, 0xfdff8326UL, 0xe1afd02cUL, 0xb600f17aUL, 0x9a40e615UL, 0x2b6a085aUL, 0xd869745bUL, 0xca457982UL, 0xcfabc0c9UL, 0x9b1f4536UL, 0xb86ad0fUL, 0x233bb911UL, 0xb8e93e7fUL, 0xc05310f6UL, 0x5f0a66a1UL, 0x805a9aeUL, 0xb8efeb2eUL},
};

static short f0(unsigned long a0, signed char a1, unsigned char a2);
static unsigned char f5(unsigned char a0, long a1, long a2);

static short f0(unsigned long a0, signed char a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if (00 * 00) {
    } else {
        (*p_u16) = (unsigned short)(a0);
    }
    return 00;
}

static unsigned char f5(unsigned char a0, long a1, long a2)
{
    long v0 = 07;
    unsigned char i1, i2, i3, i4;
    return (unsigned char)((long)(t_u32[(f0(v0, a2, g_s8[2])) & 3]) >> ((f0(g_s8[3], g_s32[1], t_s16[0 & 3])) & 31));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (signed char)fz_in[j][1], (unsigned char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned char)fz_in[j][15], (long)fz_in[j][16], (long)fz_in[j][17]);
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

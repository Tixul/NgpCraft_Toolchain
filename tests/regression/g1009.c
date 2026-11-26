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
    {0xdeada1f8UL, 0xf289UL, 0xdeadfdaeUL, 0xa343UL, 0x15f4aUL, 0x1764UL, 0x51d1UL, 0xdead42cfUL, 0x59faUL, 0xc791UL, 0xf315UL, 0xdead1b41UL, 0x11e2UL, 0x15f7UL, 0x7233UL, 0x1f0b6UL, 0x35e1UL, 0x80002972UL, 0x8b11UL, 0x1075cUL, 0xa069UL, 0x15fd4UL, 0xbac0UL, 0xe5fUL},
    {0x9114UL, 0x81baUL, 0x9c4cUL, 0x2200UL, 0x10306UL, 0x85fdUL, 0xdb0fUL, 0x800038f0UL, 0xce3eUL, 0x13b58UL, 0x71a1UL, 0xb7ebUL, 0xf30bUL, 0xa9dbUL, 0xff2UL, 0x7e60UL, 0xaaedUL, 0x7fffec9aUL, 0x43e8UL, 0x11a17UL, 0x6ce1UL, 0x5c6aUL, 0x8c5aUL, 0xbec6UL},
    {0xa391UL, 0x14acbUL, 0x31c5UL, 0xed68UL, 0xea7dUL, 0xe4d2UL, 0xedf5UL, 0x7fff9388UL, 0x1de24UL, 0x554bUL, 0x53afUL, 0x903fUL, 0x9f0cUL, 0x11933UL, 0x5feaUL, 0x70b9UL, 0xd476UL, 0x35c1UL, 0xfb7aUL, 0x1f590UL, 0x4ca0UL, 0xfd11UL, 0x669UL, 0x13717UL},
    {0xbf5dUL, 0x8823UL, 0x104bUL, 0x2ea8UL, 0xbefcUL, 0x1c527UL, 0xdeadf0bdUL, 0x80008fa1UL, 0x103dUL, 0x7fffd23eUL, 0xdead75f0UL, 0xc7dcUL, 0x228bUL, 0xb19eUL, 0x2accUL, 0xdeadc0f6UL, 0xdb1dUL, 0xb2a1UL, 0x2321UL, 0xe19eUL, 0x278dUL, 0x14d31UL, 0x9393UL, 0x7fff4cd7UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xc458de5UL, 0x3c588f4cUL, 0x304d1fcaUL, 0x8faacc15UL, 0xb0e75deUL, 0x2eeb112aUL, 0xaee6c9d2UL, 0xbbb09926UL, 0xe914eb51UL, 0xa36de570UL, 0xd1c59920UL, 0x2a5b8277UL, 0xc2b6a679UL, 0xe22ffab2UL, 0x4b87a305UL, 0xcd917aabUL, 0xd082d8d6UL, 0x13b68356UL, 0x54dbbe4bUL, 0x7449afe4UL, 0xed16c3e5UL, 0xa4340054UL, 0x206a4d29UL, 0xf8d6dc63UL, 0xc00accadUL, 0x97fcd09dUL, 0x7231d3abUL, 0x84973290UL, 0x6eaf0559UL, 0x50ac1f68UL, 0xe80c66caUL, 0x5ee24315UL, 0xda817d16UL, 0x778a6a13UL, 0x2f285eaUL, 0x259254cfUL, 0xf9c3c5c0UL, 0xb7d83414UL, 0x4f3bf740UL, 0xc38b909cUL, 0xe81488b7UL, 0x89dbeefbUL, 0x51fb80e5UL, 0xfc81d890UL, 0x4199eee1UL, 0x16215464UL, 0xd17acfaUL, 0xdc8aae54UL},
    {0xefbb3956UL, 0x1e1728ecUL, 0x838fb6a8UL, 0x9770679fUL, 0x8fa7939cUL, 0xf0fd6525UL, 0x52f063d8UL, 0x8bdc2be7UL, 0x69a6a124UL, 0x57d6e073UL, 0xd89b069eUL, 0x6d1af60dUL, 0xb6195800UL, 0x1da63be5UL, 0x9039e329UL, 0xe0be739eUL, 0x75681414UL, 0xa8291e11UL, 0x227bce9aUL, 0x7d87b37bUL, 0x69562206UL, 0x795269c0UL, 0x1f913d60UL, 0x81770b6cUL, 0x30037ac4UL, 0xda1a7fcfUL, 0x33597633UL, 0xc6ff965UL, 0x8c1fe7a4UL, 0xdfb2215aUL, 0x5f3439cfUL, 0xdcc38936UL, 0x37a96dc3UL, 0x97fbd41eUL, 0x3977e89fUL, 0x5f7646a7UL, 0x38423491UL, 0x79549d77UL, 0x88c8633dUL, 0x1ec03749UL, 0xfe2dcb7fUL, 0x8b1a7771UL, 0xab74cd59UL, 0xaba42e07UL, 0x373fd92dUL, 0x7339bb9cUL, 0xc8847e63UL, 0xfdc14c94UL},
    {0x6982245dUL, 0x1b848a0bUL, 0x2d044291UL, 0x16654e52UL, 0x160f6c80UL, 0xbb40a9e8UL, 0x7a8d702dUL, 0xe0f3139bUL, 0x6a40b76bUL, 0x6de5157dUL, 0xf36e1236UL, 0x87fff73aUL, 0x3a2d277UL, 0x57ee003bUL, 0xc7fe690aUL, 0x32a9ab1UL, 0x55a0c57UL, 0xd9bcf829UL, 0x4c75362eUL, 0x6c0712e4UL, 0x806a5d9eUL, 0x57dd77f2UL, 0xa3fb4ac8UL, 0x98287295UL, 0xa975f901UL, 0x67a6030eUL, 0x612f9f19UL, 0x3849f28UL, 0xa7d18f65UL, 0x34d76a2dUL, 0x52225d68UL, 0xba624629UL, 0xc55be6f9UL, 0xb2c71ae2UL, 0xb6f21359UL, 0x431bed61UL, 0xf488c3f5UL, 0x28f16929UL, 0xb5505c84UL, 0x67424f3UL, 0x468fdbfUL, 0xa405d400UL, 0xef2445b3UL, 0x5349b94bUL, 0xb62d352cUL, 0xdbccdb9eUL, 0x88c4659cUL, 0xa640a48fUL},
    {0x7428e26UL, 0x65968d19UL, 0x7050545aUL, 0xb447fb4fUL, 0xed6e364fUL, 0x4a796adbUL, 0xa2cb8a0aUL, 0x82139d79UL, 0xf38a8451UL, 0x1bd3e28cUL, 0xd70303f0UL, 0xb8b47f90UL, 0x92961640UL, 0x6f3d9182UL, 0x155ba655UL, 0x49eac420UL, 0x7d9b8b96UL, 0xde859e6aUL, 0x9646ce46UL, 0xbcc8e34cUL, 0x6a66e72eUL, 0x76c93c43UL, 0x870b2f4aUL, 0x9fda8ff6UL, 0x1469e1ebUL, 0x5b2e66f6UL, 0x2c3d2138UL, 0x24901361UL, 0x34a9fd84UL, 0xb2ab889aUL, 0x386f730fUL, 0x899573dbUL, 0xb3c0b013UL, 0x36db63d9UL, 0x4dd545b1UL, 0xf2ddfed7UL, 0x3287a027UL, 0xfe9afe15UL, 0x1984a229UL, 0xfcd2d55fUL, 0x91cc5086UL, 0x6411dfe5UL, 0x290a8b33UL, 0x53b2bb5aUL, 0x8d78c58UL, 0x3b6531c7UL, 0xe9e959e7UL, 0xdaa33cefUL},
};

static short f2(unsigned char a0, unsigned char a1, signed char a2);

static short f2(unsigned char a0, unsigned char a1, signed char a2)
{
    short v0 = (short)0x12345UL;
    unsigned short v2 = 0255;
    unsigned char i1, i2, i3, i4;
    if (0) {
    } else {
        v2 = (unsigned short)((a2) ? (1 ? (00 - (unsigned long)(1)) : (a1)) : 0);
    }
    return (short)(v2);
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
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (unsigned char)fz_in[j][7], (signed char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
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

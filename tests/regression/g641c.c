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
    {0xffff907eUL, 0xa50UL, 0x12aaeUL, 0x1a5e8UL, 0xffffb49cUL, 0x7fff2665UL, 0x4d28UL, 0x7fff8579UL, 0x12c93UL, 0x6f39UL, 0x354eUL, 0xd7a6UL, 0xaa43UL, 0xa0fcUL, 0xffffd8bcUL, 0xba7aUL, 0x45e7UL, 0x2003UL, 0x9fc1UL, 0xdead553cUL, 0x3ef7UL, 0xb5f5UL, 0x8000a3dcUL, 0x162f6UL},
    {0xad5cUL, 0xe5c9UL, 0x1747UL, 0x80007dfaUL, 0x8d04UL, 0xc66UL, 0x1ece8UL, 0xfffff594UL, 0xa85cUL, 0x280UL, 0x177c9UL, 0x2637UL, 0xa3cdUL, 0x5f4cUL, 0x542aUL, 0x9b2cUL, 0xe032UL, 0x7cdeUL, 0x800068a3UL, 0xdeadfb78UL, 0xab07UL, 0x38f8UL, 0xdc15UL, 0x1d111UL},
    {0xf51UL, 0x6460UL, 0x21fdUL, 0x8c9aUL, 0x4578UL, 0x6aeUL, 0xa0caUL, 0x7fffa34aUL, 0xb920UL, 0xf11dUL, 0x19afbUL, 0xdea1UL, 0xe7UL, 0x5219UL, 0x2231UL, 0xa7fdUL, 0xc900UL, 0x11dcdUL, 0x29c5UL, 0x7fffce61UL, 0x7907UL, 0xb65UL, 0xffff0023UL, 0xbef4UL},
    {0xc72fUL, 0x7fff22e2UL, 0x22ecUL, 0xd741UL, 0xdd1aUL, 0x4977UL, 0x55aeUL, 0x2869UL, 0x361bUL, 0xffffc5b8UL, 0xc35bUL, 0x8000c55aUL, 0xbfddUL, 0x17168UL, 0x6c3eUL, 0x5eccUL, 0xaf75UL, 0xb59dUL, 0x7fff7ca6UL, 0x800040bcUL, 0x7fffdbffUL, 0x1268UL, 0xfdf0UL, 0x4e54UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xa8c3187cUL, 0xc57850f9UL, 0x21654982UL, 0xa317eb9bUL, 0x69657798UL, 0x34471fe6UL, 0xbb48907dUL, 0xa7aaaaaUL, 0x4c7b0cb4UL, 0xe6427c3bUL, 0xfd43c018UL, 0x70bd3a8eUL, 0xd68d631bUL, 0xb4fa4183UL, 0xb4368d61UL, 0x6c714ecUL, 0x72dbe656UL, 0xf200afffUL, 0xa2f0aac7UL, 0xc6dca9e8UL, 0x7ffd9590UL, 0x762ea905UL, 0xa9c01708UL, 0x389744aeUL, 0xd6453dcbUL, 0x77b162d3UL, 0x7c1d8c56UL, 0xb79ad6bfUL, 0xb3742bf5UL, 0xb3937e79UL, 0xb7b28dd0UL, 0x928a2421UL, 0xe36f413cUL, 0x4bd487UL, 0x42cb16a0UL, 0x55222df8UL, 0xd6b8118aUL, 0x4c737aaaUL, 0xce819f76UL, 0x7aa73c1aUL, 0xcd90aad3UL, 0xd8313b13UL, 0xb0ce4d9fUL, 0x599962edUL, 0xbc98e336UL, 0x3abf4cc5UL, 0x16ed407dUL, 0x38840567UL},
    {0xb7c210c1UL, 0xbfb349a7UL, 0x3bfadeabUL, 0x9fb15a79UL, 0xe1576237UL, 0x60ae1a58UL, 0xfcbf9e49UL, 0x3a45eb54UL, 0x2c76a8e2UL, 0xd38d30f9UL, 0xfe0bb5bUL, 0x4ea2e442UL, 0x35d063d6UL, 0x252abf9bUL, 0x7bd7a147UL, 0x6b7493acUL, 0xa60b6ccdUL, 0x50ae8c64UL, 0x2ce4cdc0UL, 0x301e0e5dUL, 0x829f70bUL, 0x8bcd4420UL, 0x64513f65UL, 0x70499107UL, 0x778ac1f0UL, 0xb8ea6591UL, 0xd97d8e13UL, 0xd3dc642eUL, 0x113464f1UL, 0xde31c6d6UL, 0x54d50592UL, 0xda720519UL, 0xc07a8a1fUL, 0x9dfb556UL, 0xc38bcd60UL, 0x4b42b1deUL, 0x78740c28UL, 0x5620c600UL, 0x2599ce8eUL, 0x8427e921UL, 0x7ef2b02bUL, 0x8403b010UL, 0xc13ac80UL, 0xf9b7d76UL, 0x981d765aUL, 0xafe28bcbUL, 0xde189beUL, 0x32400a74UL},
    {0x6a36f5e9UL, 0x2edf7f99UL, 0xecfb292eUL, 0x71040222UL, 0x2066fbd8UL, 0x3edb5996UL, 0x48f560d2UL, 0x1f5ba74bUL, 0x68d084caUL, 0x4b42867dUL, 0x837e3a2eUL, 0x1176ec3UL, 0xe8245c0bUL, 0xf9e7538eUL, 0xa112b120UL, 0xec60ed09UL, 0xe26a6ae2UL, 0xd3cdde84UL, 0x65bb0cfbUL, 0xd9293a79UL, 0xb819407UL, 0xa09241adUL, 0xd1da12bbUL, 0x69fc4eacUL, 0xdc4cc0ceUL, 0x564f5345UL, 0xa0fe9a6bUL, 0x1b4f2fc6UL, 0x9894dea0UL, 0xc70d8000UL, 0x4ba2b1b3UL, 0xd1a633b2UL, 0x968b3ec0UL, 0x1754786eUL, 0x891471d9UL, 0x5c1ae8eeUL, 0x11da0a36UL, 0xe7a96a1fUL, 0x90157fb4UL, 0x8c741e9fUL, 0x808d6a64UL, 0x93f7a420UL, 0x124e20f1UL, 0x89916527UL, 0x48b480d1UL, 0xe873c664UL, 0x64189543UL, 0x1c4360a8UL},
    {0x3a5145f1UL, 0x8004711dUL, 0xa6ec12a7UL, 0x732cd01UL, 0x435ef1d3UL, 0x9616d651UL, 0xc8b1d6a6UL, 0x747a52b6UL, 0x4ab3910aUL, 0x1e7f5e01UL, 0xf0f8fc09UL, 0x4954ffadUL, 0x851b338eUL, 0xa1ac37eeUL, 0xc2c83e38UL, 0xca15c575UL, 0xf6e2719dUL, 0x64340b15UL, 0x6bc0d2a9UL, 0x552430a3UL, 0xf48ccb10UL, 0x6c8aff8aUL, 0x6ae57badUL, 0xb5c99c6eUL, 0xc7805a36UL, 0x334b7f1bUL, 0xd1c47a12UL, 0x78289f1bUL, 0x6a859b9UL, 0x78ab77b2UL, 0x30e013cbUL, 0x9f2793b1UL, 0xa5994f6bUL, 0xbd6e8e03UL, 0xfdc3cc02UL, 0xc324e702UL, 0x33573449UL, 0x11931d5cUL, 0x256e37a9UL, 0xc01c07acUL, 0x3d41589eUL, 0x32148fbcUL, 0xdf10cbc9UL, 0x6bf2d554UL, 0x5e95874UL, 0x5cba187dUL, 0xf98d8ccaUL, 0x8ae0e0c4UL},
};

static long f4(long a0, unsigned char a1, long a2);

static long f4(long a0, unsigned char a1, long a2)
{
    unsigned short v0 = (unsigned short)0xffffU;
    short v1 = (short)0xffffU;
    unsigned char i1, i2, i3, i4;
    (*p_u16) = (unsigned short)(-(unsigned char)(00 ^ (unsigned char)(5)));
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
        fz_res[j * 8 + 4] = (unsigned long)f4((long)fz_in[j][12], (unsigned char)fz_in[j][13], (long)fz_in[j][14]);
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

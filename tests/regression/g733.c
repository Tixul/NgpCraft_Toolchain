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
    {0x75deUL, 0x447cUL, 0xc360UL, 0xdeade33fUL, 0x8f5dUL, 0x7177UL, 0x7d5dUL, 0xa90eUL, 0x80aUL, 0xcea0UL, 0x8000d1b3UL, 0xffff94f9UL, 0x293fUL, 0x341aUL, 0xb8ebUL, 0x110UL, 0xdeaddc45UL, 0xa17UL, 0x5382UL, 0xffff2d9cUL, 0x7fffff8dUL, 0x748bUL, 0x80009eefUL, 0xf5f9UL},
    {0xccf2UL, 0xaa60UL, 0xffffa0d5UL, 0x7fffcfb4UL, 0x18ce2UL, 0x1991eUL, 0x133dUL, 0xeb9bUL, 0x5df8UL, 0x8b9bUL, 0x2218UL, 0xcd5UL, 0xa760UL, 0xc62eUL, 0xdead0a00UL, 0x6a7UL, 0xe0c5UL, 0x8000ec28UL, 0x16ef4UL, 0x7fffd3ddUL, 0xd9f9UL, 0x7fff59b2UL, 0xd2feUL, 0x6277UL},
    {0x3f1dUL, 0x7a20UL, 0xb9f4UL, 0x6c03UL, 0xffff2730UL, 0xdd6aUL, 0xcea6UL, 0xdead582aUL, 0x564cUL, 0xaaccUL, 0x66a8UL, 0xffff85c2UL, 0x44c1UL, 0x786eUL, 0x800010bcUL, 0x6381UL, 0x7fff7102UL, 0xdead6468UL, 0xcbd6UL, 0x7fffbdfbUL, 0xffff423dUL, 0x1c4cUL, 0xfd21UL, 0xc001UL},
    {0xbbbaUL, 0x62d0UL, 0x1afbUL, 0x3b65UL, 0x653bUL, 0x29beUL, 0x80000926UL, 0x5c0UL, 0x80007f3bUL, 0x5606UL, 0xcae6UL, 0x14d28UL, 0x1ca3UL, 0x8000e9d3UL, 0xeeafUL, 0x8609UL, 0x8000367dUL, 0x51b1UL, 0x12f85UL, 0xf654UL, 0x1affeUL, 0xe58cUL, 0xdeadf65aUL, 0xd6cUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x955d6db9UL, 0x1c27ea4bUL, 0x25d144d1UL, 0x28a13561UL, 0x2794145dUL, 0xfc0f7d21UL, 0x9d4de282UL, 0x76126ef6UL, 0x9af9bceeUL, 0xeadd4d83UL, 0x68ea9c89UL, 0xe32d8fcaUL, 0x16eb6f15UL, 0xd2e1c1f8UL, 0xafcec096UL, 0x5fc3f67dUL, 0xeb1c3bd2UL, 0xf7c4bffdUL, 0xcff5eb42UL, 0x8d5c1ea2UL, 0x81f28891UL, 0x27000b2UL, 0xab4c7302UL, 0x754c71dUL, 0x513e3171UL, 0xb89740caUL, 0x1faf3cf1UL, 0x38686695UL, 0x434c8373UL, 0x9961c6dcUL, 0x5e7c4e62UL, 0x4f9a7888UL, 0xb22d4f3dUL, 0x55a8fcfbUL, 0xbcf9b3b5UL, 0xdd39700dUL, 0xd58a8ae9UL, 0xea1b903eUL, 0x77178efdUL, 0x54a0e7daUL, 0xec17a6e4UL, 0x210f5f1bUL, 0xd107b632UL, 0xa2996fb8UL, 0xbb6b47f3UL, 0x30b471aaUL, 0x59175220UL, 0x4485db7aUL},
    {0x51ef9f51UL, 0x5138d38bUL, 0x1244e597UL, 0xd767c7ccUL, 0x8083d876UL, 0x369a0ef0UL, 0x349e4d54UL, 0x1fbccbffUL, 0xc7b3663UL, 0x10a1b818UL, 0xa6bd83d8UL, 0xd6c0c249UL, 0x3b28c94UL, 0x2697a986UL, 0x363273b0UL, 0xd2badae0UL, 0xa18bf033UL, 0x614a8017UL, 0x8d3b7c29UL, 0x2186397fUL, 0xd2a00640UL, 0x9eb2a3bbUL, 0x883bd0feUL, 0x4621185cUL, 0x8fe6152UL, 0x7478a253UL, 0x8d0fd081UL, 0xc898ff3UL, 0xc67d04b6UL, 0xa4d18c45UL, 0xc86e3b01UL, 0x76bfe973UL, 0x8787ad56UL, 0xa70d187cUL, 0xfd8b90b5UL, 0x153504a5UL, 0x47b79e42UL, 0x4b98a195UL, 0xc48b1b56UL, 0x570d8bc9UL, 0xc86c1257UL, 0x535b055fUL, 0x11b3cb4eUL, 0xb499302dUL, 0x47517d8dUL, 0xfa145ae3UL, 0xf70382e0UL, 0x363b3beeUL},
    {0xccbe9958UL, 0xd34a7f67UL, 0x2792a60cUL, 0x18c946e8UL, 0x111df666UL, 0x7c0957dcUL, 0x536d1720UL, 0x74a682d0UL, 0x445244b8UL, 0x7c836dfaUL, 0xdedfec64UL, 0xb7646bfUL, 0x59b93fc0UL, 0xd98c614dUL, 0x96c92c91UL, 0xf5a94847UL, 0x95203d3dUL, 0x43fe6f3UL, 0x6a46d89dUL, 0xe428d991UL, 0x355da1deUL, 0x142874ebUL, 0x599ab1dcUL, 0x9525a980UL, 0xed8257dUL, 0xf64b54f8UL, 0xa11b98ffUL, 0x9402aac4UL, 0xcb99401fUL, 0x76961ccUL, 0xb173541bUL, 0xab106b18UL, 0x68c2b03cUL, 0x5b8dbd87UL, 0x46507ddbUL, 0x78aca8f2UL, 0xb1887436UL, 0xc90da4baUL, 0x579bf4caUL, 0xa4771cc5UL, 0x424586e7UL, 0xf63b4b34UL, 0x5b32afc5UL, 0xd8dac795UL, 0xe2c6e01cUL, 0x2cab5dbfUL, 0x85795bdUL, 0x37f2a145UL},
    {0x4009b8f9UL, 0xfb6bc74cUL, 0x7bdd1e7eUL, 0xa6ab82a3UL, 0xe8d9dbe2UL, 0x7afb9431UL, 0xb20ec518UL, 0x5ec8f364UL, 0x12a77f08UL, 0x1123f269UL, 0x5f32798cUL, 0xe279f41eUL, 0x679beeaaUL, 0xe3b083bUL, 0x8dee4172UL, 0xd5931ebcUL, 0x6783e29eUL, 0x1b710d91UL, 0xfbd4b8b4UL, 0x79b85772UL, 0x7d5614e0UL, 0x50391373UL, 0xd18a6a85UL, 0x72b09a62UL, 0x6b8c45baUL, 0x8e78a95cUL, 0x602021a2UL, 0xd4a7f6b6UL, 0xc126e08UL, 0xf71b548cUL, 0x80be357cUL, 0x5b88711fUL, 0xb26cbf2UL, 0x5e7930a5UL, 0xeeee70f0UL, 0x3881c217UL, 0x7ac9647fUL, 0x7c1c2915UL, 0xfa5a0946UL, 0xedfa3983UL, 0x88a0cff0UL, 0x2650497aUL, 0x30df3f1fUL, 0x75df370cUL, 0x6ea31c35UL, 0x6de10dcUL, 0xf59101fUL, 0x4d9a4e96UL},
};

static short f4(signed char a0, short a1, short a2);

static short f4(signed char a0, short a1, short a2)
{
    unsigned char i1, i2, i3, i4;
    return (short)((long)(t_s32[(0xffffffffUL) & 3]) >= (long)(t_s32[(t_s16[0 & 3]) & 3]));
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
        fz_res[j * 8 + 4] = (unsigned long)f4((signed char)fz_in[j][12], (short)fz_in[j][13], (short)fz_in[j][14]);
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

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
    {0x2e0cUL, 0xbbb1UL, 0x226cUL, 0xba15UL, 0xe9dfUL, 0xfb7bUL, 0x91c3UL, 0x5decUL, 0x11411UL, 0x93f3UL, 0x64UL, 0xfe0fUL, 0x472cUL, 0x1dbadUL, 0x41b7UL, 0x81c4UL, 0x71b3UL, 0xffff5e65UL, 0x157d1UL, 0x83e1UL, 0x2512UL, 0xb973UL, 0x7fff1d9fUL, 0x952aUL},
    {0x35b3UL, 0xc26UL, 0x5ab2UL, 0xffff7bc5UL, 0x99cbUL, 0xc093UL, 0xd8b8UL, 0xb813UL, 0x7ffff8d4UL, 0x53fUL, 0xdead2cb4UL, 0xe143UL, 0x8261UL, 0x1ffabUL, 0x1b6UL, 0xc5b2UL, 0x1af8UL, 0x4b5UL, 0x6766UL, 0x80002151UL, 0xc36eUL, 0x4799UL, 0xdc41UL, 0x88d2UL},
    {0xb182UL, 0xe000UL, 0x1dcfUL, 0x19e10UL, 0x7b30UL, 0x1ebbaUL, 0x1fec3UL, 0xffffae87UL, 0xb42cUL, 0xcb50UL, 0x74cdUL, 0xdeadedd8UL, 0xe372UL, 0xca66UL, 0xffff1c19UL, 0xc1cdUL, 0xd75UL, 0x8a15UL, 0x92d1UL, 0x80009b00UL, 0x296fUL, 0x340dUL, 0x258UL, 0xeb49UL},
    {0xfa10UL, 0x2c5dUL, 0x8eccUL, 0x7fff91bfUL, 0x2cbbUL, 0x237bUL, 0xd9a3UL, 0x1fbf0UL, 0xffffb9c9UL, 0x24aUL, 0xdeade29fUL, 0x2e08UL, 0xe451UL, 0xdeada9b8UL, 0x6193UL, 0x1edb6UL, 0x14fUL, 0x6647UL, 0x11c5fUL, 0x9673UL, 0xfaf1UL, 0x3a3dUL, 0x8532UL, 0x10dd2UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x9f9ba578UL, 0xf9aead6bUL, 0x8c852218UL, 0xb145fa84UL, 0x673b89dbUL, 0xf62a74ddUL, 0xf90d5f80UL, 0x4dab46adUL, 0x91947448UL, 0x27156bc9UL, 0x814e3b38UL, 0xa3943ba1UL, 0x54dd3763UL, 0x2715870dUL, 0xc707a2acUL, 0x26d91143UL, 0x630a154fUL, 0xc05be5dfUL, 0xeb540d18UL, 0xe4c3c34cUL, 0x69f634ddUL, 0x841f7899UL, 0xb77b9a39UL, 0x226264e5UL, 0x35b855a9UL, 0xc9e5c8fdUL, 0x902d5c65UL, 0xf25c5d70UL, 0x1fa18123UL, 0xb3e631UL, 0x3da6788bUL, 0xabae3296UL, 0x1eafc355UL, 0xf422e2cbUL, 0x1f1c010dUL, 0x6c16da15UL, 0xf6e4e81eUL, 0x250b7028UL, 0xe4ae0e5dUL, 0xace17961UL, 0x7d6cb61cUL, 0x9b07fb1cUL, 0x6d3d6ea6UL, 0x18ddcb49UL, 0x24e080b8UL, 0xd9224783UL, 0x982944a1UL, 0x719af45cUL},
    {0x732d20b0UL, 0x876f91baUL, 0x75656b97UL, 0x1ced721bUL, 0x7eb4a535UL, 0xc68078feUL, 0x70dbe623UL, 0x89cfe3d9UL, 0xb809fef7UL, 0x573521b9UL, 0x5abbb14cUL, 0xac811309UL, 0x9f73de7eUL, 0xf41b25b6UL, 0xc17b4bf6UL, 0x60cb9a1dUL, 0x3349aaf8UL, 0x94f637adUL, 0x7f7a6768UL, 0x1ada8989UL, 0xad975336UL, 0x84f2a87cUL, 0x49f3564bUL, 0xde31c97aUL, 0x108a4be9UL, 0x595c60dcUL, 0x305ea775UL, 0x67e31f7UL, 0x9c6b3bfeUL, 0xe06b66b6UL, 0x65c4f14dUL, 0x5b6a9be8UL, 0xd558e274UL, 0xe265ac30UL, 0x92cc68feUL, 0x3477b82fUL, 0x5f236c82UL, 0x73c6cddfUL, 0x9c991581UL, 0xf5e44ab9UL, 0x1b9334a8UL, 0xff92308aUL, 0x27465487UL, 0x8e467c92UL, 0x163425a7UL, 0x5956a058UL, 0x77c4cd04UL, 0x8099f6aeUL},
    {0x6de91218UL, 0x974b628eUL, 0xd1e7821aUL, 0xe2764ae1UL, 0x2629dfbdUL, 0x95776666UL, 0xf27722f4UL, 0xd6090432UL, 0x62e341a1UL, 0xe13c4a65UL, 0x9b248beeUL, 0xeb91042fUL, 0xaf6f46bdUL, 0x32a044acUL, 0x159a4c79UL, 0x25a11c3cUL, 0x833b2824UL, 0x81d81554UL, 0x11562d99UL, 0x4563b28UL, 0x7635a048UL, 0xb3d6fff8UL, 0x7f5ea0dbUL, 0x9e255fd5UL, 0x9c184ef8UL, 0x8c65efc5UL, 0x373af3feUL, 0x490635b8UL, 0x1022d2a8UL, 0xb6c8097bUL, 0x9a58d85fUL, 0xa8bf5abeUL, 0x922be40bUL, 0x83cb1096UL, 0x1b8ee3cbUL, 0x5ca4ad5aUL, 0xd838e1acUL, 0xe0acd0f0UL, 0x28f600d1UL, 0xd4c35ec8UL, 0xb2db39a0UL, 0x5b2a8b26UL, 0xf40d95c2UL, 0xaf7be7c8UL, 0xf3df71a6UL, 0xdac4f1d1UL, 0x1e95297bUL, 0x295b688fUL},
    {0x84e4f849UL, 0xa9c7c64eUL, 0x58a1f28UL, 0x6a26bbcaUL, 0x8bbff3e6UL, 0xe0843aebUL, 0x9bb34df7UL, 0xd3c9d5aUL, 0xf90fcd41UL, 0xb5f5be0cUL, 0x36a0c4ceUL, 0xae523aaaUL, 0xdd33e63fUL, 0xfb99ffb4UL, 0x4418f33UL, 0x785efca1UL, 0xf54e6a75UL, 0x4b80bad8UL, 0x566b2ea5UL, 0x7916f80cUL, 0xd9690b25UL, 0xd9a73c17UL, 0xd69faf46UL, 0x56796502UL, 0x557908e1UL, 0xb32680d1UL, 0x9b6526b3UL, 0x77097c71UL, 0xda3cbd45UL, 0xd5665e0UL, 0xdbd1c3d5UL, 0xd4298f56UL, 0x15656c6eUL, 0x94a06cccUL, 0x2d5542daUL, 0xe7d31b3bUL, 0x914b41aeUL, 0xd78d81ddUL, 0x4221c5caUL, 0x13dca272UL, 0x1dd922e8UL, 0x950ae115UL, 0x13ef64b4UL, 0x86080c5cUL, 0x707e566aUL, 0x95762f52UL, 0xbc993b11UL, 0xc0473a8fUL},
};

static long f4(unsigned short a0, unsigned short a1, unsigned long a2);
static unsigned char f5(signed char a0, signed char a1, long a2);

static long f4(unsigned short a0, unsigned short a1, unsigned long a2)
{
    unsigned long v1 = (unsigned long)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
        if (0x12345UL) {
            t_u8[0 & 3] = (unsigned char)(a2);
        } else {
        }
    }
    return 00;
}

static unsigned char f5(signed char a0, signed char a1, long a2)
{
    unsigned char v1 = (unsigned char)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    if (((long)(0x80000000UL) > (unsigned short)(a0)) ? 0 : (f4(0, t_s8[0 & 3], v1))) {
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
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned short)fz_in[j][12], (unsigned short)fz_in[j][13], (unsigned long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (signed char)fz_in[j][16], (long)fz_in[j][17]);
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

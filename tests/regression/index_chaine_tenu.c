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
    {0x1836UL, 0xffff61d9UL, 0x1343UL, 0x1642dUL, 0x6630UL, 0x8872UL, 0x7766UL, 0x2a15UL, 0x7ddbUL, 0x91e6UL, 0x90d8UL, 0x6bd0UL, 0x1f164UL, 0xdead1636UL, 0xa0ffUL, 0x4d4dUL, 0x7fff01a9UL, 0x3927UL, 0x70e1UL, 0x1843UL, 0xe4b8UL, 0xdead6151UL, 0x744eUL, 0xdeadf7f6UL},
    {0x8b3bUL, 0x2ed8UL, 0xc7d8UL, 0x6c8cUL, 0x9UL, 0x7a94UL, 0x9599UL, 0x7fff8919UL, 0xd4e8UL, 0x5e55UL, 0x553bUL, 0xdead4d91UL, 0x119e8UL, 0x137e4UL, 0x2755UL, 0x6b69UL, 0x1fe8UL, 0xb0UL, 0xe134UL, 0xc3b2UL, 0x398UL, 0x64c5UL, 0xdead7f85UL, 0x5421UL},
    {0xa130UL, 0xffff9d25UL, 0x3390UL, 0x51e2UL, 0x3376UL, 0x8000420dUL, 0xbedbUL, 0x6c64UL, 0xf5a7UL, 0x3d97UL, 0x9251UL, 0xdead7805UL, 0xc244UL, 0xffffae3fUL, 0x1969UL, 0x1a76UL, 0x7fff1f23UL, 0x1fc66UL, 0xce70UL, 0xd3eUL, 0x9015UL, 0xdead9988UL, 0x800080c7UL, 0xbcf2UL},
    {0x3c96UL, 0x4ba7UL, 0xd87dUL, 0xffffd11cUL, 0xba33UL, 0x16798UL, 0xe2b5UL, 0x7fff1334UL, 0x52c2UL, 0xbd13UL, 0xe733UL, 0x1866eUL, 0xdead868bUL, 0x60f5UL, 0x24a3UL, 0x7fff81d7UL, 0xffffc6cbUL, 0x9ee1UL, 0x55e5UL, 0x9c48UL, 0xa2eeUL, 0xffff908cUL, 0xdead2ce7UL, 0x7c4bUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x6b976480UL, 0xf1fb8c38UL, 0x4a6edd20UL, 0x78b1e543UL, 0xe3972030UL, 0xcfa996cUL, 0x8ed9d4e1UL, 0xd1a14daaUL, 0x27572e88UL, 0x7ad02b9eUL, 0x7b3c452UL, 0x8c52b3eUL, 0xff36084aUL, 0xfeaf22a4UL, 0x4033cb6aUL, 0xd73eddf4UL, 0xcb092b12UL, 0x9ead1db4UL, 0x661f0ae2UL, 0xcc1eb427UL, 0xcad34b8UL, 0xecd3e5bcUL, 0xc679524aUL, 0xddc11153UL, 0x4d38a2abUL, 0x59be26cbUL, 0x44c37f9fUL, 0xaad95efUL, 0x72d09031UL, 0x805e4693UL, 0x82838fafUL, 0x9e669494UL, 0x92404575UL, 0xbc6e5e94UL, 0xb615b0bfUL, 0x701b4db7UL, 0xc38a95deUL, 0x4dde8b72UL, 0x99584825UL, 0x35952bddUL, 0x8b27e0c0UL, 0xdc643842UL, 0xeb1ad2f7UL, 0x980dfb4aUL, 0xc240e83bUL, 0x8317415bUL, 0x921bca03UL, 0x10958909UL},
    {0xab555de6UL, 0xf28f9f3bUL, 0x4e2367d6UL, 0x1f634197UL, 0xdeb8073cUL, 0xf9cb2326UL, 0xceb1261fUL, 0x77c06b17UL, 0x48ac2230UL, 0xd55c35bcUL, 0xc61f1884UL, 0xc18301a5UL, 0xac3ddb74UL, 0xe89394eeUL, 0x38ff9c29UL, 0xdea14769UL, 0x4d8a3dcbUL, 0x6e97ed87UL, 0xb2cb5449UL, 0xe7cc68adUL, 0x3e4cac1aUL, 0xe36228ffUL, 0x7bc350b8UL, 0x26c1c9ceUL, 0x39b36af2UL, 0xf78f97acUL, 0x5183f6c3UL, 0x60200f6bUL, 0x1c908ffbUL, 0xa5a4c8ddUL, 0x9ae0b56bUL, 0x10324a85UL, 0x1f2b75edUL, 0xb2f49872UL, 0x339f4bfeUL, 0x2ff459bdUL, 0x7df53c23UL, 0x13ab1c4cUL, 0x390d8894UL, 0x857f9c72UL, 0x5ddb76c9UL, 0x278b1dc1UL, 0x6963c9feUL, 0x2730551aUL, 0x8cf8418dUL, 0x86ba3225UL, 0xc050bd7eUL, 0x6d74ea27UL},
    {0x614a8c4fUL, 0x1194bce9UL, 0x745b1d8UL, 0x30d89e27UL, 0x51e26b5bUL, 0xaac23890UL, 0xd49bad2eUL, 0x7454fb3cUL, 0x7d5ecc07UL, 0x523355cUL, 0x51609650UL, 0x5e40e565UL, 0x6af5fdd8UL, 0x605cbf66UL, 0x21d108eUL, 0xfbbf23eUL, 0x93618383UL, 0x1a6f2f1bUL, 0x15794e1cUL, 0x29087b60UL, 0x84487c59UL, 0x1bec3544UL, 0x30934566UL, 0x1612053aUL, 0xabcca730UL, 0x8a9e39b0UL, 0xb8b5cae6UL, 0x8574b85fUL, 0xbd129d84UL, 0xcc9b26b8UL, 0x9e3de18cUL, 0x15858a2bUL, 0x3d997fb9UL, 0x67494425UL, 0x910a06fUL, 0x29eccaa6UL, 0x5bc6b0d7UL, 0xa0807fd1UL, 0x2b37f28bUL, 0x7aa63d75UL, 0xdab80a81UL, 0x3375bcf2UL, 0x77bd1801UL, 0x32562c80UL, 0xbef73efaUL, 0xd27ab024UL, 0x93877970UL, 0x57d38ccbUL},
    {0x4a5f1356UL, 0x16d13342UL, 0x5c801087UL, 0x53f2073aUL, 0x49f918c8UL, 0x39ab2826UL, 0xfc6f950eUL, 0x53ff290eUL, 0x47fad345UL, 0xaaa06f21UL, 0x30355663UL, 0xebf5e403UL, 0xe1b243c4UL, 0x5e127b1eUL, 0xc0d190fUL, 0xf52dd6a6UL, 0x231c8f4dUL, 0x27188667UL, 0x125a3057UL, 0x476a4955UL, 0x8954c0d2UL, 0xd922d5d7UL, 0x7ff9ae78UL, 0xde8428eeUL, 0x565c0b66UL, 0x725e0c11UL, 0xcf2d844aUL, 0x296821a4UL, 0x9514b491UL, 0xb8546b84UL, 0x7bb9cdddUL, 0x66743bb9UL, 0x531c57e7UL, 0x6664c18dUL, 0x372f4539UL, 0x136cc70bUL, 0xe7b7e6bfUL, 0x6f3682acUL, 0xc58b7cd0UL, 0x7015891fUL, 0xd0950ab7UL, 0x2ab68d2fUL, 0xdc1dbceeUL, 0x3a6c86d7UL, 0xfae5d50eUL, 0xa9018964UL, 0xa0b47c09UL, 0xb7f20e8fUL},
};

static unsigned short f0(long a0, unsigned long a1, unsigned short a2);

static unsigned short f0(long a0, unsigned long a1, unsigned short a2)
{
    signed char v0 = 0127;
    unsigned long v1 = (unsigned long)0x7fffffffUL;
    unsigned short v2 = (unsigned short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    p_u8 = &t_u8[((unsigned char)(*p_u8) << ((g_s8[0]) & 7)) & 3];
    for (i1 = 0; i1 < 4; i1++) {
        (*p_u8) = (unsigned char)((short)((v0) ? 0 : (g_s8[2])) >> (((v1) & 7) & 15));
        if (00 << 0) {
        } else {
            (*p_u32) = (unsigned long)((unsigned long)((unsigned long)0 >> ((t_s16[0 & 3]) & 31)) + (unsigned long)((g_s16[1]) & 7));
        }
    }
    return (unsigned short)(g_s8[2]);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (unsigned long)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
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

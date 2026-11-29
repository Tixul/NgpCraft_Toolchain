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
    {0x63f9UL, 0x141f4UL, 0xdd0fUL, 0xf701UL, 0xee09UL, 0xb2d8UL, 0x3553UL, 0xffff54b0UL, 0x15f9UL, 0x9062UL, 0x32c4UL, 0xad31UL, 0x1ccdcUL, 0x10642UL, 0x2e29UL, 0xd870UL, 0x1e64UL, 0x7c40UL, 0xe101UL, 0x9f1fUL, 0xc8bbUL, 0xdead438fUL, 0xdead5e97UL, 0x1334aUL},
    {0x7eebUL, 0x92deUL, 0x1e48bUL, 0xb50UL, 0xc0a9UL, 0xa7d3UL, 0x6b4aUL, 0x6d0UL, 0x8000dc77UL, 0xbdb4UL, 0x80007cbbUL, 0x11f15UL, 0xa0dbUL, 0x707aUL, 0xb8ffUL, 0xd037UL, 0xc867UL, 0xdead0117UL, 0x7fff3baaUL, 0x97fUL, 0x7fff6a69UL, 0x1dfeUL, 0xfe43UL, 0x424aUL},
    {0x4edfUL, 0x5617UL, 0x7fff4ca5UL, 0x9c4eUL, 0x9813UL, 0x6dd8UL, 0xfffff6ebUL, 0xf18aUL, 0xfcfcUL, 0x72faUL, 0x5be9UL, 0x37e1UL, 0xdeadf650UL, 0xffff3688UL, 0xce2eUL, 0x24b8UL, 0x697aUL, 0x1df4UL, 0x67d9UL, 0xa310UL, 0xd96dUL, 0x36d4UL, 0xb426UL, 0x3854UL},
    {0x12766UL, 0xe88fUL, 0xcdf1UL, 0xe777UL, 0xdf27UL, 0xe077UL, 0x8000c636UL, 0x18e9eUL, 0xdead7c21UL, 0x8000f78aUL, 0x2dc4UL, 0x80006152UL, 0x7fff834eUL, 0x1035cUL, 0x5998UL, 0xdead6b50UL, 0xffffdfbfUL, 0x3dd7UL, 0x8000d77aUL, 0x5bdcUL, 0x4c3cUL, 0x8000d232UL, 0x19137UL, 0x8fd0UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x788fce31UL, 0x49596910UL, 0xea6d2a26UL, 0x6c6f7637UL, 0xee40ab22UL, 0x9181684aUL, 0xa557137fUL, 0x2df801a5UL, 0x17ff29e6UL, 0x129d7823UL, 0xc59e2a26UL, 0xd21f9ce6UL, 0xb052f2e9UL, 0x8def598dUL, 0xa01cceedUL, 0x1c617e5aUL, 0x72df3a9UL, 0xb74bd087UL, 0xc129488eUL, 0x1a68c3aeUL, 0x2ad6d2c9UL, 0x2d869524UL, 0x3e568b0bUL, 0x31a6d02fUL, 0xfd60b9eUL, 0xe348bcebUL, 0xaa273ab9UL, 0xfc76cef0UL, 0xde0ce7a7UL, 0xd0ff4eb5UL, 0xcab2b346UL, 0x32b81836UL, 0x118bd08eUL, 0x6cd52949UL, 0x488e27b9UL, 0x4c6e3908UL, 0x3f482978UL, 0xf4055b4dUL, 0x243ef93aUL, 0x87080853UL, 0x6621b4b9UL, 0xe80c9ec7UL, 0x370cf9d2UL, 0xa1e8b492UL, 0xea037230UL, 0xad3d88ddUL, 0x1852e2a5UL, 0xbc44dc7dUL},
    {0xe02e9c1bUL, 0x98fffcd8UL, 0x2003adb4UL, 0x150ab765UL, 0xa89f3083UL, 0x8f1fed2dUL, 0x307c5ddfUL, 0x652a5ad8UL, 0x9486246aUL, 0xfe6d0b91UL, 0xc39f64a9UL, 0x7de58e88UL, 0xb1555cfdUL, 0x5f3ab071UL, 0x4054f8acUL, 0xae2b63e2UL, 0x2946d80cUL, 0xac13c3ccUL, 0x48da67d4UL, 0x4a1ea8fUL, 0x71e0a100UL, 0xe9ecffccUL, 0xbe71b6efUL, 0xa466c79cUL, 0x31aa2aadUL, 0x41ea4809UL, 0x3903cb4aUL, 0x5c184fa5UL, 0x5a1a64efUL, 0x22a9cd2fUL, 0xd046deabUL, 0x75d9c067UL, 0x75570ddfUL, 0xf42a661eUL, 0xdf232caaUL, 0x69639e98UL, 0x6a77ffa8UL, 0xe74de633UL, 0x6628595cUL, 0xbf2c3f93UL, 0x6ca80963UL, 0xf6f42b78UL, 0xdb06cda5UL, 0x70a45168UL, 0xc5dd7119UL, 0x75662bd9UL, 0x19dfa6adUL, 0xdeaa674eUL},
    {0xef1f609cUL, 0xcb23dfbeUL, 0xcd8cf92cUL, 0x372537f5UL, 0x752797b0UL, 0x76d8c3d5UL, 0x9d8f703bUL, 0x7da18f15UL, 0x42ff6f85UL, 0x931384UL, 0xdd84631UL, 0xd2fb609aUL, 0xd621968aUL, 0x74adbb1eUL, 0x6c97d336UL, 0x404f7f60UL, 0x12178c60UL, 0xacb54501UL, 0x5d276f51UL, 0xea51af11UL, 0x3fed0f04UL, 0xc0f27835UL, 0x103a8e5bUL, 0xcb738f9dUL, 0x66e0567dUL, 0x3cd70c21UL, 0x446835dfUL, 0x7a70887bUL, 0x11e5ecfdUL, 0x25040f55UL, 0x319662f3UL, 0x51ba2203UL, 0x1f09f91UL, 0xc632360dUL, 0x668e3a60UL, 0x552c99efUL, 0x25e0e98dUL, 0xa4ec94f0UL, 0x5beae497UL, 0xce6367c2UL, 0x29d1a04aUL, 0x9de86fd9UL, 0xd0966a8dUL, 0x37d2d69UL, 0xe9109315UL, 0x42291459UL, 0x6a9f116eUL, 0x7125667bUL},
    {0x7c9a8149UL, 0x10c0d8dcUL, 0x2b783a2bUL, 0xe06375ccUL, 0xe036f460UL, 0x5168d67cUL, 0x5e257c0fUL, 0xbbe5372UL, 0x2d931a10UL, 0x69ecc1acUL, 0xafd97ca6UL, 0x7b6ac3c7UL, 0x1d6e7c8aUL, 0x7cf6bbc7UL, 0x6de43606UL, 0xa82b270eUL, 0x891eac0eUL, 0x7754e804UL, 0xb779af0aUL, 0xc1a930feUL, 0xd85dc020UL, 0x3d21c125UL, 0xf41febbdUL, 0x15d39c4bUL, 0x48811fb3UL, 0xbad58e27UL, 0xa08fa05fUL, 0x3edd6e25UL, 0x58e4dab3UL, 0x861bca0fUL, 0xbd3d56feUL, 0xb23d37c4UL, 0x91edd77eUL, 0x398b3241UL, 0xbe2836d4UL, 0x38e66fe3UL, 0xee35e304UL, 0xa7d0f937UL, 0x6ae204f0UL, 0xb5281834UL, 0x9c9ae526UL, 0x29401e4UL, 0x98758e5dUL, 0x9e3eae42UL, 0x91838a02UL, 0x8ddecd3aUL, 0x8f829716UL, 0x15311544UL},
};

static unsigned char f5(short a0, short a1, signed char a2);

static unsigned char f5(short a0, short a1, signed char a2)
{
    unsigned long v0 = (unsigned long)0x80000000UL;
    long v2 = 07;
    unsigned char i1, i2, i3, i4;
    return (unsigned char)((short)((short)(v2) != 00) < (signed char)(255));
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
        fz_res[j * 8 + 5] = (unsigned long)f5((short)fz_in[j][15], (short)fz_in[j][16], (signed char)fz_in[j][17]);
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

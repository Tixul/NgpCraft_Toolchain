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
    {0x1be1UL, 0xffff7487UL, 0x1c752UL, 0x5dfbUL, 0x9ad9UL, 0xd67UL, 0x4a4bUL, 0xffff12fdUL, 0x3d26UL, 0xa74eUL, 0x621dUL, 0x8036UL, 0x66c8UL, 0x15109UL, 0x69d7UL, 0x16d2UL, 0x4026UL, 0x2fd9UL, 0xf3a6UL, 0x7efcUL, 0xdead38b3UL, 0x5647UL, 0x91a2UL, 0x1fedaUL},
    {0x7d0bUL, 0x6f69UL, 0xfb51UL, 0xfef8UL, 0x1a50dUL, 0xff1fUL, 0x87UL, 0x8000c46eUL, 0xf0eaUL, 0x197dUL, 0x457bUL, 0x1d8dUL, 0x1d689UL, 0x800013b4UL, 0x1e996UL, 0xff2bUL, 0xbe74UL, 0x8598UL, 0x8000a6bbUL, 0xdeadf908UL, 0xd363UL, 0xb690UL, 0x1401cUL, 0x8fe3UL},
    {0xf853UL, 0x7063UL, 0x3318UL, 0xdead9fb5UL, 0xb5f4UL, 0x3ed1UL, 0x860bUL, 0x323cUL, 0xa407UL, 0x1ff31UL, 0x675aUL, 0xfffff18eUL, 0xa9b9UL, 0xf43UL, 0x305eUL, 0xab5eUL, 0x190d4UL, 0x18967UL, 0x4d4bUL, 0xc969UL, 0xb76cUL, 0x5629UL, 0x1bf64UL, 0xef0cUL},
    {0xabb8UL, 0xdeadaa8aUL, 0xce6dUL, 0x3dbaUL, 0x7fffaf22UL, 0x4124UL, 0x56fbUL, 0x27e9UL, 0xdeadab54UL, 0x7fff31d5UL, 0xffffe0c2UL, 0x5c0eUL, 0x733eUL, 0x7fff5da2UL, 0x53f6UL, 0x80007cf6UL, 0xa949UL, 0x877eUL, 0xcf86UL, 0x10ea2UL, 0x36a8UL, 0xb80fUL, 0x6082UL, 0x9f83UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xbf668ed9UL, 0xe0ee5309UL, 0x2d36147eUL, 0x93c74280UL, 0x9f082180UL, 0xd9704e3cUL, 0x79f0ccebUL, 0xa661b74UL, 0xe320797aUL, 0x1bcab3f0UL, 0x533c5fb6UL, 0x93207db9UL, 0xcef314aeUL, 0x501c1178UL, 0xbfa9b55dUL, 0x9cffd7caUL, 0x16f5aa06UL, 0xd07b3734UL, 0x82e5848dUL, 0x66fc666dUL, 0x6a1454e8UL, 0x5c80de70UL, 0x87cc0001UL, 0xe11acf5cUL, 0xdf82cb89UL, 0x126d1874UL, 0x8c75ef95UL, 0xa7976449UL, 0x1ff4b706UL, 0x9361d0ccUL, 0x5c9997b3UL, 0x9bcde862UL, 0x1684f7e7UL, 0x19e1259eUL, 0x4fb33208UL, 0x137911d9UL, 0xad13fcd2UL, 0xccf2561UL, 0xf346172aUL, 0xa185f9c4UL, 0x49373647UL, 0x421c0ae1UL, 0x4390bbc2UL, 0x9384231dUL, 0x3eb7cbdeUL, 0x78ee1c3cUL, 0xce460c88UL, 0x2a160e6aUL},
    {0xe815f0b7UL, 0x3e22571eUL, 0x980c3017UL, 0xa4a5244aUL, 0x3f477472UL, 0x2528567fUL, 0xf949f973UL, 0x265d2470UL, 0xf1f514c6UL, 0x88cdac05UL, 0xeea75859UL, 0x3570e340UL, 0x75529043UL, 0x2e1beb19UL, 0x4383fbe7UL, 0x2deca8e9UL, 0xc51a3f8eUL, 0xf25fe393UL, 0xa5721d08UL, 0x176324aaUL, 0xb85d900cUL, 0xb07981f1UL, 0x7f2d88fUL, 0x36323d76UL, 0x43eff98UL, 0xc3b723b8UL, 0xb510eac3UL, 0x4b716db7UL, 0x5563cdeUL, 0x755a5da4UL, 0x78664677UL, 0x7d196721UL, 0x196d6ceeUL, 0x1c108a4eUL, 0x202ca8dbUL, 0xc559b410UL, 0x65620ab3UL, 0x9a835dUL, 0xb504590eUL, 0x2889cb4dUL, 0x11788e88UL, 0x71d98f99UL, 0x65537affUL, 0x3ecf83a4UL, 0x3ef5388dUL, 0xe0eaa0dUL, 0x2e29827fUL, 0xe8ac3f71UL},
    {0x149aaadfUL, 0xad527159UL, 0x758ae724UL, 0xbae97c51UL, 0xafdca01eUL, 0xe90c5ce8UL, 0xe186960dUL, 0xe24145c3UL, 0x2c4edea5UL, 0xd4cbc375UL, 0x518d1a43UL, 0x38fe4c6bUL, 0x71eecce5UL, 0x7bb33d2aUL, 0x82a4ed8dUL, 0xc4198c8eUL, 0xf38786a3UL, 0x5e96ae90UL, 0xf98cf07cUL, 0x26e4827bUL, 0x592c5673UL, 0x29608b10UL, 0xc2092aa3UL, 0x3c88eec4UL, 0x89726440UL, 0x2941dfeaUL, 0x90e35897UL, 0xdd82ac52UL, 0x97b656d6UL, 0x4837651dUL, 0x7646fa99UL, 0x6dddef2bUL, 0x1ca14ffbUL, 0x272aa863UL, 0x2583ea70UL, 0x4940705fUL, 0x455f6205UL, 0x8845797UL, 0xf80c6d6aUL, 0x1c53d2dbUL, 0xa1b8e2UL, 0x64d527feUL, 0x96f1127fUL, 0xbcc15856UL, 0x9f44e3aUL, 0xfdc26dc8UL, 0x61cd1f25UL, 0x6688bf0fUL},
    {0x3181424eUL, 0x9f6ddc6fUL, 0xd97d400aUL, 0x8db68edcUL, 0x3844a8baUL, 0xf6f5544bUL, 0xc2f9f763UL, 0x1bb84dadUL, 0xabc4f0deUL, 0x840da0aUL, 0xc0de5880UL, 0xf7df7edUL, 0xf3ef0708UL, 0x1fb4ebe0UL, 0xd36708adUL, 0x1bfa6bd6UL, 0xb7b88cbbUL, 0x66d2acf1UL, 0xc9dd2250UL, 0x2e5c0584UL, 0x4ff78b62UL, 0x2ea4218bUL, 0x525d7574UL, 0x649634deUL, 0x65fd782aUL, 0x425ada01UL, 0x849fb1b4UL, 0x223db8e9UL, 0xc5c191abUL, 0x7fee7f83UL, 0x4f528077UL, 0xf167753bUL, 0x3b031394UL, 0xe175fb9aUL, 0xefd1a783UL, 0x31df07b4UL, 0xdc004c67UL, 0xdc336aa8UL, 0xf8ebe46eUL, 0xca074d5aUL, 0x11f38917UL, 0xec538d4eUL, 0x44c0c69aUL, 0xa524c846UL, 0x122aba4fUL, 0xfe411847UL, 0xf365695dUL, 0xd2311a0dUL},
};

static unsigned char f0(unsigned char a0, unsigned long a1, signed char a2);
static unsigned char f1(unsigned char a0, unsigned long a1, unsigned char a2);
static unsigned long f2(unsigned short a0, short a1, unsigned short a2);
static unsigned long f3(signed char a0, signed char a1, unsigned long a2);

static unsigned char f0(unsigned char a0, unsigned long a1, signed char a2)
{
    unsigned char i1, i2, i3, i4;
    if ((long)(a1) < (unsigned short)(1)) {
        g_u8[1] = (unsigned char)((unsigned short)(a2) >> 0);
    } else {
    }
    return (unsigned char)(0);
}

static unsigned char f1(unsigned char a0, unsigned long a1, unsigned char a2)
{
    unsigned char i1, i2, i3, i4;
    return (unsigned char)(f0((00 + (unsigned long)0), 0, a1));
}

static unsigned long f2(unsigned short a0, short a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)0x7fffffffUL;
    unsigned long v1 = 02;
    long v2 = 0256;
    unsigned long v3 = (unsigned long)0x10000UL;
    unsigned char i1, i2, i3, i4;
    v3 = (unsigned long)(f1(1, a0, g_s8[2]));
    if (f0(0, ((signed char)(g_u8[1])), 0)) {
        for (i2 = 0; i2 < 3; i2++) {
            t_s16[(f0(v3, 0, t_s8[((unsigned long)(v1) >> 0) & 3])) & 3] = (short)0;
        }
        g_u32[2] |= (unsigned long)((unsigned char)0 * (unsigned char)(v2));
    } else {
    }
    if (g_s8[0]) {
    } else {
    }
    return 00;
}

static unsigned long f3(signed char a0, signed char a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)0x12345UL;
    unsigned char i1, i2, i3, i4;
    if (0 & 31) {
    } else {
    }
    g_s8[3] = (signed char)((f2(g_s8[1], 1, g_u16[3])) & 15);
    return (unsigned long)0;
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (unsigned long)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned char)fz_in[j][3], (unsigned long)fz_in[j][4], (unsigned char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (short)fz_in[j][7], (unsigned short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (signed char)fz_in[j][10], (unsigned long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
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

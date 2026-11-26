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
    {0x432UL, 0x7533UL, 0xd59UL, 0x1a06UL, 0xdead00baUL, 0x1b280UL, 0x6d32UL, 0x1682fUL, 0x6a8eUL, 0x80008ccdUL, 0xd770UL, 0xda08UL, 0xdead5003UL, 0x1a0adUL, 0xf469UL, 0x8afeUL, 0x1aed4UL, 0xdfecUL, 0x7fffbe54UL, 0xb753UL, 0x9d9aUL, 0xecb1UL, 0x4081UL, 0x1524UL},
    {0xffff5e0aUL, 0xe2c1UL, 0x6fd5UL, 0xfef9UL, 0x21c4UL, 0x7fff8190UL, 0x8000c75cUL, 0x23daUL, 0x9368UL, 0x2312UL, 0x30c2UL, 0xe54bUL, 0x9b84UL, 0x61a6UL, 0x1ae59UL, 0x4d64UL, 0x8000a945UL, 0xfffff30eUL, 0x370cUL, 0x7b9bUL, 0x16043UL, 0x89abUL, 0xc1b1UL, 0xdead9de4UL},
    {0xfffff584UL, 0x950cUL, 0xfd0cUL, 0x5d56UL, 0xcf50UL, 0x1c6c3UL, 0x1916fUL, 0x66c3UL, 0x9e92UL, 0x68a8UL, 0xdeaddd5cUL, 0xccbfUL, 0xf8ddUL, 0xa23fUL, 0xe615UL, 0xffff7ae5UL, 0x2ea9UL, 0xed2bUL, 0x10787UL, 0x8858UL, 0xf314UL, 0x3360UL, 0x8779UL, 0x5f06UL},
    {0x15093UL, 0xa220UL, 0x8e6dUL, 0xa66bUL, 0xffff1377UL, 0x4485UL, 0xb22cUL, 0x15bbUL, 0x78eUL, 0xa544UL, 0xac80UL, 0x52fbUL, 0xe929UL, 0xbd85UL, 0x6e25UL, 0x10977UL, 0x1cf3UL, 0x904bUL, 0xc1d6UL, 0xab1dUL, 0x9c34UL, 0x1820fUL, 0x18194UL, 0x22bfUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xa0153977UL, 0xa226398dUL, 0xb5940f60UL, 0x18f6088cUL, 0xd4eb3aefUL, 0xb6666352UL, 0x4faed0f4UL, 0x2811df11UL, 0xade1f051UL, 0xef9629bcUL, 0xa40de93cUL, 0x6ce68edcUL, 0x1f96b8d0UL, 0x4bc18d00UL, 0xad2a9f5bUL, 0x721f2f6bUL, 0x802c1303UL, 0x5efec368UL, 0xb05a8cd1UL, 0x938e36c4UL, 0x1e3b605UL, 0x70838cebUL, 0xc0d34901UL, 0x2d940ea2UL, 0xd4c3257aUL, 0xd84312b9UL, 0xced55d42UL, 0xb810220eUL, 0xfe84dea5UL, 0xcc7347a0UL, 0x1c374b57UL, 0xcd544096UL, 0xe2fa6b77UL, 0xadbebbfcUL, 0x8be8585dUL, 0x71b1960UL, 0xb8d5edbeUL, 0xd530341eUL, 0x266dfc12UL, 0x770d7efUL, 0xf94b56b8UL, 0x650fb819UL, 0x93a7142dUL, 0xbada9651UL, 0xdd30963aUL, 0xbdee3ee5UL, 0x8ffdb31aUL, 0x51f3cac0UL},
    {0x65350e14UL, 0xc3e7e228UL, 0x16a33d3cUL, 0x2e5ac310UL, 0x49a86a41UL, 0x88172eeaUL, 0xb4681884UL, 0x8b71ffc1UL, 0xf3bf8ffbUL, 0xe9db4a4cUL, 0x30876f6bUL, 0xe85d82d5UL, 0xf67f297eUL, 0xad575840UL, 0x1836f08fUL, 0xa0e1fa06UL, 0x677e6e25UL, 0xb2a8b857UL, 0xabd42ac5UL, 0xbd599ba6UL, 0x19b5d50eUL, 0xf88d40ecUL, 0x320e0ea6UL, 0xcc0ed7b6UL, 0x5681e737UL, 0x10f596f3UL, 0x868feffcUL, 0xe2f0b770UL, 0x96515873UL, 0xc7d1f646UL, 0xc8aa3359UL, 0x8a8a3efeUL, 0xc98a4da8UL, 0x2e02353cUL, 0xb9f76494UL, 0xaa421169UL, 0xb02d7771UL, 0xf63fee44UL, 0x6daf7a5cUL, 0xd348c695UL, 0x975fa3c9UL, 0x65464266UL, 0x157f2868UL, 0xafdbdf91UL, 0xe92bf1a2UL, 0xb98fc0ecUL, 0xb7fbd1a7UL, 0xf297b298UL},
    {0x81279d37UL, 0xa59d5f54UL, 0x4d5deecUL, 0xb46b8781UL, 0x2b9de146UL, 0x64b13366UL, 0x58cb2fd7UL, 0xf8f6afc9UL, 0x9ea89726UL, 0xbcde3283UL, 0x2183cb63UL, 0x1cfd36ffUL, 0x2359fdc0UL, 0xcf367abUL, 0x64df6161UL, 0xd258f940UL, 0xf244d783UL, 0xedb8990UL, 0x49e4bb9bUL, 0x33eaa3b5UL, 0x14923059UL, 0x470abdccUL, 0x3a685ed6UL, 0x219fe5cfUL, 0x3aec413bUL, 0x5b189a83UL, 0x6931b795UL, 0x90643e79UL, 0x9c0f212eUL, 0x34967918UL, 0x687c7baeUL, 0x6a45126cUL, 0x4d36a1baUL, 0x82df664eUL, 0x2428f64bUL, 0xd6b342f5UL, 0x33137ae6UL, 0x68ac5560UL, 0x49ab30a0UL, 0xaae37926UL, 0x61a06aeeUL, 0x1da22d07UL, 0xdfabdeaUL, 0x1e5800faUL, 0x8518dc77UL, 0xfbc732bfUL, 0x812a27e0UL, 0x939e1b7aUL},
    {0x1dae8bc6UL, 0x8ebd6257UL, 0x4a1d0e24UL, 0x3279a0afUL, 0x87c50345UL, 0x8e11c381UL, 0x89d2c33aUL, 0xe1907effUL, 0x8af48d4cUL, 0xf3bbd8d0UL, 0xcc6d8022UL, 0x7349a0dcUL, 0x8838312fUL, 0xb156fd53UL, 0x60b5d3c2UL, 0xabbafdf3UL, 0x1d880793UL, 0x154746c6UL, 0x971e5067UL, 0x9f5ba152UL, 0x753002c1UL, 0x9e65bee8UL, 0x37e57167UL, 0x5f5e2729UL, 0xe5ed4945UL, 0xa88cc8f9UL, 0x582d9015UL, 0x7c693a98UL, 0x2d13e65dUL, 0x5d74f744UL, 0xe23f6fd6UL, 0xdc9949ffUL, 0x9fe7e9aUL, 0xa8a402f1UL, 0x23fd510UL, 0xcfbbc72UL, 0x3693c71cUL, 0x661dbc12UL, 0x4601e9f0UL, 0x378d6815UL, 0xddfca9b7UL, 0xd4be6b81UL, 0xe355096aUL, 0x31c47ce5UL, 0xc5a7bf62UL, 0xd7684420UL, 0xeca55aa0UL, 0xf6449bb5UL},
};

static unsigned short f0(unsigned char a0, unsigned long a1, long a2);
static unsigned short f3(signed char a0, unsigned char a1, long a2);

static unsigned short f0(unsigned char a0, unsigned long a1, long a2)
{
    long v2 = (long)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    t_u8[(t_s8[0 & 3]) & 3] = 00;
    return 00;
}

static unsigned short f3(signed char a0, unsigned char a1, long a2)
{
    signed char v1 = 0256;
    unsigned char i1, i2, i3, i4;
    if (1, g_u16[0], g_s32[0]) {
        for (i2 = 0; i2 < 3; i2++) {
            (*p_u8) = (unsigned char)((unsigned long)((short)(g_s16[0]) <= (long)(0)) ^ (unsigned long)(*p_u8));
        }
        (void)f0(0, 0, 0x80000000UL);
    } else {
        if (~(unsigned long)(*p_u32)) {
        } else {
        }
    }
    return (unsigned short)(*p_u8);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (unsigned long)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned char)fz_in[j][10], (long)fz_in[j][11]);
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

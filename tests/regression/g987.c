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
    {0xc41fUL, 0x392dUL, 0x1ca43UL, 0x54dbUL, 0xdead4c37UL, 0x80007caaUL, 0x810UL, 0x8000d1a3UL, 0x12592UL, 0xe01eUL, 0x7dd2UL, 0x8602UL, 0xd2b7UL, 0x8515UL, 0xea1cUL, 0xefe2UL, 0xc7e0UL, 0x1603dUL, 0x627cUL, 0x1d045UL, 0x118c3UL, 0x8000425cUL, 0x1b0bdUL, 0xdead47d7UL},
    {0xba9bUL, 0x5218UL, 0x781fUL, 0xc7bbUL, 0xffff555eUL, 0x6d47UL, 0x40f3UL, 0xffffda6cUL, 0xd86UL, 0xdead43fcUL, 0x3b0bUL, 0x66ccUL, 0x8efbUL, 0x58c8UL, 0xdce9UL, 0x338fUL, 0x4222UL, 0x800052c0UL, 0x15ffdUL, 0x5060UL, 0xb348UL, 0xeac7UL, 0x7fffe8ecUL, 0x12ecUL},
    {0xffffb2c3UL, 0xde24UL, 0xdead017bUL, 0x7fff6787UL, 0xd421UL, 0xffffc271UL, 0x302fUL, 0x8000ef05UL, 0x6546UL, 0x7777UL, 0x1ea32UL, 0x1359fUL, 0xffffa216UL, 0x800090c0UL, 0x13135UL, 0xa133UL, 0xd55fUL, 0x80009857UL, 0xf128UL, 0x1cccfUL, 0xf9f8UL, 0xa48UL, 0xffffb70fUL, 0xcbf8UL},
    {0x7fff4565UL, 0x805cUL, 0x7d8bUL, 0x5f89UL, 0x16a3UL, 0x5100UL, 0xf5b3UL, 0x25e0UL, 0xe1e4UL, 0x1b5bcUL, 0xfffff65dUL, 0xd29UL, 0xa104UL, 0xa873UL, 0x80001c5dUL, 0x3584UL, 0xbf80UL, 0xffff0142UL, 0xb836UL, 0x1ad0UL, 0x5271UL, 0x8000a7b7UL, 0xa83aUL, 0x171b6UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xc4b99dbfUL, 0xc008d311UL, 0x68b915c2UL, 0x8258084dUL, 0xcf2fe25UL, 0xb84a6c6eUL, 0x5672f7e9UL, 0x590450fdUL, 0xc5f3941eUL, 0xcccdbb53UL, 0x2f301fcUL, 0xf4d38b86UL, 0xf3af653dUL, 0xd06facbcUL, 0x7aed68a9UL, 0x8e7e55c3UL, 0x717a718dUL, 0x936e49UL, 0xb020ae81UL, 0x175d5478UL, 0xd8309ae3UL, 0xd3c9bc71UL, 0xd8d74963UL, 0x8408db01UL, 0x6609159eUL, 0x43391dceUL, 0x692f78bUL, 0x62e0fd78UL, 0xd96c9fb6UL, 0x9f0927f1UL, 0x78c4f7e8UL, 0xcf7b4829UL, 0xf26ab854UL, 0x3ed15f07UL, 0xc55a8a1bUL, 0xe0aaf1ceUL, 0x63dd0d2dUL, 0xe20aa286UL, 0x54781d31UL, 0x4d3ab375UL, 0x8f63930UL, 0xdbd7ac01UL, 0x5038a95eUL, 0x898b7a84UL, 0x5539c03dUL, 0x2f690f8cUL, 0x2fc5fb1fUL, 0x313b7738UL},
    {0x82d97ca9UL, 0x4c833cd7UL, 0xe6b1328dUL, 0x6d18c74cUL, 0x7c80a8e8UL, 0x7cead4d0UL, 0x76728630UL, 0xb80c02bbUL, 0x8110c102UL, 0xd9266e31UL, 0xbba9bc57UL, 0x5382a261UL, 0xe5f52130UL, 0xbeecf460UL, 0xfeb84cdbUL, 0xf8e17feUL, 0x9b60da9cUL, 0xa29b098fUL, 0xf89dd1f7UL, 0x86a6d0c2UL, 0x6a5bd1abUL, 0x1d44089UL, 0x8c8451daUL, 0xb4c7bbb5UL, 0x7d8ebc07UL, 0x595bf065UL, 0xe2cc2151UL, 0x3370ad6cUL, 0x5c5d5a89UL, 0x3f440d3UL, 0x1f50d54cUL, 0xc698a2e5UL, 0xbbb8acdcUL, 0x33f940b4UL, 0x291dbeb2UL, 0x229509ceUL, 0xe6715b29UL, 0xb8cd2f3aUL, 0x61a29584UL, 0xd7ed4a9cUL, 0x75c482e2UL, 0x4caa0c3eUL, 0x7d2501bUL, 0xc3975bf9UL, 0x40772289UL, 0x2c6e277aUL, 0xedf45eccUL, 0xd8a4ed61UL},
    {0x59d7b159UL, 0x87796bb6UL, 0x23cb3acfUL, 0x26170c07UL, 0x58b50dc3UL, 0x46b0fdcaUL, 0x2e365213UL, 0x2f67a07fUL, 0xd0c55dbcUL, 0xb32f1abcUL, 0x12d356c8UL, 0x44d37abbUL, 0x6e35caceUL, 0x534e5c0fUL, 0xa995889dUL, 0xd8d502c2UL, 0x1d5aee4UL, 0x853873e0UL, 0xc50e8d2bUL, 0xf8d820c1UL, 0x8835c0feUL, 0xee828cbcUL, 0x8bec9c82UL, 0xe415dd5UL, 0x65c9316bUL, 0x4278cbb2UL, 0xb885a564UL, 0x53ae9100UL, 0x58247e30UL, 0x57cc5a9bUL, 0x79e288f1UL, 0x924235cbUL, 0xb0ff0a09UL, 0x1a3531d0UL, 0xe7ba1406UL, 0x3b0970f4UL, 0xc31c5ef2UL, 0x5fdaeed8UL, 0x5f79b62cUL, 0x1acb2cc5UL, 0xb67cc191UL, 0xd54cf197UL, 0x832faeaUL, 0x82fb66abUL, 0x6900e5b3UL, 0x1734fec8UL, 0x873626c9UL, 0xa6e5c0feUL},
    {0xb7cde3dfUL, 0x9e6933f7UL, 0xdd59ad9eUL, 0x4c5683e8UL, 0x587264f3UL, 0xad02900UL, 0xa88c02d2UL, 0x6aba767bUL, 0xc8208d35UL, 0x3963b0a0UL, 0x5f400a7fUL, 0xfcfb8a46UL, 0x531f301dUL, 0x73e653e8UL, 0xae993f1dUL, 0xcb7316d6UL, 0xf9213645UL, 0x57467a2bUL, 0x43f0fd66UL, 0xdfd99d24UL, 0xb2040280UL, 0xe4717d74UL, 0x8b139bc6UL, 0xa36a61f4UL, 0x857802d0UL, 0xe16e52eeUL, 0x59a4f5d6UL, 0x8827e96cUL, 0xba933767UL, 0x7bdb2ec4UL, 0x92542f74UL, 0x313492f3UL, 0xa7f88862UL, 0xd74b9b78UL, 0xb5a80824UL, 0x5fa6bfffUL, 0x52029fa1UL, 0x48532b4eUL, 0x412802adUL, 0x79babe5bUL, 0xb816e293UL, 0xa41fc50UL, 0xba2bfb02UL, 0xaf7e8845UL, 0x62488e75UL, 0xea7e59c8UL, 0xe7f4ca80UL, 0x7b85e078UL},
};

static unsigned short f2(long a0, unsigned short a1, long a2);
static signed char f3(signed char a0, unsigned char a1, unsigned char a2);
static unsigned char f4(signed char a0, unsigned long a1, short a2);

static unsigned short f2(long a0, unsigned short a1, long a2)
{
    unsigned short v0 = (unsigned short)0xffffffffUL;
    unsigned char v3 = (unsigned char)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static signed char f3(signed char a0, unsigned char a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)0x8000U;
    long v1 = (long)0x12345UL;
    unsigned long v2 = (unsigned long)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
    }
    for (i1 = 0; i1 < 5; i1++) {
        (*p_u8) = (unsigned char)((unsigned char)(g_s16[1]) > 00);
    }
    if (1) {
        for (i2 = 0; i2 < 2; i2++) {
            g_s16[1] = 00;
        }
    } else {
    }
    (*p_u32) = (unsigned long)(g_s8[3]);
    return (signed char)(*p_u32);
}

static unsigned char f4(signed char a0, unsigned long a1, short a2)
{
    unsigned char i1, i2, i3, i4;
    if (t_s8[(5) & 3]) {
        t_s32[0 & 3] = (long)((unsigned long)((unsigned long)(t_s32[(f3(0, t_u32[0 & 3], g_s8[2])) & 3]) | (unsigned long)(t_u8[(f2(t_u16[0 & 3], 0, g_s32[2])) & 3])) | (unsigned long)((short)(0xdeadbeefUL) > (short)(a2)));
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
        fz_res[j * 8 + 2] = (unsigned long)f2((long)fz_in[j][6], (unsigned short)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned char)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((signed char)fz_in[j][12], (unsigned long)fz_in[j][13], (short)fz_in[j][14]);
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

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
    {0xe75dUL, 0xce85UL, 0xf39cUL, 0xb99dUL, 0xe310UL, 0x18a0UL, 0x8b3aUL, 0xac7bUL, 0x8000cf09UL, 0xa36fUL, 0xac09UL, 0x80003e4eUL, 0xe014UL, 0x60ceUL, 0x670bUL, 0x6efaUL, 0xcfd7UL, 0xbdbbUL, 0x1b9fUL, 0xdeade385UL, 0x7fff0c89UL, 0x10e7cUL, 0x734eUL, 0xae3bUL},
    {0x12786UL, 0x4a97UL, 0x3ab6UL, 0x2b5eUL, 0x13dd5UL, 0xd1c4UL, 0x7fffec31UL, 0xdef1UL, 0x5443UL, 0xdeadb17eUL, 0x16e06UL, 0x2402UL, 0x619eUL, 0xe9c3UL, 0x3a24UL, 0xc923UL, 0x4609UL, 0x6b36UL, 0xffff895aUL, 0xdeadc7f6UL, 0xf854UL, 0xb429UL, 0x7d2UL, 0x2ff3UL},
    {0x87bcUL, 0xd635UL, 0xdee5UL, 0xd973UL, 0xc88dUL, 0xf415UL, 0x6bdaUL, 0xffff5347UL, 0x7fff9f53UL, 0x9e42UL, 0xbb21UL, 0xb929UL, 0xce70UL, 0x83f0UL, 0xffffc96cUL, 0x54UL, 0x8459UL, 0x5b47UL, 0x2742UL, 0x8aa8UL, 0x8000b50bUL, 0x16abUL, 0xdead8387UL, 0xa7a2UL},
    {0x8f6dUL, 0x809cUL, 0x6779UL, 0xffff52ccUL, 0x6ba2UL, 0x818fUL, 0x12d4UL, 0xa3f0UL, 0xa0d6UL, 0x367cUL, 0xffff3e38UL, 0x7fff8a7fUL, 0xf9e5UL, 0xffff5723UL, 0x328fUL, 0x16eb8UL, 0x87UL, 0x884UL, 0x6555UL, 0xdead4d9bUL, 0xe39eUL, 0x1861UL, 0xffff9858UL, 0x17181UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x9bc2ff58UL, 0x3284a168UL, 0xfae43bbUL, 0x51bd0263UL, 0xccc53fd9UL, 0xccad4072UL, 0xee010543UL, 0xedcfe9fUL, 0xd3da53c9UL, 0x456897c8UL, 0xdac51727UL, 0x2b01456UL, 0xb5b5f685UL, 0x4ecad669UL, 0xade6296bUL, 0x69176525UL, 0x2fcd072aUL, 0xdd72e56eUL, 0x4d81ccdbUL, 0x6c17b600UL, 0x834feeUL, 0x1a2acdf2UL, 0x43d26c17UL, 0x8ef4be56UL, 0x2bbf8cc6UL, 0x9c275abeUL, 0x30965a1eUL, 0x2c4cdc3dUL, 0x5f2cc6e6UL, 0xaffa578aUL, 0x43129cc6UL, 0x77492de3UL, 0x63f888eUL, 0x61aab485UL, 0x763b5f02UL, 0x742a2ad0UL, 0x2a4ddf2fUL, 0x5a332966UL, 0x402b13e0UL, 0x5d78894bUL, 0x7a2d4e4fUL, 0x45f82973UL, 0x500414c6UL, 0x906bd9d6UL, 0xc9f21a8cUL, 0x35cb8174UL, 0xae6aa6ddUL, 0x80505456UL},
    {0xe2f756d7UL, 0x9656754eUL, 0xa0bae33fUL, 0xcd18077cUL, 0x6b7aca4fUL, 0x8b3dfae2UL, 0x93314b7cUL, 0xbb481595UL, 0x4e4ba119UL, 0x9baf5417UL, 0x6212cc1dUL, 0x8594f12eUL, 0xa94be731UL, 0x39cc9d9UL, 0x83211dc5UL, 0x1ed4ad95UL, 0x31a82e58UL, 0x77a1d6eaUL, 0x83c4c40aUL, 0xddfc3fa2UL, 0xed198c3bUL, 0x34eaa129UL, 0xffbdd227UL, 0x9b10f135UL, 0x3fe57192UL, 0x518379f9UL, 0x15e7988cUL, 0xf75f2ab6UL, 0x6a291a3eUL, 0x78b61495UL, 0x586dc092UL, 0x2c6cdc89UL, 0x5f7cd8e7UL, 0xc0989d45UL, 0x3558cefeUL, 0x1c5c083aUL, 0xb73f788cUL, 0xcb438cedUL, 0x84b224c7UL, 0x8b356dfdUL, 0x7ead6a86UL, 0xd8140e2dUL, 0xa50e740eUL, 0x73325dfeUL, 0xabfe4e8cUL, 0x66b6d545UL, 0x569a3b51UL, 0xeedfe889UL},
    {0x9e748b5aUL, 0xc2ec7342UL, 0xfbe0c9daUL, 0x460f737fUL, 0x348c2319UL, 0x6b93d19cUL, 0xb110dabbUL, 0xaf62b33fUL, 0x6fb851efUL, 0x21abbd9dUL, 0xd78f1bf7UL, 0xce9ca25fUL, 0xfbe27571UL, 0x11009bd8UL, 0xdc38cd79UL, 0x311c8a2cUL, 0x70869c53UL, 0xcc91f6f6UL, 0xb363f351UL, 0x158d8d63UL, 0x7ae980b7UL, 0xba5d628eUL, 0x7b24b4a9UL, 0xd20ca206UL, 0xb86c98d7UL, 0xd7bb3742UL, 0xee11cf9aUL, 0x4d074a60UL, 0xd8a4db61UL, 0xa526cbdfUL, 0xa947cbb6UL, 0x46ea3b14UL, 0x16d0271cUL, 0x584599aUL, 0xe9262465UL, 0x87ffc285UL, 0xf8f2f15dUL, 0xcdeb2a33UL, 0xb9b294edUL, 0x1b65a6fcUL, 0x6b0bf20fUL, 0xf363b276UL, 0x4d030ba1UL, 0xb71b545aUL, 0x4427bb4fUL, 0x7efcfa7fUL, 0x6c1da38aUL, 0x771988d5UL},
    {0x5f623f7aUL, 0x85180dd7UL, 0xe5d702ddUL, 0x680a66b4UL, 0xfb6fa15bUL, 0xbf22a5c5UL, 0x41a057e2UL, 0xc4e3b2fdUL, 0x89422173UL, 0x422af284UL, 0xa2d3b134UL, 0xa031ab2dUL, 0x55f4a633UL, 0x1f506defUL, 0xef1edff4UL, 0x9517d77cUL, 0x4c5905a6UL, 0xad097331UL, 0x4d512d51UL, 0x41ac14baUL, 0xacdd0cbUL, 0xf63cf451UL, 0xb11ba017UL, 0xcaf2faf0UL, 0xe87205f7UL, 0x77c611a9UL, 0x9b80c6f9UL, 0x15af6646UL, 0xce816640UL, 0xf4747004UL, 0x40fd907UL, 0x7e397f8fUL, 0xb141765fUL, 0xd24593c5UL, 0x1fa2cc71UL, 0x41221046UL, 0x3027dde5UL, 0xa63d152dUL, 0x29b9d1UL, 0xebeac975UL, 0x382dd705UL, 0xf7eb2fcUL, 0x50fe853aUL, 0x7371c1e4UL, 0xec779ff8UL, 0x7eba40bUL, 0x6cf5327UL, 0xa4e5e3edUL},
};

static short f0(unsigned short a0, unsigned short a1, long a2);
static unsigned char f4(unsigned short a0, short a1, long a2);

static short f0(unsigned short a0, unsigned short a1, long a2)
{
    unsigned char i1, i2, i3, i4;
    t_s32[(01 & (unsigned short)(g_u8[2])) & 3] = 00;
    return 00;
}

static unsigned char f4(unsigned short a0, short a1, long a2)
{
    unsigned char v1 = (unsigned char)0x80000000UL;
    long v3 = (long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    t_s32[1 & 3] = (long)((unsigned long)(t_u32[0 & 3]) | (unsigned long)(00 ^ (unsigned long)(g_u32[1])));
    return (unsigned char)(f0(0xffffffffUL, g_u8[3], a0));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (unsigned short)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned short)fz_in[j][12], (short)fz_in[j][13], (long)fz_in[j][14]);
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

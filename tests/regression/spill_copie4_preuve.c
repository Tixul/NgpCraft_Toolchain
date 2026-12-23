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
    {0x98feUL, 0x83b6UL, 0x733eUL, 0x5054UL, 0x1444cUL, 0x6a5bUL, 0x3214UL, 0x838dUL, 0xbe5cUL, 0x7fff7c3eUL, 0x80001c0cUL, 0x996cUL, 0x80004a34UL, 0x7c0dUL, 0x1c4d3UL, 0xf9d3UL, 0x35daUL, 0x800cUL, 0x129deUL, 0x2fbUL, 0x7b51UL, 0xffff8187UL, 0x7fffd872UL, 0xb10eUL},
    {0x1532UL, 0x8000c195UL, 0xf54UL, 0xf6dcUL, 0xffff1384UL, 0x9566UL, 0xe00eUL, 0xdead3df8UL, 0xdead9babUL, 0xdead09afUL, 0xc703UL, 0x3f11UL, 0xb62fUL, 0xae3cUL, 0xdfefUL, 0xe38bUL, 0xe21dUL, 0x108a8UL, 0xdead749cUL, 0x9fd9UL, 0xaf0bUL, 0xe5f7UL, 0x86e8UL, 0x2ed5UL},
    {0xabfUL, 0xdead5828UL, 0xdeadbe01UL, 0x2205UL, 0xdeadff47UL, 0x8000505fUL, 0x94ffUL, 0x10cc4UL, 0x190fUL, 0x4056UL, 0x4762UL, 0x105UL, 0xddddUL, 0xfffff109UL, 0x9cd6UL, 0x136f6UL, 0xbd39UL, 0x2738UL, 0x4cbfUL, 0xb527UL, 0xdead10feUL, 0x2086UL, 0x23b3UL, 0x8000b07eUL},
    {0x7fff3454UL, 0x8000d9b5UL, 0xfde7UL, 0xaac4UL, 0x21cdUL, 0xde18UL, 0xc90aUL, 0xdeadfed7UL, 0xcb5UL, 0x81dUL, 0x4a0cUL, 0x3fa7UL, 0xd86eUL, 0x7fffeeabUL, 0x90d5UL, 0x764aUL, 0xd838UL, 0x4680UL, 0xfe0cUL, 0x5716UL, 0xdeadb025UL, 0x4cb5UL, 0x8270UL, 0xad1UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x64281a1cUL, 0xc07aca09UL, 0x8779a604UL, 0xa886d73aUL, 0xc37868d9UL, 0x2e0a16b8UL, 0x15c4f6b2UL, 0xf02d8831UL, 0xbdebb1f0UL, 0xac4cbadaUL, 0x77385ca5UL, 0x695f0a16UL, 0x7b51ee58UL, 0x3a3eb596UL, 0x45094f74UL, 0x65d285a7UL, 0xb4b52002UL, 0xbd05e962UL, 0x3e6a03d3UL, 0x51708052UL, 0x1b2cab1bUL, 0x728383deUL, 0x16ff8d8dUL, 0xb9f68c0aUL, 0x2b665fc2UL, 0xd8fcb1b5UL, 0xcb336736UL, 0x527b7dc3UL, 0x43f54099UL, 0xd26be552UL, 0x390fca6fUL, 0x75e299c5UL, 0x25e7a885UL, 0xe5b1f582UL, 0x4be17eaUL, 0x769bb60fUL, 0xc578c644UL, 0xff58cbc3UL, 0x7579ee55UL, 0x88d7b509UL, 0x5dd150e4UL, 0xbe3592beUL, 0x7623b441UL, 0x40a44b12UL, 0xf511a6daUL, 0xbfa9117bUL, 0xd59adc64UL, 0xa2b10e43UL},
    {0xb9f62dc2UL, 0x5a90f0d8UL, 0x972ab22aUL, 0xbcf6886eUL, 0xc4632d10UL, 0xb8aadbe4UL, 0x76fa38dbUL, 0xef5c2206UL, 0x113de0aaUL, 0x7402016bUL, 0x6b3741cfUL, 0xef4a634dUL, 0x9e613745UL, 0xb2e1d2b8UL, 0xcef7ef2eUL, 0xc748dcf7UL, 0x9d73f74eUL, 0x9a1739ceUL, 0x2e02c949UL, 0xa67e0eacUL, 0x8e3eac8cUL, 0x2266668cUL, 0x6afa44ccUL, 0x3f908b4UL, 0x8e5b1a8aUL, 0xfbddf129UL, 0x59b51f0cUL, 0x5edc5530UL, 0x665e96fdUL, 0xed0691d4UL, 0xefbf7e43UL, 0xf5e0b936UL, 0x3b58bf7aUL, 0x49cfc77bUL, 0x9e0100ecUL, 0x5035ab7eUL, 0xfea91456UL, 0xe0336ee7UL, 0xdd7c850bUL, 0x5e51d6ecUL, 0xb3f5375dUL, 0xf6e412ebUL, 0x502de442UL, 0xe8a6897cUL, 0xdd52d4cbUL, 0xc64cfa83UL, 0xa416af7cUL, 0x91ca3bebUL},
    {0xb804491aUL, 0xef02a52cUL, 0xe8d188afUL, 0x7e5ce94UL, 0x4814cb63UL, 0xdb3125a7UL, 0xc2024b2dUL, 0x28d549cfUL, 0xb7f1ce3cUL, 0xc3d38af7UL, 0xbc089fdeUL, 0xe180a41dUL, 0x464865ceUL, 0xa24b915UL, 0x699c927eUL, 0xccc6fd19UL, 0xa0227313UL, 0x5eb9c361UL, 0x4833b02bUL, 0xe0de4122UL, 0x128857ecUL, 0xa9d42f17UL, 0xe466bae4UL, 0x9c803c1eUL, 0x42866094UL, 0x593aa5d2UL, 0xd7f62871UL, 0xb269dc4cUL, 0x495ecb89UL, 0x8ae11d10UL, 0xc3481b3UL, 0x588c3ff0UL, 0x976b6e91UL, 0xcb5b9e25UL, 0xab8a53f6UL, 0x2a174f7bUL, 0x24fdbf2cUL, 0xe8b586d4UL, 0x16181b9fUL, 0x4559cab2UL, 0x767e8732UL, 0xff5e43aUL, 0xea1747d3UL, 0x34ee4bebUL, 0xd4be8d00UL, 0x82ef6d7dUL, 0x6974329dUL, 0x32772147UL},
    {0x6e21979fUL, 0x6d5a5f7eUL, 0x98261a60UL, 0x6ce6b94cUL, 0xc96ff1a9UL, 0x5348174cUL, 0x19de8e54UL, 0xa8fd8331UL, 0xc74519d5UL, 0x32299119UL, 0xe83af2a7UL, 0x2f6db60cUL, 0xeec3b13eUL, 0x46c15bd3UL, 0x9e16c9f7UL, 0xcc9404e6UL, 0x92644f74UL, 0x71e3fcc3UL, 0xfa5a7c86UL, 0xbc786071UL, 0x432c68b4UL, 0xa4ec3c24UL, 0x38a23415UL, 0xd674c981UL, 0x5747dd11UL, 0x6d0ac7b4UL, 0x528305d9UL, 0x74989ce4UL, 0x91a7d339UL, 0x3e04e708UL, 0xcc9e5bb5UL, 0x3996f7beUL, 0xd0ae78baUL, 0x80a3b1a6UL, 0x8d3bdb59UL, 0xd717ec0UL, 0x33daf9dfUL, 0x77c7fccUL, 0x6c775369UL, 0xc332c771UL, 0x669133dfUL, 0x3db97bd1UL, 0x73af3d0UL, 0x9faf8da4UL, 0x8e702971UL, 0xf0f8f2c0UL, 0x4e7e14d9UL, 0xf5e1f2e1UL},
};

static long f0(unsigned long a0, unsigned long a1, unsigned char a2);
static long f2(long a0, unsigned short a1, unsigned char a2);
static unsigned long f3(long a0, unsigned char a1, unsigned char a2);

static long f0(unsigned long a0, unsigned long a1, unsigned char a2)
{
    unsigned char i1, i2, i3, i4;
    return 01;
}

static long f2(long a0, unsigned short a1, unsigned char a2)
{
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned long f3(long a0, unsigned char a1, unsigned char a2)
{
    long v0 = (long)0x12345UL;
    unsigned long v1 = (unsigned long)0x80000000UL;
    signed char v2 = 00;
    unsigned char i1, i2, i3, i4;
    t_u32[0 & 3] = (unsigned long)((unsigned long)(f0(0, 0, ((v1) || (t_u16[((unsigned char)(t_u8[(g_u16[0]) & 3]) < 01) & 3])))) >> ((f2(0, v2, 0)) & 31));
    return (unsigned long)(t_u32[0 & 3]);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (unsigned long)fz_in[j][1], (unsigned char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((long)fz_in[j][6], (unsigned short)fz_in[j][7], (unsigned char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((long)fz_in[j][9], (unsigned char)fz_in[j][10], (unsigned char)fz_in[j][11]);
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

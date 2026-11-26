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
    {0xee98UL, 0x7fffd4d3UL, 0x3032UL, 0xdeadee67UL, 0x6b26UL, 0xd7e0UL, 0x17982UL, 0x6983UL, 0x6b5fUL, 0x442fUL, 0x9a6bUL, 0x511fUL, 0x9a4fUL, 0xd7e5UL, 0x4ee0UL, 0x193dUL, 0x138dbUL, 0x8000f444UL, 0x74e6UL, 0xffff9c21UL, 0xadf5UL, 0xd5b4UL, 0x15f14UL, 0x4736UL},
    {0xdead4450UL, 0xd51aUL, 0x16671UL, 0xc2e9UL, 0xde80UL, 0xdead55a5UL, 0x8000821fUL, 0x7fff41acUL, 0x17c94UL, 0xdbb9UL, 0xdead9ba6UL, 0x2d49UL, 0xcdfaUL, 0x98b2UL, 0x1566UL, 0x8002UL, 0xdeadba5aUL, 0xe4cdUL, 0x463UL, 0xfcbUL, 0x2dbdUL, 0xe3d3UL, 0xffa3UL, 0x45f9UL},
    {0x7fff956fUL, 0xffff9f6cUL, 0xf9d4UL, 0x261dUL, 0xd9a4UL, 0x8000a34aUL, 0x7dc8UL, 0xc83bUL, 0xfc9fUL, 0x99d7UL, 0x8c37UL, 0x8f93UL, 0x14398UL, 0x38acUL, 0xdeadab9fUL, 0x8f9eUL, 0x1313fUL, 0x1c9a7UL, 0x3714UL, 0x51bcUL, 0xffffcf3fUL, 0xe0aeUL, 0x8f1aUL, 0xc3dfUL},
    {0x998aUL, 0xb21eUL, 0xbbcdUL, 0xb4acUL, 0x4afbUL, 0x6019UL, 0x11cdUL, 0xf173UL, 0x21fbUL, 0xa782UL, 0x800082e3UL, 0xffffb636UL, 0x6aa5UL, 0xcc88UL, 0x2615UL, 0x3083UL, 0x80004e28UL, 0xb4c2UL, 0xcf1cUL, 0xc65fUL, 0xffff561bUL, 0xdf7bUL, 0x3364UL, 0xb78aUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x9efe18dbUL, 0x5b2c49d3UL, 0x3cfe30b0UL, 0x48636badUL, 0xb8fc4869UL, 0xbec63509UL, 0x4db2aa11UL, 0x57b8e113UL, 0xe2bc1b56UL, 0x9699a0f5UL, 0x394352dUL, 0x4031fa63UL, 0x6710f438UL, 0xc506d690UL, 0x73f2f91fUL, 0xe28aa9ceUL, 0xd53c2013UL, 0x85bca21aUL, 0xed725bc7UL, 0xc277793cUL, 0xf8d48c97UL, 0x67f419e6UL, 0x9e43f8b9UL, 0xe8fa536cUL, 0x23890071UL, 0xaf45bf77UL, 0x8f16a6d4UL, 0xbe2b1481UL, 0x6c094061UL, 0xcc79c1bdUL, 0xe0c594adUL, 0xdebba2daUL, 0xc1b88e88UL, 0xa30a4846UL, 0xdbf40a5cUL, 0xbaf33d03UL, 0xf30e2af4UL, 0xd708a5e5UL, 0xa1fee868UL, 0x316b2cd9UL, 0x294e1ce7UL, 0x15902556UL, 0x6f8343b4UL, 0x2962931aUL, 0x83181082UL, 0x7b074dc6UL, 0xd54ccb65UL, 0xabbe93f5UL},
    {0x5dd38ba1UL, 0x115179ddUL, 0xbc11555UL, 0x693292aUL, 0xd69ad821UL, 0xc1747194UL, 0x7aa3352UL, 0x20570e8aUL, 0xe0fd69bdUL, 0x2739f2d1UL, 0xeb8607UL, 0xba25e00cUL, 0xdf0dafeUL, 0x916eb7b5UL, 0xa15abdeaUL, 0xca379335UL, 0xb6640730UL, 0xc74b9e16UL, 0x91d1a6b8UL, 0x63bd679bUL, 0x9d253bc9UL, 0x88910a58UL, 0xe71a5d94UL, 0x8cb7ee0eUL, 0x8562fde6UL, 0x8a412ef1UL, 0x5183966fUL, 0xc9f0faebUL, 0x392e3c63UL, 0xe5ef0de5UL, 0x406e385dUL, 0x718bce6fUL, 0x1174aa78UL, 0x5cfeaf32UL, 0x68127f6dUL, 0x98d20ee9UL, 0x7540d788UL, 0x5453e837UL, 0x515024b9UL, 0x7ebc6a14UL, 0x42c8746UL, 0xc788c6f7UL, 0x8b1f42eaUL, 0x1623be3bUL, 0xf4fd9bb8UL, 0x30d962f6UL, 0x3ce2a74fUL, 0xfc592168UL},
    {0x2bc912a8UL, 0x3594f582UL, 0xb616326fUL, 0xf3a84dd4UL, 0x231cf0e9UL, 0xaa93a9b6UL, 0xff84aa06UL, 0x87554e10UL, 0x87cccd8dUL, 0x1bd94267UL, 0x73196eceUL, 0xdbb761e8UL, 0xae62f332UL, 0xfd460f7fUL, 0xd9dda3b1UL, 0x562f3b34UL, 0xa76725ffUL, 0x4b5ed6a9UL, 0x428f9346UL, 0xb25b389cUL, 0xf3fa813fUL, 0xffd74c99UL, 0x5425fcefUL, 0x56ce1cebUL, 0x92c26c64UL, 0x9c837f09UL, 0x4d95af9UL, 0x348b51eUL, 0x764f79d0UL, 0x50ab4b42UL, 0xdc725884UL, 0x7c87b66aUL, 0x4b70aad9UL, 0xb56de109UL, 0xf16beba0UL, 0x49975a60UL, 0x6c5645f7UL, 0xd4325e96UL, 0x30985ec3UL, 0xf526f83dUL, 0xb6155fa3UL, 0xcada2383UL, 0xe46fa1e5UL, 0x58bef848UL, 0x64ed268dUL, 0x91df5f99UL, 0xa36efccdUL, 0xdf140130UL},
    {0x6b0c10a5UL, 0x85b7f8caUL, 0x44c0f693UL, 0x829e014dUL, 0x4f84c52UL, 0x6a61e901UL, 0x823d6f75UL, 0xf425bebUL, 0x2a2ab174UL, 0x76f5fbc1UL, 0x27f0352cUL, 0x1024cc7dUL, 0x223a4ba1UL, 0x2adb4a6aUL, 0x2f991c6eUL, 0x80e0284eUL, 0x3c0f062dUL, 0x317c630UL, 0xe836915UL, 0x6cd472b1UL, 0x57d1927UL, 0x4789633eUL, 0xf534ea98UL, 0x816269aaUL, 0xf6067addUL, 0xe9f4b2b5UL, 0xfa6b5348UL, 0x4369acf5UL, 0x241f83a9UL, 0xcd323937UL, 0xca857586UL, 0x8a27a873UL, 0xec56bfb8UL, 0xb4772f7cUL, 0x7665ffc5UL, 0xc39bb698UL, 0xc6bae7fUL, 0x86848274UL, 0xe0260c81UL, 0x715cb6bfUL, 0x789e9df6UL, 0x92d907fdUL, 0xa1b35668UL, 0x85eddf9cUL, 0xd68936c3UL, 0x5d6ee479UL, 0xf60eccdcUL, 0xa3bd9eddUL},
};

static short f0(unsigned long a0, unsigned long a1, signed char a2);

static short f0(unsigned long a0, unsigned long a1, signed char a2)
{
    long v0 = (long)0x7fffffffUL;
    signed char v1 = 04660;
    short v2 = 04660;
    unsigned short v3 = 00;
    unsigned char i1, i2, i3, i4;
    if (((00 * (unsigned char)(v0)) & 15) & 31) {
        for (i2 = 0; i2 < 1; i2++) {
            t_u16[((unsigned char)(v0) * (unsigned char)(v2)) & 3] = (unsigned short)((unsigned long)0 >> (((unsigned char)(t_s32[0 & 3]) >= (short)(v3)) & 31));
        }
    }
    if (t_s32[(g_s32[1]) & 3]) {
        (*p_u8) = 00;
    } else {
    }
    if ((v0) & 7) {
    }
    t_u16[0 & 3] = (unsigned short)(v1);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (unsigned long)fz_in[j][1], (signed char)fz_in[j][2]);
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

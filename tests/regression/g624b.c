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
    {0x645cUL, 0x9a90UL, 0x1476fUL, 0xffffb977UL, 0x5a4aUL, 0x64fbUL, 0x41a9UL, 0x359aUL, 0x5d0fUL, 0xcd3aUL, 0x6305UL, 0x9d00UL, 0x120UL, 0x1c6aaUL, 0x6febUL, 0x16ed6UL, 0xc9d2UL, 0x7fffc033UL, 0xd8bdUL, 0x7b94UL, 0x496aUL, 0x3b42UL, 0xf9a4UL, 0x1c25UL},
    {0x4260UL, 0xa67UL, 0x19044UL, 0x10b20UL, 0x97cfUL, 0x4875UL, 0xd201UL, 0x5b22UL, 0xbe2aUL, 0x16f4UL, 0x982eUL, 0xcb94UL, 0x800067c7UL, 0xdb7eUL, 0x4041UL, 0xabbUL, 0x867bUL, 0xdead9cbcUL, 0xe954UL, 0x8000290bUL, 0x41ebUL, 0xdab4UL, 0x17206UL, 0x7f44UL},
    {0x9bc3UL, 0xf715UL, 0xcb7UL, 0xd828UL, 0x14a11UL, 0x7fffe4c8UL, 0xdd27UL, 0x7fffd649UL, 0xe6fbUL, 0xe555UL, 0xae15UL, 0xbe99UL, 0xbce8UL, 0x28c6UL, 0xc506UL, 0x813bUL, 0x3889UL, 0xffff1283UL, 0xf7e2UL, 0x1e97UL, 0xfbf7UL, 0x41dbUL, 0x27e5UL, 0xdead146fUL},
    {0x7fff523dUL, 0x6c69UL, 0xc817UL, 0xad6dUL, 0xb641UL, 0x532fUL, 0x16f4aUL, 0x7fff6f4eUL, 0x878UL, 0x10a47UL, 0xb42dUL, 0x70dfUL, 0x5d18UL, 0x8000d47aUL, 0x80008041UL, 0xd149UL, 0xd2c7UL, 0xdead8bd2UL, 0xb68UL, 0xa7caUL, 0x75dUL, 0x5710UL, 0x9dd4UL, 0x6d46UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xf58ae622UL, 0x25796545UL, 0x9c84f283UL, 0x69987077UL, 0xaf8eb84aUL, 0xb2324d81UL, 0x20ebf025UL, 0x25a72f7cUL, 0xb63960c3UL, 0xacbe0206UL, 0x163a8ea7UL, 0x3ded91e0UL, 0x1c7c733eUL, 0x6ed92fb1UL, 0xd1d797bdUL, 0xe152d66aUL, 0x488e7cfcUL, 0xc0e793fdUL, 0xf6272906UL, 0x140369a1UL, 0x218f2406UL, 0x2aebb53UL, 0xc09ff65cUL, 0x342131b8UL, 0xf526aa06UL, 0x50be8481UL, 0xc211cf95UL, 0xa0c1ab6UL, 0x421209f4UL, 0x249c0594UL, 0x4599b7d2UL, 0x1dcb5793UL, 0x8a7906fcUL, 0x3c92510eUL, 0x306544afUL, 0x35bfa556UL, 0xcc11bea1UL, 0x88a0c826UL, 0x68fd8f6eUL, 0x4173a5faUL, 0xe1fd1419UL, 0x6284671aUL, 0x4f5b3bdbUL, 0x73832b73UL, 0x37f381adUL, 0x4eced33fUL, 0xf673d168UL, 0x478672feUL},
    {0xa72e4587UL, 0xc102aab1UL, 0xc4ca0120UL, 0x684d14d2UL, 0xebf5bcd8UL, 0x2964b971UL, 0x38ce664fUL, 0x6bb64f2UL, 0x9cebbda5UL, 0xc71012a8UL, 0xb45650f6UL, 0xcafc10caUL, 0x36352fc9UL, 0xf07b78a3UL, 0x7d7a580bUL, 0x7c46b73aUL, 0x71e70072UL, 0x494657fUL, 0x9c353603UL, 0x386a0d59UL, 0x7acd6155UL, 0x23838af3UL, 0xa22d0a6UL, 0x1886ecc5UL, 0x69f50a25UL, 0x81bfc8bUL, 0xd612775cUL, 0x14fb4090UL, 0x7640e593UL, 0x31672d83UL, 0x7cc7a9daUL, 0xc35061a0UL, 0x594696deUL, 0x6f6ce409UL, 0x77c0c838UL, 0xb2b1e9afUL, 0xbdce2e52UL, 0xad41503bUL, 0x77bfcc12UL, 0xe9e833f8UL, 0x969c396bUL, 0x6dfe3bd7UL, 0x65ddcdafUL, 0xbde86651UL, 0xd4762b4UL, 0xefa78756UL, 0xf15d2844UL, 0x47e54b12UL},
    {0x6a3c5842UL, 0xae9d7846UL, 0x43bf2b8UL, 0x2ba99dd5UL, 0x912dc962UL, 0x37b0a1adUL, 0x67fb81a6UL, 0x74979bc2UL, 0x81d960b0UL, 0x4ce069b5UL, 0x824cf85dUL, 0xc55593b2UL, 0xdb4779cbUL, 0x92c60b5dUL, 0x359d2eb9UL, 0xa25b3c4eUL, 0x604ea727UL, 0x43d311c3UL, 0x1dbd2c98UL, 0xee5bafaaUL, 0xdde14fb1UL, 0x132e8abaUL, 0x3bb48366UL, 0x65aa1229UL, 0x6bd76ceaUL, 0x233486cdUL, 0x27d9fe8cUL, 0xd317f278UL, 0x741b0d8eUL, 0x493e8c40UL, 0x149ff212UL, 0xf6913389UL, 0x4e00a87cUL, 0xd6eb3b6UL, 0xff8dc5d8UL, 0x1c023002UL, 0xa8fef10dUL, 0x3886e4efUL, 0x6d4d3e27UL, 0xf75383ddUL, 0xb6782b84UL, 0xbb545c3bUL, 0xee2b0a69UL, 0x260f0b56UL, 0x64ba959dUL, 0x3c2080c3UL, 0x218338f7UL, 0xb5a537efUL},
    {0x632c7e39UL, 0xfc98d895UL, 0x8d36277dUL, 0x6eb155c4UL, 0x715877b6UL, 0x972bcb05UL, 0x5f3f8f02UL, 0x93cb2036UL, 0xcd787d0bUL, 0x113e2111UL, 0x47e6a81bUL, 0x7d3a0beeUL, 0xa434651bUL, 0xe44a4a7eUL, 0x18f4dc1fUL, 0x98001dceUL, 0x19a98a75UL, 0x85b59011UL, 0x4fd56d28UL, 0xc45e14c2UL, 0xd4f8f162UL, 0x553745b2UL, 0x974de711UL, 0xd7dbf3d9UL, 0xccaefb8fUL, 0x5a7b9f8eUL, 0xfe6dce22UL, 0x404af7dUL, 0x35486335UL, 0xb8094622UL, 0xc621ffd9UL, 0x1c0dca6dUL, 0x268f2132UL, 0x6eaf9b0dUL, 0xd286ea08UL, 0xd5caf2aUL, 0xf1e82f76UL, 0xb0be200fUL, 0xfef91fc9UL, 0x9845f212UL, 0xd04b42b8UL, 0xe14d5bb4UL, 0x1c66a05fUL, 0x1ac32852UL, 0xf1645c17UL, 0xb30a439bUL, 0xd61a6ec6UL, 0xf0126e13UL},
};

static long f1(signed char a0, signed char a1, short a2);
static signed char f3(signed char a0, unsigned long a1, unsigned char a2);
static short f4(unsigned long a0, signed char a1, signed char a2);

static long f1(signed char a0, signed char a1, short a2)
{
    unsigned char i1, i2, i3, i4;
    return 00;
}

static signed char f3(signed char a0, unsigned long a1, unsigned char a2)
{
    unsigned char v1 = (unsigned char)0x10000UL;
    unsigned char v2 = (unsigned char)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static short f4(unsigned long a0, signed char a1, signed char a2)
{
    unsigned char v0 = (unsigned char)0x7fffffffUL;
    unsigned char v2 = (unsigned char)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    t_s16[(v2) & 3] = (short)((unsigned long)((t_u16[0 & 3]) ? (g_u16[3]) : (f1(g_u16[0], 128, 3))) << (((unsigned long)0 >> ((f3(t_s16[0 & 3], a1, t_u8[0 & 3])) & 31)) & 31));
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
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (signed char)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned long)fz_in[j][10], (unsigned char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (signed char)fz_in[j][13], (signed char)fz_in[j][14]);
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

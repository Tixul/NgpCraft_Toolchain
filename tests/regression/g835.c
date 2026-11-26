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
    {0xf659UL, 0xbde2UL, 0x2e6bUL, 0x81dfUL, 0xffff9b95UL, 0xffffcfe5UL, 0x21bfUL, 0x112dUL, 0x500bUL, 0xf6e6UL, 0xffffccd1UL, 0xffff0042UL, 0xdead495bUL, 0x15979UL, 0xc5bcUL, 0x4ff7UL, 0x2398UL, 0x4eadUL, 0x80007b35UL, 0x1dd1UL, 0x62afUL, 0xeca6UL, 0x7c30UL, 0xd4c1UL},
    {0xed05UL, 0x6bb5UL, 0x2d30UL, 0x84d0UL, 0xad4fUL, 0xe8eeUL, 0x1b9bUL, 0xd441UL, 0xf905UL, 0x8e6eUL, 0x48aeUL, 0xffffb225UL, 0x6f31UL, 0x1cb9aUL, 0x1301UL, 0x7fff40f4UL, 0x7fff0248UL, 0xbeb6UL, 0xffff2449UL, 0xfe40UL, 0x2450UL, 0x6b44UL, 0xd4eaUL, 0xb1beUL},
    {0x6b1cUL, 0x7fff8970UL, 0xdead382eUL, 0xd77bUL, 0xcf34UL, 0xf509UL, 0x19474UL, 0x619fUL, 0x10606UL, 0x80007c45UL, 0x1d654UL, 0xd634UL, 0x3154UL, 0x3171UL, 0x1deaaUL, 0xbe24UL, 0x1cc0cUL, 0x16e7UL, 0x80002d1eUL, 0xe867UL, 0x536eUL, 0xf0aaUL, 0x3a5eUL, 0x7fffd3ebUL},
    {0xdead111eUL, 0xfeecUL, 0xd854UL, 0x8fdaUL, 0xc411UL, 0x42adUL, 0x3b0fUL, 0x36eaUL, 0xa339UL, 0x14956UL, 0xdef5UL, 0xffffe2f2UL, 0x6479UL, 0x7fff8931UL, 0x5da8UL, 0x2eb3UL, 0x80005e4dUL, 0x6d59UL, 0xdead224aUL, 0xffff9c68UL, 0xdf0UL, 0x80004955UL, 0x2056UL, 0x294bUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x37e7e00UL, 0x715db288UL, 0x26cf202bUL, 0x6410feb9UL, 0x9fe43330UL, 0x4b573282UL, 0xf27a66a6UL, 0x2e1cc120UL, 0x50b3eb05UL, 0x873c46c3UL, 0x9e545c20UL, 0xc8c9f35cUL, 0xe65b17efUL, 0xf75846d6UL, 0xb71b0fa2UL, 0x496188edUL, 0xafa82082UL, 0xf2ac3eefUL, 0xf5771196UL, 0xd579681cUL, 0xe529e528UL, 0x243f219dUL, 0x5aaf852bUL, 0x6b037a4UL, 0x1d84226eUL, 0xfac774e3UL, 0x45d0ec54UL, 0xfbe5960cUL, 0xe40f4210UL, 0xab45caddUL, 0x3cc2617bUL, 0x4541bb8bUL, 0x80a35c2eUL, 0xdd728fabUL, 0x8fae47d6UL, 0xc9e5717dUL, 0xaa589d03UL, 0x23a9df84UL, 0x3aa1acb6UL, 0xdc68d7a8UL, 0xc99bcc9fUL, 0x2297519cUL, 0xe55d9580UL, 0x329ebf0aUL, 0xc98f1f51UL, 0xc8816f7eUL, 0x571454UL, 0xe79b423dUL},
    {0x4fdc77faUL, 0xab409a6aUL, 0xa2dd37edUL, 0x5b10ba3dUL, 0x2ae478e8UL, 0xd87f1273UL, 0x73567f9cUL, 0x6ce049d2UL, 0x2d2bc953UL, 0x88b1dbb7UL, 0x4c8774c7UL, 0xac755652UL, 0x3288b413UL, 0x19f2968dUL, 0x2db9ea8bUL, 0x8341e4bdUL, 0x585a0093UL, 0x7795a28fUL, 0xf7a972fcUL, 0x20e22ebaUL, 0x6976e46dUL, 0xed9387ceUL, 0x95b443b2UL, 0x66532dc6UL, 0x22d2bb07UL, 0x5b4309c3UL, 0x636f36dcUL, 0xb9e3ef5eUL, 0x2d0d088cUL, 0x7cb2e543UL, 0x73bb105fUL, 0x3437e7c0UL, 0xfd3c5429UL, 0x61627f10UL, 0x4353832eUL, 0x839dc69fUL, 0x64010fc1UL, 0x41fb1f13UL, 0x58e71b77UL, 0x4a7b37dfUL, 0xf8880d14UL, 0xb286622eUL, 0x8dd9f0e1UL, 0x6e66765bUL, 0xff4d1211UL, 0xfcba94f9UL, 0x388661ebUL, 0x91ca36faUL},
    {0xb5e16057UL, 0x54ad8f31UL, 0xc34421d1UL, 0xec81bb1cUL, 0xa675381UL, 0xe818383eUL, 0xc249239UL, 0xbd6f077eUL, 0x94ff172aUL, 0x81b5a54eUL, 0x581b7e68UL, 0x7bc35fd4UL, 0x2926b741UL, 0x9685d1fcUL, 0x604e3d50UL, 0x8b356f47UL, 0x9bccaa5dUL, 0x8eaf7566UL, 0xbce84aedUL, 0x15dff2f4UL, 0xc0105883UL, 0x33c8aba4UL, 0xaf758388UL, 0x7b221195UL, 0x272a2e16UL, 0x502f9e03UL, 0xcae5e9caUL, 0xf203e349UL, 0xfc60f8e4UL, 0x591cf7a5UL, 0x5b786ec8UL, 0xe5cb881cUL, 0x2217ab61UL, 0x85dd43afUL, 0x303283b2UL, 0x4f31699cUL, 0x84d0c523UL, 0xe7aa9b4bUL, 0x3da89110UL, 0x6b495b3cUL, 0x9f80844UL, 0x84f5a39bUL, 0xfbd1f191UL, 0xdb6d7591UL, 0xb521e18dUL, 0x4bf7246cUL, 0x1d2f731bUL, 0x7d44a8efUL},
    {0xfbc99525UL, 0xed5d0d65UL, 0x73c71824UL, 0xfc365639UL, 0x4471f1a4UL, 0x945fd95eUL, 0x5d9b46a4UL, 0x663a481bUL, 0x79abacd2UL, 0xd393ded8UL, 0xe8f16d5eUL, 0xb856c61bUL, 0xf5c7a5e0UL, 0x88eebd8aUL, 0xb383bc4UL, 0x35ba689UL, 0x6a1480d2UL, 0x7f5a3a96UL, 0x8e8e4f5bUL, 0xa33bba14UL, 0x37113258UL, 0x5a8daa14UL, 0x197f2f97UL, 0xde6c4037UL, 0x2cdb1f11UL, 0x13d78bbfUL, 0x8f4f39d2UL, 0x840e6a91UL, 0x9273f83eUL, 0x991b7287UL, 0xff90bd07UL, 0xaf186e85UL, 0x7d43f9e7UL, 0xb4702f2fUL, 0xfd11ce21UL, 0xc8910675UL, 0x5b9f1da5UL, 0xc0d32f19UL, 0xe96cafeUL, 0xfd12e33bUL, 0xc79ed3e8UL, 0x42e239UL, 0x51dc5e44UL, 0x747e843eUL, 0x7cbe1355UL, 0xb914bcc4UL, 0x6641d12UL, 0x302aee2UL},
};

static signed char f4(short a0, signed char a1, unsigned char a2);

static signed char f4(short a0, signed char a1, unsigned char a2)
{
    short v0 = 0127;
    unsigned char v2 = 03;
    unsigned char v3 = 0127;
    unsigned char i1, i2, i3, i4;
    v2 &= (unsigned char)((unsigned char)(*p_u8) / 1);
    for (i1 = 0; i1 < 2; i1++) {
        t_s32[(00 + (unsigned long)(a1)) & 3] = (long)((unsigned long)(t_u32[(7) & 3]) << (((unsigned long)(g_u32[1]) & (unsigned long)(v3)) & 31));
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
        fz_res[j * 8 + 4] = (unsigned long)f4((short)fz_in[j][12], (signed char)fz_in[j][13], (unsigned char)fz_in[j][14]);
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

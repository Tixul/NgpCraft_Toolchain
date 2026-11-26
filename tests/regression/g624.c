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
    {0xa845UL, 0x685fUL, 0x800087abUL, 0xa1c6UL, 0x9b85UL, 0xd59dUL, 0xffffcb00UL, 0x8000726cUL, 0xe8a2UL, 0xc7c9UL, 0x303fUL, 0x58f6UL, 0xffff1a57UL, 0x2ce6UL, 0xab91UL, 0xbee0UL, 0x642bUL, 0x3220UL, 0xffff9a22UL, 0xf7baUL, 0xa385UL, 0x1b2ebUL, 0x7fff9674UL, 0x8149UL},
    {0x1f9UL, 0x1402fUL, 0x63d4UL, 0x5a62UL, 0xdead34b4UL, 0x7ffff5b3UL, 0xf83UL, 0x6e35UL, 0x5bUL, 0x80001775UL, 0x10b7dUL, 0xe2d0UL, 0xc5f4UL, 0x7fff7660UL, 0xaedUL, 0xf165UL, 0xdc46UL, 0xdead3277UL, 0x4dafUL, 0xffffd90cUL, 0x8972UL, 0x56adUL, 0x46dUL, 0x4cdUL},
    {0xeaabUL, 0x1cf4eUL, 0xfa6cUL, 0x80003c72UL, 0x7fffadd9UL, 0xbe1dUL, 0xcc08UL, 0x1ed18UL, 0xffff6b48UL, 0xffffda75UL, 0x1014UL, 0x240UL, 0xf822UL, 0x1d1eUL, 0xd416UL, 0x9c7UL, 0x49ccUL, 0xdeadfd8fUL, 0x4af5UL, 0x1d1eUL, 0xf225UL, 0xfefbUL, 0x7fff9354UL, 0xbacdUL},
    {0xffff9311UL, 0x8000e02eUL, 0x71ccUL, 0x1f1bdUL, 0x1dedUL, 0x8000326dUL, 0x7bffUL, 0x98b5UL, 0x179bUL, 0xffff03dcUL, 0x57abUL, 0x962UL, 0x62ceUL, 0x2232UL, 0x60e0UL, 0x80002f8fUL, 0x85b9UL, 0x71e1UL, 0xffff9359UL, 0x7ee1UL, 0x18d9dUL, 0x9accUL, 0x12ccUL, 0x45a1UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x3db2394bUL, 0xa7a321bfUL, 0xc21a683UL, 0xba8e04f8UL, 0xb47f7181UL, 0x89fa7865UL, 0xb0b91d1cUL, 0x19e1fee3UL, 0xe54442e5UL, 0x8bdabfadUL, 0xc62893ebUL, 0xe67038faUL, 0x45fa8142UL, 0x88a02955UL, 0xb8d2e890UL, 0x86411fa2UL, 0xb7e2b050UL, 0x69864d0bUL, 0xeb0b85ebUL, 0xd61ef70cUL, 0x16888204UL, 0x89d5e0e0UL, 0xc649b650UL, 0x4ffd3fa7UL, 0x23fe6761UL, 0xc138f1fcUL, 0xeda6a59cUL, 0x717a3692UL, 0x3f3a733bUL, 0x71ec6a40UL, 0xe6add201UL, 0x535fe5fcUL, 0x1ed6357UL, 0xb1db9d81UL, 0x65a03fabUL, 0x71f64db5UL, 0x9039f7b8UL, 0xdf0953e1UL, 0x6f923811UL, 0x280df21fUL, 0xe6d0ce7eUL, 0xadb6afc7UL, 0x8a8ffe71UL, 0x4957a10aUL, 0x9d7db3dfUL, 0x6e52c7cdUL, 0x8eed0aceUL, 0x71990d8bUL},
    {0x275ed848UL, 0x3de8a40fUL, 0xa109a60fUL, 0x32213298UL, 0x9a97fcUL, 0x2c4d88c5UL, 0x43b58f5cUL, 0x2aefd77fUL, 0x90903cdaUL, 0x1d35e770UL, 0x5bfe2543UL, 0xedfff096UL, 0xb464bd6cUL, 0xf751e376UL, 0xe3d8788fUL, 0x8e602dc5UL, 0x1a384a9aUL, 0xa4a92041UL, 0x49890b77UL, 0x945a7924UL, 0xd75d79e6UL, 0x66033897UL, 0xe5ea7990UL, 0x5932e69eUL, 0xa47df5d3UL, 0x1afb61cUL, 0xeab08287UL, 0xf10d8538UL, 0xe0b3e346UL, 0x128a3922UL, 0x7ed890bUL, 0x31bc0f57UL, 0xa3ca655eUL, 0x5551a233UL, 0x883a41cUL, 0x1c0cedc5UL, 0x38a883eUL, 0xbe618c8aUL, 0xd1d2f8c9UL, 0x56213db4UL, 0xd255fc7fUL, 0xcf5080dcUL, 0x558644eUL, 0xc42663aeUL, 0xfe65a446UL, 0xe9dbcb62UL, 0xc491eefaUL, 0x6b6da3b1UL},
    {0x28170485UL, 0x603bcea2UL, 0xd6fd77aeUL, 0xe6729a13UL, 0xdbcb5489UL, 0xee1ec7aaUL, 0x4a07c141UL, 0xd5b6011dUL, 0x5c7fc459UL, 0x3c8522ddUL, 0xd96cafcUL, 0x8306e9b5UL, 0x98baa3eaUL, 0x975900dcUL, 0x1db55e91UL, 0x1b55a03fUL, 0x142a426eUL, 0x5c5a65e1UL, 0xe6c93de2UL, 0xb287a0e9UL, 0x3ec52487UL, 0xe76f32d8UL, 0xb5a80f61UL, 0x64439fddUL, 0x82f3c384UL, 0x1189a3cfUL, 0x32325e38UL, 0xe21dd3e5UL, 0x960a5310UL, 0x4f120072UL, 0x628ae773UL, 0xa2fc0603UL, 0x627ed5d3UL, 0x7aa921aaUL, 0x13f514a7UL, 0x44868f13UL, 0x7a17ffeUL, 0xb4a7d879UL, 0x54f684fbUL, 0xd0f8c93dUL, 0x1a683300UL, 0xcd2b9191UL, 0xcb2bbcf5UL, 0x3ca7bed2UL, 0x4baeccb0UL, 0xc2efb32bUL, 0x586eb9bcUL, 0xce556e2bUL},
    {0xfa70cb57UL, 0x18c461fbUL, 0x3151903cUL, 0xa7fa7966UL, 0xf6408811UL, 0x956af4fdUL, 0x5a15ee7aUL, 0x8257b7e6UL, 0x7168c011UL, 0xfa85ed8UL, 0xa5658ebaUL, 0x96ae0e97UL, 0xc55666f8UL, 0xce73bf87UL, 0xd0679addUL, 0x66cc2c5fUL, 0xb2338abdUL, 0x8e733b88UL, 0x44e662b5UL, 0x37c37791UL, 0xc2aeb29aUL, 0x2b42e79fUL, 0x35c04f74UL, 0xfd482685UL, 0x9d2e1eaUL, 0xed358e87UL, 0x93037195UL, 0xa7cb563UL, 0xc611c61cUL, 0x9dc05240UL, 0xcbf2c7a2UL, 0x38a71f6bUL, 0x68ac416UL, 0x74938ad1UL, 0x2b1ecd63UL, 0x79b47d6dUL, 0x41ec11cUL, 0xca0042baUL, 0x7c571358UL, 0x2148f37cUL, 0x5f6fa4c5UL, 0x797b2c06UL, 0x51dae775UL, 0x2520aa23UL, 0x7178601fUL, 0xd8170de3UL, 0x6448d236UL, 0x95c04978UL},
};

static unsigned char f0(signed char a0, signed char a1, unsigned long a2);
static long f2(signed char a0, short a1, unsigned long a2);
static short f4(short a0, unsigned short a1, signed char a2);

static unsigned char f0(signed char a0, signed char a1, unsigned long a2)
{
    long v0 = 02;
    short v1 = (short)0xffffU;
    unsigned char i1, i2, i3, i4;
    if ((unsigned long)1 & (unsigned long)((unsigned short)(t_s8[0 & 3]) ^ (unsigned short)(0x7fffffffUL))) {
        for (i2 = 0; i2 < 4; i2++) {
        }
    } else {
        g_u32[1] = (unsigned long)(0 ? 0 : (((signed char)(t_s16[(v0) & 3]) >> 0) & 7));
        if ((unsigned char)(g_s8[1]) > (unsigned long)(a1)) {
            (*p_u32) = (unsigned long)((unsigned char)((unsigned long)(0) | (unsigned long)(v0)) / 1);
        } else {
        }
    }
    a0 = (signed char)((unsigned char)(*p_u8) % ((unsigned char)(3) | 1));
    return (unsigned char)(0);
}

static long f2(signed char a0, short a1, unsigned long a2)
{
    unsigned long v1 = (unsigned long)0xffffU;
    unsigned char i1, i2, i3, i4;
    if (f0(g_u32[0], a2, 0)) {
    } else {
    }
    return (long)(0);
}

static short f4(short a0, unsigned short a1, signed char a2)
{
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 5; i1++) {
        t_s8[0 & 3] = (signed char)1;
        p_u32 = &t_u32[(f2(0xffffU, 128, 0x12345UL)) & 3];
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
        fz_res[j * 8 + 0] = (unsigned long)f0((signed char)fz_in[j][0], (signed char)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (short)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((short)fz_in[j][12], (unsigned short)fz_in[j][13], (signed char)fz_in[j][14]);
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

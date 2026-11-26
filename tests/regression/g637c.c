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
    {0x1abcUL, 0x52faUL, 0x7fff19eaUL, 0x9f4aUL, 0x7fffbecdUL, 0x583UL, 0x86bcUL, 0x525aUL, 0xdeade8a6UL, 0xdead2763UL, 0xb7bbUL, 0x13830UL, 0x3d9cUL, 0x4869UL, 0x850eUL, 0xf740UL, 0xffff8f44UL, 0x5576UL, 0x8569UL, 0xdead0569UL, 0xe594UL, 0x9305UL, 0xd8cbUL, 0x4d9eUL},
    {0x6cceUL, 0x5b19UL, 0x800020b3UL, 0x7fffe3f8UL, 0xd9d2UL, 0x89b9UL, 0x13a5cUL, 0xc95cUL, 0x160a1UL, 0x1cc9aUL, 0xe51cUL, 0x1ba3UL, 0xb45bUL, 0xe1f6UL, 0x7fffee2eUL, 0x7fff03d7UL, 0xffff7c5bUL, 0x116e5UL, 0x80005c0bUL, 0x27c9UL, 0x1d7f8UL, 0xac0UL, 0x1a34UL, 0xef0UL},
    {0x85e6UL, 0x27a0UL, 0x10c88UL, 0x9dfUL, 0xd1a3UL, 0x4ac5UL, 0x1955fUL, 0x45e1UL, 0xe4e9UL, 0xacedUL, 0x1c38UL, 0x1bf7eUL, 0x9752UL, 0xd40bUL, 0xa4beUL, 0xb73UL, 0xd5e9UL, 0xd260UL, 0x9284UL, 0x1f8aUL, 0xffff1cf7UL, 0xafcbUL, 0xffff56b7UL, 0x199d7UL},
    {0x8000fcbbUL, 0x80001af3UL, 0xbc5eUL, 0xffffc52fUL, 0x1674UL, 0x32b5UL, 0xe025UL, 0x9991UL, 0x77b4UL, 0x96a4UL, 0x8789UL, 0x7fff9574UL, 0x7fff9b7cUL, 0x2b0bUL, 0xf90dUL, 0x5841UL, 0x1ea5UL, 0x137eUL, 0xb05aUL, 0xd627UL, 0xdead5aedUL, 0x1279fUL, 0x12f32UL, 0x8cf3UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x292c3df0UL, 0xd26ab1f1UL, 0x4511bcd8UL, 0x1064af46UL, 0xaa19f586UL, 0xcfb66e2eUL, 0xdde826e3UL, 0x5e6383a8UL, 0x5293132dUL, 0xc2dc5477UL, 0xa845ee9dUL, 0x92136cb4UL, 0xfbb18b35UL, 0xb8faf5fbUL, 0xf40c551UL, 0x7c74cd1aUL, 0x864918bdUL, 0x2b7326b2UL, 0xe544cceaUL, 0xa29a721cUL, 0xac8dba62UL, 0x7e3bd91aUL, 0x7c3f30dcUL, 0x5620f893UL, 0xa799e72eUL, 0xee7ce25UL, 0xa8653b6aUL, 0x36e0ac51UL, 0x5df1e258UL, 0xf572383fUL, 0x6a8dec9UL, 0x12c32b4UL, 0x46dfba67UL, 0xffccbcc3UL, 0x75da3260UL, 0x65ccdf97UL, 0x4c14a34cUL, 0x41688249UL, 0x3778b3d7UL, 0xf7036a43UL, 0x6aae19bbUL, 0x39e29f0aUL, 0xfacbf969UL, 0x7754d5fbUL, 0x5c38e6ecUL, 0xb628b17fUL, 0x46d2f5caUL, 0xac3f8ac2UL},
    {0x226ba779UL, 0xfd0ebf5cUL, 0x280ec139UL, 0x86d04a0UL, 0xd25972e2UL, 0xc2faa5d1UL, 0x9df6e276UL, 0x46534bedUL, 0x7c8d89e4UL, 0x4e64f2e4UL, 0xfaf139e6UL, 0xd2035dd8UL, 0x9a12c4a9UL, 0x904ca566UL, 0x26e3af68UL, 0x68176293UL, 0x7f9aa880UL, 0xa8fdea3aUL, 0xbc7ae0e1UL, 0xfc2df57fUL, 0x32851e81UL, 0x545385feUL, 0xdfeeee2UL, 0x4c932f75UL, 0x68f1f0baUL, 0x980d01efUL, 0x89f847dbUL, 0x984a342dUL, 0x339fb726UL, 0x10aac11dUL, 0x224a3a6dUL, 0xb11a9e61UL, 0x93634646UL, 0xedc159ebUL, 0x39c3dbcbUL, 0x934ebbfeUL, 0x76b23ea4UL, 0x970a8ee4UL, 0xbbb38956UL, 0xb200a620UL, 0x5856364bUL, 0x36837bcdUL, 0x345bcf31UL, 0x896f2421UL, 0xf393b2d2UL, 0x380abcd8UL, 0xe37aa890UL, 0x98db12aeUL},
    {0x6ca6c360UL, 0xfd1df2b6UL, 0x4a0aae89UL, 0x9f34a90aUL, 0x8c4281dbUL, 0x4c9e8067UL, 0xa0b5603fUL, 0xa9d285a7UL, 0x91ab053cUL, 0x30ea0147UL, 0x689e1404UL, 0xb3a092c3UL, 0xc4d73c98UL, 0xeede89acUL, 0x67e71b71UL, 0xaa7eab7bUL, 0xaacb7a2dUL, 0xcf27d3a3UL, 0xa3414a21UL, 0x8129059eUL, 0x1f5f295dUL, 0xc3113e7eUL, 0x871cf903UL, 0x768494b4UL, 0xc57e910aUL, 0x70cd2745UL, 0xaf8ec101UL, 0x43c468d6UL, 0x63dbb14cUL, 0x5f51d3dfUL, 0x4cc71487UL, 0xaa3e6d4aUL, 0x201fa045UL, 0xd55a77baUL, 0xf1dddd14UL, 0x6a8cf60fUL, 0xa9fc8f5fUL, 0x65f3113dUL, 0x75844212UL, 0x3fcacb42UL, 0x649d0bdbUL, 0x95255b85UL, 0xefb86947UL, 0x2785f515UL, 0xad10c672UL, 0x9c3c7617UL, 0x23f30d56UL, 0xd51f5245UL},
    {0x93bbff98UL, 0x109522cbUL, 0xc22aecd0UL, 0xa44c3677UL, 0x7b6f3957UL, 0xf1b76a14UL, 0xb62ade9fUL, 0x9b675b64UL, 0xc177956aUL, 0x1ec3566UL, 0xbe8d1878UL, 0x898ddbe0UL, 0xd5e839bUL, 0x1c585989UL, 0x7095673bUL, 0xfa26c98dUL, 0xa608b0eeUL, 0xcc712fbbUL, 0x4efe352aUL, 0xa7e614d4UL, 0x550af8efUL, 0x4fb069cdUL, 0xea535fbUL, 0x657e986fUL, 0x67d4fe1cUL, 0xd9c5c4f9UL, 0xa84dfab9UL, 0x3df308a3UL, 0x390e1088UL, 0xc128654bUL, 0xeab0482eUL, 0x120e3c5dUL, 0x1292c99cUL, 0xe59b8f1aUL, 0xa7b66758UL, 0x451ee18dUL, 0x74010b9cUL, 0x48ad292eUL, 0xf2b9c96eUL, 0xe38fccb8UL, 0x20068183UL, 0x5e969401UL, 0x1654a58dUL, 0xa56bb15UL, 0x580a2663UL, 0xa18fd8c1UL, 0x19153eefUL, 0xe94bcc6eUL},
};

static short f0(signed char a0, unsigned short a1, signed char a2);
static long f1(short a0, unsigned long a1, unsigned long a2);
static unsigned short f3(long a0, signed char a1, short a2);
static long f4(unsigned char a0, signed char a1, unsigned char a2);

static short f0(signed char a0, unsigned short a1, signed char a2)
{
    short v0 = (short)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if (*p_u8) {
        a2 = (signed char)0;
        (*p_u32) = (unsigned long)((unsigned char)((unsigned short)((unsigned short)0 - (unsigned short)(a0)) >> ((((unsigned long)0 ^ (unsigned long)0)) & 15)) + 01);
    } else {
        for (i2 = 0; i2 < 2; i2++) {
        }
    }
    p_u8 = &t_u8[0 & 3];
    if ((unsigned short)0 * (unsigned short)0) {
        (*p_u16) = 00;
    } else {
        if (128) {
        } else {
        }
    }
    g_u32[2] = 00;
    return 00;
}

static long f1(short a0, unsigned long a1, unsigned long a2)
{
    unsigned long v0 = 02;
    unsigned char v1 = 0127;
    unsigned char i1, i2, i3, i4;
    g_s8[1] = (signed char)0;
    g_u16[3] = (unsigned short)(00 == (unsigned long)(t_s16[(f0(0, 0, 0x7fffffffUL)) & 3]));
    (*p_u16) = (unsigned short)((unsigned short)0 - 00);
    return 01;
}

static unsigned short f3(long a0, signed char a1, short a2)
{
    long v0 = 00;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 1; i1++) {
        if ((unsigned char)0 | 1) {
            t_s8[0 & 3] = 00;
        } else {
        }
    }
    if (g_u8[1]) {
        if (a1) {
            a2 = 00;
        } else {
        }
        v0 = (long)((unsigned char)(f1(g_u16[1], t_u8[0 & 3], g_u16[3])) * (unsigned char)(*p_u32));
    } else {
    }
    (void)f0((v0), 0, t_u16[0 & 3]);
    return 00;
}

static long f4(unsigned char a0, signed char a1, unsigned char a2)
{
    short v2 = (short)0x7fffffffUL;
    unsigned short v3 = 07;
    unsigned char i1, i2, i3, i4;
    v3 -= (unsigned short)(f3(0x12345UL, t_u16[0 & 3], g_s8[0]));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((signed char)fz_in[j][0], (unsigned short)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((short)fz_in[j][3], (unsigned long)fz_in[j][4], (unsigned long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((long)fz_in[j][9], (signed char)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (signed char)fz_in[j][13], (unsigned char)fz_in[j][14]);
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

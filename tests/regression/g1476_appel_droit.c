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
    {0x635fUL, 0xfaeUL, 0x7618UL, 0xac70UL, 0xbab2UL, 0x90e4UL, 0xfaUL, 0x7fff02e1UL, 0xf7d6UL, 0x1308UL, 0xa762UL, 0x80009879UL, 0x6e9fUL, 0x19088UL, 0xbf5bUL, 0x18fd2UL, 0xc19dUL, 0x135b8UL, 0xffff6be5UL, 0x2d6dUL, 0x8148UL, 0xdeada170UL, 0xae07UL, 0x7fff9616UL},
    {0xc833UL, 0xa551UL, 0x47ecUL, 0x8000e2f4UL, 0x1d06UL, 0x60abUL, 0x83c9UL, 0x628bUL, 0x131dUL, 0x4c97UL, 0x72aeUL, 0xe60aUL, 0x1c086UL, 0xf58UL, 0xfcb1UL, 0x80003dcaUL, 0xffff9d20UL, 0x1ace9UL, 0x19f10UL, 0x42a5UL, 0x87efUL, 0x14e8eUL, 0xd9eUL, 0x6083UL},
    {0x49e4UL, 0xa910UL, 0x50c1UL, 0xc384UL, 0x653bUL, 0x19f8bUL, 0x12042UL, 0x29beUL, 0x1a354UL, 0xfdc7UL, 0x241bUL, 0x8303UL, 0xdead6290UL, 0xe7bbUL, 0x34d7UL, 0x8109UL, 0x61f3UL, 0x9b90UL, 0xf5c9UL, 0xcba7UL, 0x6322UL, 0xffffe1d6UL, 0xaa0UL, 0x99aeUL},
    {0x22f4UL, 0x1dd71UL, 0x8cd4UL, 0x7fff6e44UL, 0x7eb8UL, 0xfffff90dUL, 0xbc5bUL, 0x4efUL, 0x4b63UL, 0x1bff8UL, 0xffff9724UL, 0xdeadafa5UL, 0xa426UL, 0x10dc0UL, 0x3b88UL, 0x7b8eUL, 0x8ce8UL, 0xb3d7UL, 0x5c75UL, 0x15d1UL, 0xd9a0UL, 0x7fff5da9UL, 0x187bfUL, 0x17a4UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x836abeafUL, 0xafbbf710UL, 0xbab747f5UL, 0x5af07717UL, 0x850ea492UL, 0xa2654fecUL, 0xb20bd02UL, 0x2b7fe421UL, 0x86c09ebdUL, 0xe93430fbUL, 0x483a4cbfUL, 0x5b3dde3UL, 0x50be9c58UL, 0x3c710d9UL, 0x7cf17f64UL, 0x312b3387UL, 0xdf1efcb0UL, 0x303fac5bUL, 0xaf1731d2UL, 0x478d2eb9UL, 0xad8f95deUL, 0x8eb19982UL, 0x2592a497UL, 0x32193beUL, 0xfe5d3f39UL, 0x53275270UL, 0x44eed4cUL, 0x3abfe224UL, 0xf6a1f494UL, 0x50c84a92UL, 0xb315033aUL, 0xc3cb2e0fUL, 0x65a835feUL, 0x4f17e528UL, 0x6b7e5661UL, 0x2ce17b72UL, 0xe7428995UL, 0xf2c75ff9UL, 0x3bf5e9aaUL, 0xc5e930fbUL, 0xf16e2effUL, 0xda89801fUL, 0x108f7aa0UL, 0xb8336e49UL, 0xb9b7beb1UL, 0x19e285cdUL, 0x78620c11UL, 0x6ef8381aUL},
    {0x3e49b0eaUL, 0xe39a2048UL, 0xc830cb81UL, 0x8ab66454UL, 0xa051f795UL, 0xd450e51UL, 0xf52200c1UL, 0xa13f6d26UL, 0x750789f3UL, 0x6c24d4a8UL, 0xb0a66856UL, 0xca757e14UL, 0xd6f3e76fUL, 0x4eb8c4d0UL, 0x1cea5010UL, 0xf0b34396UL, 0xa174ce0cUL, 0x89ffecb5UL, 0x4b151cadUL, 0x80a6d11aUL, 0x1d63dedUL, 0xa12f3032UL, 0x10c6c6ecUL, 0x545e811aUL, 0xdf2ddfa3UL, 0xc96dab8dUL, 0x6b366d2fUL, 0x9fe705ddUL, 0x7713edc2UL, 0x681d553bUL, 0xb91acb3aUL, 0xc2a3a53cUL, 0x7ad85f5dUL, 0x1649dab4UL, 0xc398b240UL, 0xfd7b0adUL, 0xf8b76695UL, 0xcc491dd2UL, 0xab28487aUL, 0xba4b09f0UL, 0xd544c543UL, 0xcd50cf35UL, 0x55dcf057UL, 0x3848f80bUL, 0x7f1e179eUL, 0xb606b0a2UL, 0x9058e257UL, 0xfe1a570bUL},
    {0x51882416UL, 0xb7457534UL, 0x3903e860UL, 0x1ee43c45UL, 0x5a7a525fUL, 0x29caf34aUL, 0x2ce16d59UL, 0x73a50034UL, 0x9f9357b8UL, 0xdc802cc3UL, 0x5f766a1aUL, 0x3796ecfcUL, 0xc9432a27UL, 0x43301767UL, 0x9b7c1756UL, 0x21bb30e7UL, 0xcacc82dbUL, 0xad319a13UL, 0x384f5853UL, 0x8f77b375UL, 0xd3ea7a97UL, 0xd2838aadUL, 0x1a222186UL, 0x3a38e18bUL, 0x32d6d1a2UL, 0xdd933d60UL, 0x18381063UL, 0xdf731a01UL, 0x46148d4eUL, 0xacff2f00UL, 0x5d294756UL, 0x9c15e424UL, 0xc010d216UL, 0x4cf7b807UL, 0xb0f01c96UL, 0x187ddf26UL, 0x37a71e64UL, 0xb6fcf047UL, 0x1d1fe780UL, 0x3f36b4b1UL, 0x4caf400cUL, 0x7e8f8332UL, 0x1913018cUL, 0x43de2339UL, 0xd0011329UL, 0x16949462UL, 0xcc67ce5eUL, 0xaea8c2d4UL},
    {0x8e6a4ce4UL, 0xe8eaabe4UL, 0x453a5ec0UL, 0xdffad254UL, 0x2df6c7c0UL, 0x1b840288UL, 0xb474808dUL, 0x17fdba2cUL, 0x53cff931UL, 0x89948decUL, 0x80ebcd86UL, 0x77508305UL, 0x5285d5f1UL, 0x4584bfeeUL, 0xdbfa62a5UL, 0x12fa776fUL, 0x47be99a2UL, 0x5386e868UL, 0xba35fae1UL, 0xe1dddedcUL, 0x8921374bUL, 0x3b392323UL, 0x9a81a357UL, 0x8bb33313UL, 0x79f56eedUL, 0x5cf0936UL, 0x16776dd0UL, 0x6f5710dfUL, 0xdf4d7ccbUL, 0xafe73154UL, 0xbaa56844UL, 0xdf86f599UL, 0x284b230cUL, 0xdde89e8cUL, 0x870134ccUL, 0xa6d3dceeUL, 0x811e52b9UL, 0x6ec85608UL, 0x7a2d72a7UL, 0xe24983edUL, 0xf14c21dUL, 0x981c25b0UL, 0xde8a74adUL, 0x951e1a54UL, 0x690c87ccUL, 0x9475cd02UL, 0xf18ffd2UL, 0xadb28b31UL},
};

static unsigned long f0(unsigned char a0, signed char a1, unsigned short a2);
static unsigned long f4(short a0, unsigned char a1, unsigned char a2);
static long f6(long a0, unsigned short a1, signed char a2);
static unsigned long f7(short a0, unsigned short a1, unsigned short a2);

static unsigned long f0(unsigned char a0, signed char a1, unsigned short a2)
{
    unsigned char i1, i2, i3, i4;
    p_u8 = &t_u8[(t_s16[(g_s8[1]) & 3]) & 3];
    for (i1 = 0; i1 < 3; i1++) {
        for (i2 = 0; i2 < 2; i2++) {
        }
        t_s16[0 & 3] = (short)1;
    }
    if (0 || 0) {
    } else {
    }
    (*p_u8) = 11;
    return (unsigned long)(7);
}

static unsigned long f4(short a0, unsigned char a1, unsigned char a2)
{
    signed char v0 = (signed char)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    t_u16[0 & 3] = (unsigned short)((unsigned short)(t_u8[1 & 3]) ^ (unsigned short)((f0(127, a2, 0xffffU)) & 7));
    return 00;
}

static long f6(long a0, unsigned short a1, signed char a2)
{
    long v0 = (long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned long f7(short a0, unsigned short a1, unsigned short a2)
{
    long v1 = (long)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if (0) {
    } else {
        if (1) {
            g_s8[1] = 00;
        } else {
        }
    }
    (void)f4(0, 0, (00 >> 0));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned char)fz_in[j][0], (signed char)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((short)fz_in[j][12], (unsigned char)fz_in[j][13], (unsigned char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((long)fz_in[j][18], (unsigned short)fz_in[j][19], (signed char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((short)fz_in[j][21], (unsigned short)fz_in[j][22], (unsigned short)fz_in[j][23]);
        fz_emp[j * 8 + 7] = fz_empreinte();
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

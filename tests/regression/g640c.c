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
    {0x87f7UL, 0xc0ceUL, 0x93acUL, 0xb225UL, 0x85a8UL, 0xe4a2UL, 0x6fc7UL, 0xaafaUL, 0x19f99UL, 0x7fffd095UL, 0x1bce7UL, 0xc3d0UL, 0xba7eUL, 0xb9abUL, 0x11564UL, 0x7fffd2a0UL, 0xba12UL, 0xb184UL, 0xab86UL, 0x8000a284UL, 0x4516UL, 0xffffb4a5UL, 0x64d9UL, 0x1b948UL},
    {0xb9ebUL, 0x1209UL, 0xdead22c6UL, 0x1394UL, 0xa9feUL, 0xe867UL, 0x8000d650UL, 0x1fad4UL, 0x7fffa46dUL, 0x10f50UL, 0x311eUL, 0x7cfcUL, 0x76d0UL, 0x13dbUL, 0xbe37UL, 0xf228UL, 0xffff6e52UL, 0x5bfbUL, 0x3d67UL, 0xdead83b5UL, 0x1d9dUL, 0xd104UL, 0x23e0UL, 0x7fffed1fUL},
    {0x55c2UL, 0xffff905dUL, 0x5c6dUL, 0x4927UL, 0xa0a9UL, 0x162eaUL, 0xdeada961UL, 0x3a3fUL, 0x1bc0UL, 0xe941UL, 0x7825UL, 0x26a4UL, 0xffff4318UL, 0xdcfcUL, 0x96ccUL, 0xffff8b6eUL, 0x55f8UL, 0x109bfUL, 0x1e5dbUL, 0x8ce3UL, 0xdeade642UL, 0xa301UL, 0xffffa476UL, 0xffff9700UL},
    {0x19d2fUL, 0x395eUL, 0xa0daUL, 0x27f0UL, 0xffff5397UL, 0x1a4fUL, 0xac74UL, 0x80009519UL, 0x7fff66adUL, 0x5f3aUL, 0xa66UL, 0xbcadUL, 0x8000b002UL, 0x15e4aUL, 0xa114UL, 0xd298UL, 0x8ffdUL, 0xaa86UL, 0x4484UL, 0x6ca9UL, 0x19dfcUL, 0xaaf4UL, 0x6d63UL, 0x8000fb56UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x30490ef4UL, 0x4140059bUL, 0x20c7e611UL, 0xf745cd25UL, 0x54d03921UL, 0xc71dc73dUL, 0x4e93f33fUL, 0x1f1b3954UL, 0x7c876a97UL, 0x42b5ab9UL, 0xd6836d36UL, 0x6aa48654UL, 0x4e640338UL, 0x98d2005aUL, 0x61eb676cUL, 0xff928962UL, 0x8dd89c13UL, 0xf3c8512cUL, 0x8ad27301UL, 0x2d8ccc61UL, 0xdd808753UL, 0x6ddf026aUL, 0xf973dac0UL, 0x2584a26UL, 0x86dd25c6UL, 0x8837c85dUL, 0xe73b5273UL, 0x84a43fc8UL, 0xc26c567dUL, 0x94196039UL, 0x4ead9af1UL, 0xfa8c8691UL, 0xced9cb1fUL, 0x2744b6a0UL, 0xc654d78aUL, 0xadc5ab1bUL, 0xadb2e0deUL, 0xb516fa67UL, 0xa3c3d64aUL, 0xfd124d2cUL, 0x885acdb8UL, 0xa66c57fUL, 0xf5aabd9fUL, 0xc7a881a7UL, 0xbbc9ac43UL, 0xd01ddbe9UL, 0xf0472c4bUL, 0xfc7ce6abUL},
    {0x59a64ad0UL, 0x2e169e85UL, 0x229c164bUL, 0x33a8433dUL, 0xdbfd6285UL, 0x2b7cf6eUL, 0x1f4ebe24UL, 0xd9b15e04UL, 0x1e1b35c4UL, 0x50911ecbUL, 0x2fa22bc6UL, 0x603fbc6cUL, 0xe98f5537UL, 0x87d7a90cUL, 0x680e40c3UL, 0x3b895539UL, 0x744791ddUL, 0x18376b75UL, 0xcab5da46UL, 0xfbb0471aUL, 0x455b9210UL, 0xe505d550UL, 0x31d41050UL, 0xcfa59296UL, 0x3647fc93UL, 0x308dee75UL, 0x11f35959UL, 0x8ac20faeUL, 0xbf865d57UL, 0x205798f0UL, 0x679eb4e9UL, 0x15d32942UL, 0xee44d4a5UL, 0xc805696cUL, 0x25d67ed8UL, 0x4d0bf89aUL, 0x3765ff82UL, 0x9062a433UL, 0x4423cb34UL, 0xa89ad626UL, 0x1d8a51b7UL, 0xd42d0f7aUL, 0xc3a40f33UL, 0x84791e22UL, 0xb623898bUL, 0xe87b24ecUL, 0x4dc3afbcUL, 0x658ecde2UL},
    {0xfb53b0cUL, 0xcba9d58bUL, 0xe1fef942UL, 0xb50209f0UL, 0xe8de5811UL, 0x96f3d647UL, 0x1cc7ce21UL, 0x471c220fUL, 0x842c5febUL, 0x6530c9bfUL, 0x6f9f09ceUL, 0x40438e89UL, 0x9c47b0d0UL, 0x667908dbUL, 0x9928bc4aUL, 0x404ecf8eUL, 0xc862fa1eUL, 0xa32364e1UL, 0x763d39eeUL, 0xe711947dUL, 0x5c15061aUL, 0x405a7e05UL, 0x660a7d82UL, 0x5002f3b3UL, 0x150b012aUL, 0xc74762b3UL, 0xa7c7ca70UL, 0x6b4cf95eUL, 0x13ae76a0UL, 0xabadd1f6UL, 0x717dc0f4UL, 0x63ca58adUL, 0x3008bc74UL, 0xeb670d2fUL, 0x562bcc83UL, 0x5b90648UL, 0x72b5b8b8UL, 0xb2611638UL, 0x378db29UL, 0xa4b935a5UL, 0xd05cdb66UL, 0xd3db566UL, 0xef50aba1UL, 0x972afb4bUL, 0x7adec42bUL, 0x45c974bcUL, 0xf0308f29UL, 0x6ca1a28cUL},
    {0x8570f9beUL, 0x5d438b1cUL, 0x85db1b8eUL, 0xea2b47a5UL, 0xdda36b01UL, 0x20defdafUL, 0xf072fdbdUL, 0xe2bd2d41UL, 0xfadcd008UL, 0x8b5c8429UL, 0xc4da834cUL, 0xfd19e4fUL, 0x5fe7bd7fUL, 0xcad05e1aUL, 0x1526bcccUL, 0xd538a397UL, 0xe4e31252UL, 0x90a13486UL, 0xe562b3e1UL, 0x5cbc4ba9UL, 0x549d4a8eUL, 0xfd06a877UL, 0x3e9f300bUL, 0x45ec731eUL, 0x7ccbd643UL, 0x1b688fe4UL, 0x597e27b1UL, 0xf1bc7dd9UL, 0x1c2731e1UL, 0xb2056c62UL, 0xb667c801UL, 0x1049733UL, 0x472d7a56UL, 0x33485b65UL, 0x4f237bbbUL, 0xab5027acUL, 0x2ee85b23UL, 0xb6fbe21UL, 0x439c247eUL, 0xfad762b5UL, 0x4256228bUL, 0xd0cfa834UL, 0x37930756UL, 0x72589361UL, 0xeb8825feUL, 0xaf1dc32fUL, 0x5de86759UL, 0x2b445678UL},
};

static unsigned char f0(long a0, short a1, signed char a2);
static short f1(unsigned long a0, unsigned short a1, unsigned short a2);
static unsigned long f2(long a0, long a1, short a2);
static short f3(signed char a0, unsigned char a1, unsigned short a2);
static unsigned short f5(unsigned long a0, unsigned long a1, short a2);
static long f6(unsigned long a0, signed char a1, unsigned short a2);

static unsigned char f0(long a0, short a1, signed char a2)
{
    unsigned short v0 = 0127;
    unsigned char i1, i2, i3, i4;
    (*p_u8) = (unsigned char)1;
    return (unsigned char)0;
}

static short f1(unsigned long a0, unsigned short a1, unsigned short a2)
{
    signed char v0 = 05;
    unsigned short v1 = (unsigned short)0xffffffffUL;
    unsigned short v2 = 03;
    long v3 = (long)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    g_s32[2] = (long)(t_u8[0 & 3]);
    for (i1 = 0; i1 < 3; i1++) {
    }
    return 00;
}

static unsigned long f2(long a0, long a1, short a2)
{
    unsigned long v0 = 04660;
    unsigned char i1, i2, i3, i4;
    if (v0) {
        if (((unsigned short)(a1) << 0)) {
            t_u32[0 & 3] = 00;
        } else {
            (*p_u16) = 01;
        }
        (void)f1(0, 0, v0);
    } else {
    }
    for (i1 = 0; i1 < 2; i1++) {
    }
    return 00;
}

static short f3(signed char a0, unsigned char a1, unsigned short a2)
{
    short v0 = 1128;
    unsigned long v1 = 02;
    unsigned char i1, i2, i3, i4;
    t_s16[0 & 3] = (short)((signed char)(((((*p_u16) ? (f0(0, 0xffffffffUL, g_s8[2])) : 0)) & 31)) != (signed char)(f2(a2, t_s32[(0) & 3], 2)));
    return 00;
}

static unsigned short f5(unsigned long a0, unsigned long a1, short a2)
{
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        if ((unsigned char)(t_u16[0 & 3]) >= (short)(5)) {
        } else {
            g_s16[3] = (short)(00 >> ((t_s8[(f3(0, 0, 0)) & 3]) & 7));
            (*p_u8) = (unsigned char)(0);
        }
    }
    return (unsigned short)(0);
}

static long f6(unsigned long a0, signed char a1, unsigned short a2)
{
    short v0 = (short)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    if (f2(v0, 0, g_s16[1])) {
    } else {
    }
    (void)f5(0, 0, 0);
    return (long)(0);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (short)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (unsigned short)fz_in[j][4], (unsigned short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((long)fz_in[j][6], (long)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned char)fz_in[j][10], (unsigned short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned long)fz_in[j][15], (unsigned long)fz_in[j][16], (short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned long)fz_in[j][18], (signed char)fz_in[j][19], (unsigned short)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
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

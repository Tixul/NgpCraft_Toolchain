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
    {0xc3a4UL, 0xddf3UL, 0x52bdUL, 0x437cUL, 0xe680UL, 0x8000ee32UL, 0xa79UL, 0x18cdUL, 0x7fff59bbUL, 0x15016UL, 0x7fff5b04UL, 0xabf8UL, 0x58c1UL, 0xc797UL, 0x703aUL, 0x8000148eUL, 0x1ca8fUL, 0x1477aUL, 0xcf44UL, 0xd802UL, 0x8972UL, 0xa9d4UL, 0x5374UL, 0x4479UL},
    {0x390cUL, 0xfc11UL, 0xeb51UL, 0xfc6UL, 0xa3aeUL, 0x3efcUL, 0x97ecUL, 0x1b79UL, 0x1226UL, 0x9f37UL, 0x2b5bUL, 0x9b26UL, 0x7fff3146UL, 0x595cUL, 0x1e3deUL, 0x80fUL, 0xa6abUL, 0xea99UL, 0x9458UL, 0xdead83e9UL, 0xdead2135UL, 0xd161UL, 0x7f57UL, 0x55fUL},
    {0xb260UL, 0x3d77UL, 0xdeadbf4fUL, 0x800022f2UL, 0x80000552UL, 0x1e4a9UL, 0xdc28UL, 0x8c42UL, 0x15d7cUL, 0xffff4bd0UL, 0x15a9UL, 0x33acUL, 0x11e50UL, 0x1e401UL, 0x7fff13c0UL, 0x46a0UL, 0x7601UL, 0x84b9UL, 0x6f4aUL, 0x1d8eUL, 0x7fff7c3dUL, 0xdeaddc3dUL, 0x9b77UL, 0xda4fUL},
    {0x37d8UL, 0x8000a362UL, 0x8276UL, 0x758dUL, 0x12810UL, 0xffff60bbUL, 0x8000dbf3UL, 0xffffbf42UL, 0xf127UL, 0x100daUL, 0x8000366bUL, 0x7fff19d2UL, 0xffff2fc2UL, 0xec04UL, 0xc889UL, 0x83a9UL, 0x27c0UL, 0xffffde1cUL, 0xffff9451UL, 0xdead715aUL, 0xd223UL, 0x5e63UL, 0xd3c8UL, 0x84bcUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x12612af3UL, 0xee0a2c59UL, 0xe95cdeb4UL, 0x8df872dcUL, 0x2f3c9c18UL, 0x14dacdd7UL, 0xd60c4e70UL, 0x17046f1cUL, 0x15534745UL, 0x62a78820UL, 0x2bb14d9fUL, 0xff91241cUL, 0x88bbefc9UL, 0x564089f8UL, 0xec81db67UL, 0x7e7384e2UL, 0x9fe9d525UL, 0x392f188cUL, 0x1adb899fUL, 0x8e120d38UL, 0x91adf2eaUL, 0x3cf05d6cUL, 0xfd9d7ae2UL, 0xef3f34f8UL, 0x60b6c1ceUL, 0xf88c8314UL, 0x5d7440d8UL, 0x92b38b09UL, 0xde0b7c8fUL, 0x742511eaUL, 0xe2466ba3UL, 0x7493b76fUL, 0xde45f10UL, 0x7022a35cUL, 0x38030412UL, 0x4936d987UL, 0x1a98fe3eUL, 0x8e084acdUL, 0x761733c8UL, 0x54e5f86cUL, 0xf142b394UL, 0xf673141cUL, 0xef83134eUL, 0xa8717b98UL, 0xabe3cea6UL, 0x17780d54UL, 0x56d50b29UL, 0x26fc7a7fUL},
    {0xbf0047ceUL, 0x3deb66acUL, 0x8e4872e6UL, 0x3db4193fUL, 0x1b4261e5UL, 0xa12cadacUL, 0x849a8e81UL, 0x8e0b9f25UL, 0xe74b826UL, 0x2284347eUL, 0xe21777fbUL, 0xc2eb031eUL, 0xe52961e0UL, 0x2060cebfUL, 0x548d32b6UL, 0xd8ff63d0UL, 0x46884613UL, 0x6f141c1UL, 0xf2a5cde4UL, 0x6f53e85bUL, 0xe1ef0969UL, 0xb23ad6eeUL, 0x1517bc61UL, 0x5cdaa41eUL, 0xcc6fded3UL, 0x2d699d62UL, 0x4b599e3eUL, 0x98c8fb80UL, 0x23a04eedUL, 0xd16557f7UL, 0x58301a3UL, 0x28f030a8UL, 0x1e9694dcUL, 0x46ef9457UL, 0xdb1ce7fcUL, 0xd124342bUL, 0x3e24e348UL, 0x693b5cddUL, 0x36b01dd2UL, 0xe9d9a2c4UL, 0xfcfac940UL, 0xb7025bfcUL, 0xe10b90b1UL, 0xa5123018UL, 0x76857f6fUL, 0xf7bf9a0aUL, 0xa5876714UL, 0xfa35a888UL},
    {0xa9c1abc3UL, 0xe7b8e7ebUL, 0x2172175UL, 0x2c43dc6aUL, 0xad22b086UL, 0x3efdccf3UL, 0x16fe0ac2UL, 0xdf4c0437UL, 0x99def166UL, 0x56360c94UL, 0x75183491UL, 0xbebcf6b8UL, 0x2d7a43daUL, 0x3b811fddUL, 0xe61070caUL, 0x73c21c72UL, 0xfc3504b3UL, 0xf3d183a5UL, 0x3ac81ea8UL, 0xe71b1094UL, 0x6e86ae51UL, 0xcf0cd5cfUL, 0x70789843UL, 0x3dae4257UL, 0xde2f8654UL, 0x82cb4ac0UL, 0x3c6e26dcUL, 0xaa2f0247UL, 0xb18560c5UL, 0x876d4854UL, 0x2126a887UL, 0xa20ccc5UL, 0x490c72f6UL, 0x13cf1d85UL, 0xee997cefUL, 0xaceb2bc1UL, 0xe06ba406UL, 0xe386b40UL, 0xbfc5e2b3UL, 0x2f49a934UL, 0x293bf532UL, 0x142a98e3UL, 0x7b67471fUL, 0xf1d63b0bUL, 0x9e1aa293UL, 0x541a6dc8UL, 0x77312502UL, 0x928c34a8UL},
    {0xf021ff1fUL, 0x4d7cca68UL, 0x6f0cb970UL, 0x78754fc8UL, 0x1c279157UL, 0x2a92db8fUL, 0x3a2aca8cUL, 0xc915bd7aUL, 0x4697c03eUL, 0xd2e7f57UL, 0x54c3d37eUL, 0x97a80de2UL, 0x1d29fb18UL, 0x48bacbe6UL, 0xc04a3f46UL, 0x521930d8UL, 0x7ab8afe0UL, 0xc0b15505UL, 0x69a3ac9dUL, 0xb84c0ea6UL, 0x4d6024b9UL, 0x3cd69b5aUL, 0xf747368aUL, 0x59f0adc2UL, 0xe45ca51UL, 0x67622bc4UL, 0x7290767fUL, 0xeaf31ea2UL, 0xc0e525a3UL, 0x4d1815acUL, 0x94e80225UL, 0x7694270UL, 0x2e21bb3bUL, 0x8fbdbe7cUL, 0x6229fbf2UL, 0xa9629682UL, 0x719c6b37UL, 0x95bdd62fUL, 0xdd5e75c5UL, 0xd2cccc5dUL, 0xd72e204aUL, 0x3ccf0942UL, 0x34f51404UL, 0x4865a7b3UL, 0x31c7bc1bUL, 0x4a0e7088UL, 0xcb344020UL, 0x3754a519UL},
};

static unsigned long f0(unsigned short a0, unsigned char a1, short a2);
static short f1(unsigned short a0, signed char a1, long a2);
static unsigned long f2(long a0, unsigned long a1, unsigned char a2);
static short f3(signed char a0, unsigned char a1, long a2);
static short f4(unsigned short a0, long a1, unsigned char a2);
static unsigned long f5(short a0, signed char a1, long a2);
static unsigned char f6(unsigned char a0, unsigned long a1, signed char a2);
static long f7(long a0, unsigned long a1, unsigned char a2);

static unsigned long f0(unsigned short a0, unsigned char a1, short a2)
{
    unsigned short v0 = (unsigned short)0x7fffffffUL;
    unsigned short v1 = (unsigned short)0xffffU;
    unsigned short v2 = (unsigned short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    g_s16[2] = (short)0;
    if (((unsigned short)(4660) * (unsigned short)(g_s8[1]))) {
    } else {
        if (0 & 15) {
        } else {
        }
    }
    v0 = (unsigned short)(((long)(a1)));
    g_u16[2] = (unsigned short)(a0);
    for (i1 = 0; i1 < 2; i1++) {
        if (v0) {
        } else {
            t_s32[(((a1) && (0x12345UL))) & 3] = (long)1;
        }
        (*p_u16) = (unsigned short)0;
    }
    return (unsigned long)(t_u16[((unsigned long)(t_s16[0 & 3]) ^ (unsigned long)(t_u8[(((unsigned char)(0x80000000UL))) & 3])) & 3]);
}

static short f1(unsigned short a0, signed char a1, long a2)
{
    long v0 = (long)4660;
    unsigned short v1 = (unsigned short)0;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
    }
    g_s8[0] = (signed char)(0);
    g_s32[0] = (long)0;
    for (i1 = 0; i1 < 5; i1++) {
        t_s16[(((unsigned char)(a1) & (unsigned char)(v0))) & 3] = (short)(t_s32[0 & 3]);
    }
    for (i1 = 0; i1 < 4; i1++) {
    }
    return (short)0;
}

static unsigned long f2(long a0, unsigned long a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)0xffffffffUL;
    short v1 = (short)0;
    signed char v2 = (signed char)4660;
    unsigned char i1, i2, i3, i4;
    return (unsigned long)((*p_u8));
}

static short f3(signed char a0, unsigned char a1, long a2)
{
    signed char v0 = (signed char)0x7fffffffUL;
    unsigned char v1 = (unsigned char)0x8000U;
    unsigned char i1, i2, i3, i4;
    if (((unsigned char)((*p_u8)) >> (((*p_u8)) & 7))) {
        if (g_s32[3], a1, t_u8[0 & 3]) {
            a0 = (signed char)0;
        } else {
        }
    } else {
        for (i2 = 0; i2 < 3; i2++) {
        }
    }
    for (i1 = 0; i1 < 2; i1++) {
        if ((unsigned char)(0) / 1) {
        } else {
            v1 = (unsigned char)((unsigned long)((((short)(g_s16[1]))) ? ((unsigned char)(t_u8[(f0(1, v1, 128)) & 3]) >> ((t_s16[(f1(1, g_u8[1], 5)) & 3]) & 7)) : 0) << (((a1) ? (f1(v1, (*p_u32), g_u8[3])) : (t_u32[(~(unsigned short)(t_s32[(t_s8[((unsigned short)(v0) * (unsigned short)(t_s8[(t_u32[((-(unsigned short)(a1))) & 3]) & 3])) & 3]) & 3])) & 3])) & 31));
            a1 = (unsigned char)(f0(((unsigned char)(4660) % ((unsigned char)(1) | 1)), t_s32[0 & 3], 0));
        }
        for (i2 = 0; i2 < 4; i2++) {
            v0 = (signed char)((unsigned short)(((unsigned char)(2) / ((unsigned char)(0x80000000UL) | 1))) ^ (unsigned short)(((a2) ? ((*p_u32)) : (1))));
        }
        if (0) {
        } else {
            t_u32[(0) & 3] = (unsigned long)((unsigned short)(v1) % ((unsigned short)((~(unsigned short)(t_s32[(a2) & 3]))) | 1));
        }
    }
    v0 = (signed char)(0xdeadbeefUL);
    if (((unsigned short)(127) == (long)((*p_u8)))) {
    } else {
        t_u16[(((long)(v0) >> (((*p_u32)) & 31))) & 3] = (unsigned short)0;
    }
    for (i1 = 0; i1 < 3; i1++) {
        if (((unsigned char)(((unsigned char)(4660) / ((unsigned char)(v0) | 1))) / ((unsigned char)(((unsigned short)(0x7fffffffUL))) | 1))) {
        } else {
        }
        if (f1((*p_u16), t_s8[(32767) & 3], t_s16[(((unsigned long)((*p_u32)) ^ (unsigned long)(g_s32[0]))) & 3])) {
        } else {
            t_u8[0 & 3] = (unsigned char)(a0);
        }
    }
    return (short)(v1);
}

static short f4(unsigned short a0, long a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)7;
    unsigned char i1, i2, i3, i4;
    if (g_u16[2], (*p_u16), a1) {
        g_u8[0] = (unsigned char)0;
    } else {
    }
    t_s16[(((unsigned char)(0) & (unsigned char)(0xdeadbeefUL))) & 3] = (short)(0);
    return (short)((*p_u16));
}

static unsigned long f5(short a0, signed char a1, long a2)
{
    signed char v0 = (signed char)256;
    unsigned long v1 = (unsigned long)255;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 5; i1++) {
        if (((signed char)(((long)(a2))) != (unsigned char)0)) {
        } else {
        }
    }
    t_u8[(((signed char)((*p_u32)))) & 3] -= (unsigned char)(1);
    if (0 ? ((*p_u16)) : (((32767) ? (g_s16[1]) : (g_u32[1])))) {
    } else {
    }
    return (unsigned long)(f3((((long)(255) >> ((t_s16[(f4(127, a1, a2)) & 3]) & 31))), ((unsigned short)(a0) << ((((long)(g_u8[0]))) & 15)), 1));
}

static unsigned char f6(unsigned char a0, unsigned long a1, signed char a2)
{
    unsigned long v0 = (unsigned long)0x7fffffffUL;
    long v1 = (long)255;
    unsigned short v2 = (unsigned short)1;
    unsigned short v3 = (unsigned short)3;
    unsigned char i1, i2, i3, i4;
    if ((!(unsigned short)((*p_u32)))) {
    } else {
    }
    g_u16[2] = (unsigned short)(7);
    return (unsigned char)(32767);
}

static long f7(long a0, unsigned long a1, unsigned char a2)
{
    unsigned long v0 = (unsigned long)4660;
    short v1 = (short)255;
    long v2 = (long)0x8000U;
    short v3 = (short)0;
    unsigned char i1, i2, i3, i4;
    t_s8[(0xdeadbeefUL) & 3] = (signed char)1;
    t_u8[(((short)((*p_u8)) >> ((a1) & 15))) & 3] = (unsigned char)(0x7fffffffUL);
    v0 = (unsigned long)0;
    if (t_s16[(f5(0xffffU, g_u16[3], (*p_u16))) & 3]) {
        if (((unsigned char)(g_u8[1]) + (unsigned char)(((long)((*p_u16)) >= (short)(v3))))) {
        } else {
        }
        for (i2 = 0; i2 < 2; i2++) {
        }
    } else {
    }
    return (long)(255);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (unsigned char)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (signed char)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((long)fz_in[j][6], (unsigned long)fz_in[j][7], (unsigned char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned char)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned short)fz_in[j][12], (long)fz_in[j][13], (unsigned char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((short)fz_in[j][15], (signed char)fz_in[j][16], (long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned char)fz_in[j][18], (unsigned long)fz_in[j][19], (signed char)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((long)fz_in[j][21], (unsigned long)fz_in[j][22], (unsigned char)fz_in[j][23]);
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

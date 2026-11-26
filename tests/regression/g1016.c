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
    {0xa1d9UL, 0xb5ecUL, 0x8000bc77UL, 0xd37UL, 0x6e67UL, 0x1447eUL, 0x63b6UL, 0x11336UL, 0x800032d3UL, 0xa2e3UL, 0xefaeUL, 0xc547UL, 0xdead20c3UL, 0x14a4UL, 0x3c03UL, 0x6749UL, 0x4d1dUL, 0x1c1bUL, 0x7161UL, 0x98a2UL, 0x800070c3UL, 0x7fff47f3UL, 0x7bdbUL, 0xdead2359UL},
    {0x8a15UL, 0xfaa6UL, 0x4f69UL, 0x2bebUL, 0xefcbUL, 0xec8eUL, 0x7fff4b95UL, 0x1456fUL, 0x1abeUL, 0xa2c8UL, 0xfffff3cdUL, 0xf6d9UL, 0x763bUL, 0x2013UL, 0x1b41dUL, 0x8000f393UL, 0x9474UL, 0x260fUL, 0xb959UL, 0x7fffcc6eUL, 0x3220UL, 0x2116UL, 0x7fffaa0cUL, 0x80009382UL},
    {0x6747UL, 0x6cabUL, 0x17a75UL, 0x7fe1UL, 0x7d3cUL, 0xb122UL, 0x6e30UL, 0xffff1bbcUL, 0xbac3UL, 0xc75eUL, 0x800017a1UL, 0x7ffff592UL, 0x7fff0955UL, 0xdc6dUL, 0xd2c6UL, 0xe371UL, 0x7fff2f7eUL, 0xa7caUL, 0xea95UL, 0x8db4UL, 0xffff4407UL, 0xdead7c2cUL, 0xd5d3UL, 0x28d4UL},
    {0x365dUL, 0x800057a3UL, 0x6fcbUL, 0x3b3fUL, 0x63fcUL, 0x3563UL, 0x29b6UL, 0xd040UL, 0x1374bUL, 0x9bd7UL, 0x5369UL, 0x911aUL, 0x8000969bUL, 0xc14eUL, 0x6d1bUL, 0x1af9bUL, 0xdead14d1UL, 0xc1ccUL, 0x80008babUL, 0x162eUL, 0x839bUL, 0x3d33UL, 0x6373UL, 0xe799UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xa3361ef9UL, 0x6a9d4c28UL, 0x4a51e8f3UL, 0x3b505609UL, 0xcedd1977UL, 0x3a6daea1UL, 0x9fef3bebUL, 0x519bff5cUL, 0x84c336bcUL, 0x80deaee7UL, 0xe9fa9ddfUL, 0xeaed6d0cUL, 0xd5e5c3c6UL, 0xcb943313UL, 0xce071abaUL, 0x3bd74df4UL, 0x77b7956cUL, 0x22914d27UL, 0xe115daeaUL, 0xfd1ba5deUL, 0xd30fd85fUL, 0xa1492c03UL, 0xe251faeUL, 0xb5866aacUL, 0x9cfb183fUL, 0xdd497fedUL, 0x1c1998f7UL, 0x88477973UL, 0xde18b5bdUL, 0xc8b3e67dUL, 0x4196891fUL, 0x1c6a51dcUL, 0x4cac3220UL, 0xf0ff4876UL, 0x3fdc4c76UL, 0x2b1c144eUL, 0x51c7a772UL, 0x8e2e32acUL, 0x9cf8a668UL, 0xb9a8eb8aUL, 0x5a309178UL, 0x9c0d3863UL, 0xb6a8b026UL, 0x183cad46UL, 0x42594fe0UL, 0x64d584d4UL, 0x3c87b573UL, 0xa69d2e62UL},
    {0x5d24e6daUL, 0x3e8db794UL, 0x656fa5aeUL, 0xde71d10dUL, 0xead4bc65UL, 0x208a75deUL, 0x6d68e589UL, 0x3e21a60fUL, 0x20e96b98UL, 0xcfa9c7adUL, 0x76fedfcfUL, 0x720fcc13UL, 0xc206bc7dUL, 0xd8cf3246UL, 0xd12c4294UL, 0x7895b785UL, 0x30bd30adUL, 0xb4732b58UL, 0xa406cb67UL, 0x66c1fc3aUL, 0xbea892cfUL, 0xff416c31UL, 0x53573a66UL, 0x2012857cUL, 0x9c43322bUL, 0x64fc04f9UL, 0xea30dee6UL, 0xe03265f3UL, 0xdbcf9c5dUL, 0xb39e6825UL, 0x9166925eUL, 0x399a6ed6UL, 0xecedb426UL, 0x34ba477cUL, 0xe01201f1UL, 0x82721879UL, 0x684b51d2UL, 0x9939d2f5UL, 0xa854d5b2UL, 0xec0fa2bcUL, 0xaff610f0UL, 0x527d972bUL, 0xcf521669UL, 0xaa3d32fbUL, 0x5d73ef79UL, 0x7ab507e8UL, 0xe11a422UL, 0xf208b84aUL},
    {0x7f6d2b5cUL, 0x5a8a32fdUL, 0x113e68c8UL, 0xd28a9432UL, 0x52c56964UL, 0x3d834ebdUL, 0xa046dcdeUL, 0x31691a9cUL, 0x500db330UL, 0x39b2a39aUL, 0xdb740450UL, 0x96710fd7UL, 0x1b53042cUL, 0xda9e93ffUL, 0x20ef61f0UL, 0xc2fbf3fUL, 0xc232c9fUL, 0x4a1d6af9UL, 0x8f0ec2f1UL, 0x27929901UL, 0xb61c1ea6UL, 0xab30af13UL, 0x166cde4eUL, 0xc1c55ad6UL, 0x5f154b2dUL, 0x84201001UL, 0x61eca100UL, 0x7a24b2d9UL, 0xcd7e36d9UL, 0x459db22eUL, 0x3c952434UL, 0x318243dbUL, 0xa279bf43UL, 0x475f7f6bUL, 0x55d9d4efUL, 0x2b93cdafUL, 0xb13dc16UL, 0xf28c68c6UL, 0x6cc0f942UL, 0x4d8a74b4UL, 0x4d236484UL, 0x1d9cc8f0UL, 0xf72192abUL, 0xc6d37ff1UL, 0xe3fb0143UL, 0x4a779a3aUL, 0x20725778UL, 0x3d574286UL},
    {0x1fe26347UL, 0x64253001UL, 0x8f268f91UL, 0x348f9604UL, 0xb29ccf71UL, 0x8c00cd5UL, 0x1f70e580UL, 0xe076472aUL, 0x9c79325fUL, 0x7a5f9b4dUL, 0xf85e882eUL, 0x43f73927UL, 0x1d56bbebUL, 0xcaf4046fUL, 0x9be2879UL, 0x1675d8bUL, 0xda53bd4aUL, 0x7d5e0c05UL, 0x6f6b078eUL, 0x211400afUL, 0x2729ce4fUL, 0x15ee9ddeUL, 0xf7e95a7fUL, 0x8e7d90ecUL, 0x8322214UL, 0x621397b2UL, 0x7054f5bdUL, 0xd6d1416fUL, 0x9b60f164UL, 0x91daea9dUL, 0x55ffabaaUL, 0x3664ad09UL, 0x943e97fdUL, 0xa7cfe058UL, 0x99b7b63eUL, 0xc2bc4ae1UL, 0x94085ba5UL, 0xfc49083dUL, 0x8bf9ea61UL, 0xd089982fUL, 0x46c48955UL, 0x115b02d3UL, 0x7bf054b6UL, 0x20e3e1c9UL, 0xb4989a6eUL, 0xeb75f20fUL, 0xf074a3dUL, 0x50fd7cf7UL},
};

static unsigned short f0(long a0, short a1, unsigned long a2);
static unsigned long f1(unsigned long a0, unsigned short a1, short a2);
static unsigned short f2(signed char a0, unsigned short a1, unsigned char a2);
static signed char f3(signed char a0, signed char a1, long a2);
static unsigned long f4(short a0, short a1, long a2);
static signed char f5(unsigned short a0, signed char a1, short a2);

static unsigned short f0(long a0, short a1, unsigned long a2)
{
    long v0 = (long)0xdeadbeefUL;
    unsigned long v1 = 03;
    signed char v2 = 0127;
    unsigned char i1, i2, i3, i4;
    if (1) {
        p_u16 = &t_u16[1 & 3];
    } else {
    }
    (*p_u16) = 00;
    return (unsigned short)0;
}

static unsigned long f1(unsigned long a0, unsigned short a1, short a2)
{
    signed char v0 = (signed char)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if ((unsigned short)(a2) / ((unsigned short)(a1) | 1)) {
        if (0x8000U) {
        } else {
        }
    } else {
        (*p_u8) = (unsigned char)(a2);
    }
    if (0) {
    } else {
    }
    for (i1 = 0; i1 < 3; i1++) {
        for (i2 = 0; i2 < 5; i2++) {
        }
        if (*p_u32) {
        } else {
        }
        if (g_u16[3]) {
            (*p_u32) = 00;
        } else {
        }
    }
    (*p_u32) &= 00;
    return (unsigned long)(a2);
}

static unsigned short f2(signed char a0, unsigned short a1, unsigned char a2)
{
    signed char v0 = 00;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
    }
    return (unsigned short)(a0);
}

static signed char f3(signed char a0, signed char a1, long a2)
{
    long v0 = (long)256;
    signed char v1 = 02;
    unsigned char i1, i2, i3, i4;
    t_s16[1 & 3] = (short)0;
    return 00;
}

static unsigned long f4(short a0, short a1, long a2)
{
    unsigned short v0 = (unsigned short)0x7fffffffUL;
    unsigned char v1 = 0256;
    unsigned long v2 = 04660;
    short v3 = (short)0x10000UL;
    unsigned char i1, i2, i3, i4;
    t_s16[((unsigned long)((*p_u8)) ^ (unsigned long)(2)) & 3] = (short)0;
    return 00;
}

static signed char f5(unsigned short a0, signed char a1, short a2)
{
    unsigned long v0 = (unsigned long)0x12345UL;
    unsigned long v1 = (unsigned long)0x12345UL;
    unsigned short v2 = (unsigned short)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    g_s8[3] = (signed char)((unsigned char)g_s8[3] | (unsigned char)(32767));
    if ((unsigned char)(((unsigned short)(a0) * (unsigned short)(t_s16[((unsigned short)(g_s16[2]) & (unsigned short)(t_u16[((a2) ? (v0) : (g_s16[1])) & 3])) & 3]))) >> (((long)(t_u8[((short)(g_u16[2]) >> 0) & 3]) >> ((t_s32[((v2) ? (t_s32[(*p_u32) & 3]) : ((*p_u16))) & 3]) & 31)) & 7)) {
        for (i2 = 0; i2 < 1; i2++) {
            g_u8[2] = (unsigned char)(00 * (unsigned short)(t_s8[((unsigned short)(0x8000U) & (unsigned short)(t_s16[0 & 3])) & 3]));
            g_u8[0] = (unsigned char)((long)(~(unsigned long)((unsigned short)(g_u32[0]) | 1)) >> (((unsigned char)((*p_u8)) / ((unsigned char)(g_s32[3]) | 1)) & 31));
        }
    } else {
        for (i2 = 0; i2 < 2; i2++) {
        }
    }
    for (i1 = 0; i1 < 3; i1++) {
        for (i2 = 0; i2 < 3; i2++) {
            v2 = (unsigned short)(v2);
        }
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (short)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (unsigned short)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (unsigned short)fz_in[j][7], (unsigned char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (signed char)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((short)fz_in[j][12], (short)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned short)fz_in[j][15], (signed char)fz_in[j][16], (short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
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

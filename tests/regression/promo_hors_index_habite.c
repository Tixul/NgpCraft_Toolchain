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
    {0x8000ac02UL, 0x7012UL, 0xe3bfUL, 0x6fcUL, 0xffffdfbdUL, 0x523cUL, 0x6864UL, 0xdead9055UL, 0xffff10d1UL, 0x708dUL, 0x80006329UL, 0xba2cUL, 0x16a87UL, 0x7050UL, 0xeb60UL, 0xe9d1UL, 0xffff8ceaUL, 0x7fff92eaUL, 0xffff0128UL, 0xab80UL, 0x1da7cUL, 0x8b12UL, 0xf2d0UL, 0x7fff44cfUL},
    {0xadfaUL, 0xeb28UL, 0x7d2fUL, 0xaf67UL, 0x59f7UL, 0xba2bUL, 0x7fff956aUL, 0xdead81d3UL, 0x20a8UL, 0x17d5UL, 0xabc6UL, 0x5677UL, 0xdead0123UL, 0x60f1UL, 0xe500UL, 0xc76bUL, 0xdeadaaf4UL, 0x723fUL, 0xf36UL, 0x1beeUL, 0x3844UL, 0xffffffe4UL, 0x173eUL, 0x10f8dUL},
    {0xc9baUL, 0x1f7fUL, 0xdead6121UL, 0x7fff120aUL, 0x80007636UL, 0x8817UL, 0x8d3bUL, 0xa2d8UL, 0x8a31UL, 0x1ee4UL, 0x7fffe33dUL, 0x2f2bUL, 0x6f8UL, 0xd0c2UL, 0x20b1UL, 0x4ae3UL, 0x64ecUL, 0x849fUL, 0xf271UL, 0x59fdUL, 0xdead5e51UL, 0x1b93dUL, 0xdeadebb9UL, 0x20ebUL},
    {0xd58UL, 0xdead66e3UL, 0x7fffcbf1UL, 0x1b1efUL, 0xde43UL, 0xaf18UL, 0xf557UL, 0xd2e4UL, 0x19ebUL, 0x8e6dUL, 0xffff87dbUL, 0x7fffeb7aUL, 0xffff32e1UL, 0xf2faUL, 0x8b8eUL, 0xa9aaUL, 0x646dUL, 0x1eeaUL, 0x3bfcUL, 0xea0fUL, 0x7cc9UL, 0xad54UL, 0xffff083eUL, 0xdde5UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xbbacd2cdUL, 0xcda49cceUL, 0x8c66a29dUL, 0x6cf6c7cUL, 0x8fe75160UL, 0xe4ea325dUL, 0xccc9c193UL, 0x9b7aa786UL, 0xaf52d066UL, 0x60304359UL, 0x7a90562UL, 0xb0fc501dUL, 0x7080db8bUL, 0x8981eda1UL, 0xb1fbe362UL, 0x1c7d00e5UL, 0xbad2c39UL, 0xfd7af081UL, 0x5bbbaf6aUL, 0xa1215876UL, 0xd5a1193aUL, 0x7493abd0UL, 0x53e867UL, 0x5bee7536UL, 0x7f615caeUL, 0x943c3f08UL, 0x699c7ac7UL, 0xa07fcb0bUL, 0x99ea255cUL, 0x28967e66UL, 0x54bf180cUL, 0xf8be4aaaUL, 0xca5db996UL, 0xded7645UL, 0xfae7418dUL, 0xe368d7ddUL, 0x23d0efd3UL, 0x6f6fec8bUL, 0x8b95f0aaUL, 0xfbfaa101UL, 0x3a28700fUL, 0x6157aa83UL, 0x58c29f73UL, 0xfb62c2fcUL, 0x3c0b3560UL, 0xbf5db04eUL, 0x6c1e1118UL, 0xa1f277b5UL},
    {0x2fd3f9e7UL, 0xa801d571UL, 0x60645f9dUL, 0xf0128fe9UL, 0xcff39b73UL, 0x53301fe4UL, 0x16c2143UL, 0x2e4a1da2UL, 0x6fae40e9UL, 0x28f4c2a5UL, 0x348bc073UL, 0x20affbedUL, 0xf59bda82UL, 0xa99f752dUL, 0xb21e11a3UL, 0xb75da191UL, 0x3c66e783UL, 0x948faf37UL, 0x686ff3a0UL, 0x50f24a8fUL, 0xd3cead65UL, 0x89e54462UL, 0xc9dd1e48UL, 0x970f3199UL, 0x1a2efbcbUL, 0x1bbc9fa4UL, 0xc3bc10d6UL, 0x32d3e13eUL, 0xb6f77a2eUL, 0x37dd4f8aUL, 0xb6c4702UL, 0x5444b309UL, 0xbd1f9e47UL, 0xcbd6f3e7UL, 0xf0242d58UL, 0x2bee4fdbUL, 0xa86413f6UL, 0x71b378acUL, 0x31b37fd5UL, 0x664a36d9UL, 0x18360fa8UL, 0x24f1fd1cUL, 0xe5683755UL, 0xd2f33d02UL, 0x5c2d2c84UL, 0x62a58d57UL, 0xebbec9c2UL, 0x35ddfb59UL},
    {0x9274fc2cUL, 0xe4de3b24UL, 0x818d308bUL, 0x22ec0f2fUL, 0x689bec44UL, 0xabf9bbbcUL, 0x30e8a94dUL, 0xc4e18d27UL, 0xd70f240cUL, 0xcbca7b30UL, 0x2652dc27UL, 0x308e187aUL, 0xc68c5a52UL, 0xe70877f3UL, 0xbd528e23UL, 0x6612a8e3UL, 0x6333571aUL, 0xe332a329UL, 0x1f0a9012UL, 0xf982b55bUL, 0xc433b899UL, 0xf20b0f26UL, 0xfac281deUL, 0x3f2ea3a2UL, 0xf3ab4a97UL, 0x37bc2174UL, 0x946e74a0UL, 0xe227b265UL, 0x27cc9cfcUL, 0xed9b47aUL, 0xcbb3e984UL, 0xf58b1842UL, 0xa096a15cUL, 0xd3931781UL, 0xd19ba062UL, 0x9b8677afUL, 0xa1949042UL, 0x8655dfbaUL, 0x9b4e1a63UL, 0x431cfcb7UL, 0x40a01c3aUL, 0xed697942UL, 0x31602b20UL, 0xf4823270UL, 0x12259df2UL, 0x1878d610UL, 0x7a596bc9UL, 0x97a789bcUL},
    {0x3dd05578UL, 0xbd38ab21UL, 0x74178096UL, 0xf449b53eUL, 0xbccaa66aUL, 0x9fc288b9UL, 0xda4f3e86UL, 0x59e42cecUL, 0x89bd6812UL, 0x1533e60fUL, 0xd5d4b338UL, 0x95f86875UL, 0xb6bc86d9UL, 0xc9b49e0eUL, 0x2933f8c2UL, 0xf1a4443bUL, 0xa7bb46cfUL, 0x314ebb7aUL, 0xc6193ad6UL, 0x587fe122UL, 0x612dd551UL, 0x453d5d28UL, 0xc54c1077UL, 0x33c26473UL, 0xa41f0a58UL, 0x95abc45UL, 0xed9f3462UL, 0x2bed7a6bUL, 0x99ac468bUL, 0x4f6df75cUL, 0xa5124474UL, 0xf78a8aa7UL, 0x377ea961UL, 0xcc7071c6UL, 0xb48d2ac8UL, 0x39717e14UL, 0x48425197UL, 0x900e5085UL, 0x4ba6e3dcUL, 0xeebdb02bUL, 0x5848cfe1UL, 0xcb3b5cafUL, 0xc6ba6c71UL, 0xbc9a6a84UL, 0xb0031d0eUL, 0xff9ceb82UL, 0x7dce94caUL, 0xa75c660bUL},
};

static unsigned long f0(short a0, long a1, signed char a2);
static unsigned char f1(signed char a0, short a1, signed char a2);
static unsigned long f2(unsigned long a0, unsigned short a1, signed char a2);
static signed char f3(short a0, unsigned short a1, long a2);
static unsigned char f4(unsigned long a0, signed char a1, signed char a2);
static unsigned long f5(signed char a0, signed char a1, long a2);
static long f6(unsigned short a0, unsigned short a1, unsigned short a2);
static signed char f7(short a0, long a1, unsigned short a2);

static unsigned long f0(short a0, long a1, signed char a2)
{
    signed char v0 = (signed char)2;
    signed char v1 = (signed char)256;
    unsigned char i1, i2, i3, i4;
    return (unsigned long)(v0);
}

static unsigned char f1(signed char a0, short a1, signed char a2)
{
    short v0 = (short)7;
    signed char v1 = (signed char)0x8000U;
    unsigned char v2 = (unsigned char)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    if ((*p_u16)) {
        if (t_s16[0 & 3]) {
        } else {
        }
        p_u32 = &t_u32[0 & 3];
    } else {
    }
    if ((unsigned char)(v1) | (unsigned char)((*p_u8))) {
        if (g_s32[2]) {
        } else {
        }
    } else {
        if (v2) {
        } else {
        }
    }
    return (unsigned char)0;
}

static unsigned long f2(unsigned long a0, unsigned short a1, signed char a2)
{
    short v0 = (short)0x12345UL;
    unsigned char i1, i2, i3, i4;
    return (unsigned long)(0xffffU);
}

static signed char f3(short a0, unsigned short a1, long a2)
{
    unsigned short v0 = 0127;
    long v1 = (long)7;
    unsigned short v2 = 032767;
    signed char v3 = (signed char)0x12345UL;
    unsigned char i1, i2, i3, i4;
    g_u32[1] += (unsigned long)0;
    if (0 & 31) {
        (void)f0(t_s8[(0) & 3], t_u16[(((unsigned long)((*p_u16)) > (signed char)(a2))) & 3], 0);
    } else {
        a2 = (long)0;
    }
    return (signed char)0;
}

static unsigned char f4(unsigned long a0, signed char a1, signed char a2)
{
    unsigned char v0 = (unsigned char)7;
    unsigned char i1, i2, i3, i4;
    v0 = (unsigned char)0;
    if ((5) & 15) {
        for (i2 = 0; i2 < 4; i2++) {
        }
    } else {
    }
    for (i1 = 0; i1 < 1; i1++) {
        if (a0) {
        } else {
        }
    }
    return (unsigned char)0;
}

static unsigned long f5(signed char a0, signed char a1, long a2)
{
    unsigned char v0 = (unsigned char)128;
    unsigned short v1 = 0256;
    unsigned char v2 = (unsigned char)0x8000U;
    unsigned char v3 = (unsigned char)5;
    unsigned char i1, i2, i3, i4;
    return (unsigned long)0;
}

static long f6(unsigned short a0, unsigned short a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)256;
    unsigned char i1, i2, i3, i4;
    if (0x12345UL) {
    } else {
    }
    (*p_u8) = (unsigned char)((unsigned char)((*p_u16)) << ((0x7fffffffUL) & 7));
    if (((*p_u8)) & 31) {
        for (i2 = 0; i2 < 3; i2++) {
        }
        p_u32 = &t_u32[((*p_u32)) & 3];
    } else {
    }
    return (long)0;
}

static signed char f7(short a0, long a1, unsigned short a2)
{
    signed char v0 = (signed char)128;
    long v1 = (long)5;
    unsigned char i1, i2, i3, i4;
    v0 = (signed char)((unsigned short)((unsigned long)((a2) && (t_u8[(v0) & 3])) & (unsigned long)((a2) & 7)) >> (((unsigned char)(1 ? (a2, 4660, t_u16[(f6(3, g_s16[2], 0xdeadbeefUL)) & 3]) : (0x12345UL)) >> 0) & 15));
    v0 = (signed char)((unsigned short)((unsigned long)((*p_u8)) ^ (unsigned long)(v0)) % ((unsigned short)((unsigned char)(g_s8[0]) | 1) | 1));
    if (1 & 7) {
        if (0xffffffffUL) {
        } else {
        }
        for (i2 = 0; i2 < 5; i2++) {
            t_u32[((unsigned char)((*p_u8)) == (unsigned char)(a1)) & 3] = (unsigned long)(v0);
        }
    } else {
        for (i2 = 0; i2 < 3; i2++) {
        }
    }
    return (signed char)((((v1) ? (v0) : (v1)) && 1));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((short)fz_in[j][0], (long)fz_in[j][1], (signed char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (short)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (unsigned short)fz_in[j][7], (signed char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((short)fz_in[j][9], (unsigned short)fz_in[j][10], (long)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (signed char)fz_in[j][13], (signed char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((signed char)fz_in[j][15], (signed char)fz_in[j][16], (long)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (unsigned short)fz_in[j][19], (unsigned short)fz_in[j][20]);
        fz_emp[j * 8 + 6] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((short)fz_in[j][21], (long)fz_in[j][22], (unsigned short)fz_in[j][23]);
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

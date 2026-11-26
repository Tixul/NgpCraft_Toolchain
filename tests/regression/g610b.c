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
    {0x111f1UL, 0x7cf6UL, 0x3997UL, 0xffffeab9UL, 0x8000d224UL, 0xd311UL, 0x7fff1fd9UL, 0xd31dUL, 0x15db5UL, 0xa0ddUL, 0x2017UL, 0x6901UL, 0x7a3dUL, 0xcb5aUL, 0xedUL, 0xd7f6UL, 0x1597UL, 0xdead6d0cUL, 0x7fffe420UL, 0xc10bUL, 0x7713UL, 0x1394dUL, 0x258eUL, 0xe1dbUL},
    {0x1204UL, 0x7fff903eUL, 0x80002881UL, 0xffff682bUL, 0x10a44UL, 0x86fbUL, 0xffff0f36UL, 0x1c3d3UL, 0x1cdbcUL, 0xecd5UL, 0x8b1bUL, 0xffff231fUL, 0x800034f8UL, 0x6f85UL, 0x19f38UL, 0x66f6UL, 0x863UL, 0x17f27UL, 0x4138UL, 0xc923UL, 0xe5UL, 0x3dfcUL, 0xe6a9UL, 0x7887UL},
    {0x50ddUL, 0x94faUL, 0xc345UL, 0x5401UL, 0x6cc5UL, 0x97f1UL, 0x371aUL, 0x4b7aUL, 0x2a7eUL, 0xdead7b73UL, 0xdead97c3UL, 0x6de8UL, 0x4bfaUL, 0xffff584aUL, 0x7ee5UL, 0xffff9c46UL, 0x33d0UL, 0x18c0UL, 0x7fffa788UL, 0xdfc2UL, 0x7e6UL, 0x10cd6UL, 0x51a3UL, 0xc757UL},
    {0x7afcUL, 0x49a0UL, 0x6fa0UL, 0x9f25UL, 0x98e6UL, 0xd14aUL, 0xdeadd3c3UL, 0x210aUL, 0xffff3a09UL, 0xdead47a4UL, 0x79a2UL, 0x375cUL, 0xfb7aUL, 0x3034UL, 0x908dUL, 0xe3bdUL, 0xdffdUL, 0x17596UL, 0x2529UL, 0xe047UL, 0x750eUL, 0x17fecUL, 0x80adUL, 0x2f2bUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xe32965f3UL, 0xbef0517cUL, 0xc1f2150fUL, 0x458a7189UL, 0x80eb5c20UL, 0x7564e0a1UL, 0x334ae36eUL, 0xfb0556b0UL, 0x67187b5UL, 0x13a643a9UL, 0xaf7b518UL, 0x348b77feUL, 0xb46df9bfUL, 0x539385ccUL, 0xa8741eddUL, 0x848820eeUL, 0xe4194411UL, 0xf60faf79UL, 0xac68e569UL, 0xd881982bUL, 0x57e45004UL, 0x1f398c78UL, 0xf36d4944UL, 0xa29615dcUL, 0xfa1005eeUL, 0xa1850bafUL, 0xb0ee02b0UL, 0x5d8c1cc9UL, 0xf703049aUL, 0xc1bb3d23UL, 0xed61266UL, 0x5ed918dUL, 0x50833beeUL, 0x138671b3UL, 0xc9b3b67cUL, 0x46476eb1UL, 0xa412b83aUL, 0xf2bbf343UL, 0x51a86feeUL, 0x949b5495UL, 0x9d9f845fUL, 0xaab89927UL, 0x9592217dUL, 0x84ef048cUL, 0xd90f64f4UL, 0x3ad1d60UL, 0x7738b18dUL, 0xc5b07378UL},
    {0xf24078edUL, 0xde0e92d5UL, 0x157d1b77UL, 0xe80fced4UL, 0xecb21a43UL, 0x925cdf79UL, 0xff749798UL, 0xc10f033eUL, 0xf6181698UL, 0xe5b638edUL, 0xeb1e8924UL, 0x45731e84UL, 0x461202d9UL, 0x1f7842bdUL, 0xae647cfbUL, 0x1f74e41dUL, 0x23d7f34bUL, 0x89bd6fa3UL, 0xaf4ce672UL, 0xb1b21e69UL, 0xbd30e65bUL, 0x9f8be0aaUL, 0xe23ce514UL, 0xb19a46ceUL, 0x7aa8fad5UL, 0xd63f80dUL, 0x234afcc2UL, 0x9967137cUL, 0xbdc1b907UL, 0xa62f4724UL, 0x9b0bfd1aUL, 0x25371e31UL, 0xb12d3a78UL, 0xfb903e97UL, 0x2349011dUL, 0xb9962cecUL, 0x5d3c8c34UL, 0xd72ac1bbUL, 0x2ed9862cUL, 0xbc1debaUL, 0x36f3a9a9UL, 0xc13c1306UL, 0x8b3b5ef9UL, 0xdc6ddaf1UL, 0x6192f32eUL, 0xb2d78c2cUL, 0x93ce874eUL, 0xba5e9e47UL},
    {0xc07eb91UL, 0xb1f01e9UL, 0x7a4f0c2cUL, 0x796f597dUL, 0x301bf71fUL, 0x46fbbfa8UL, 0x7ed9837bUL, 0x28b2c57cUL, 0x2ed54682UL, 0xb76c9e82UL, 0xe45f0ce1UL, 0x8e85919cUL, 0x832f1445UL, 0x47726774UL, 0x328b7424UL, 0x79aafb6aUL, 0xf472c25dUL, 0xadd7515eUL, 0x2d333c70UL, 0xb96b187cUL, 0x8cb47428UL, 0x1fbfca84UL, 0x67b6c898UL, 0x9aa1f5c7UL, 0x6568e184UL, 0x969d8250UL, 0x5084074cUL, 0xf681e376UL, 0xd91832abUL, 0xddc6862eUL, 0x889285fcUL, 0x583130bbUL, 0x945d0142UL, 0x6b38b824UL, 0x85f04661UL, 0x693e4d6eUL, 0x54bc74aeUL, 0x55c2a22dUL, 0x3eea856aUL, 0x1ad83dd4UL, 0x148127a7UL, 0xe38c67bcUL, 0x6fd57984UL, 0x43ecb24fUL, 0xbe59db19UL, 0x976400aUL, 0x3a8eaf2dUL, 0x19904ca8UL},
    {0xca20fc85UL, 0xf34dcb52UL, 0x5ff605beUL, 0xb9466070UL, 0x81a099c1UL, 0x1c728612UL, 0x99b6e3daUL, 0x1934cdbbUL, 0xc3f76e0cUL, 0x2c630508UL, 0x29e30d3eUL, 0x5f6cdcd4UL, 0x32c9d522UL, 0x72cb8109UL, 0x3fd49164UL, 0xc7a75140UL, 0x1401c67UL, 0xa7540829UL, 0xf110976fUL, 0xca3f5af7UL, 0x2c00345UL, 0x1aa93640UL, 0x958bfd54UL, 0x88c01015UL, 0x715c4f2UL, 0x8a5efb14UL, 0xace39c48UL, 0x5174728cUL, 0x777f48cfUL, 0x40e92832UL, 0x27a950bfUL, 0x80e2e46fUL, 0xde745b3aUL, 0x8d0f87edUL, 0x2c12c51UL, 0x8c9033deUL, 0x118fb2c1UL, 0x3379d7c2UL, 0x6178a307UL, 0x882bcf0cUL, 0x7b5bd881UL, 0x348feb5UL, 0xa4028cedUL, 0xe02a5c7bUL, 0xf88b6db3UL, 0x4d39d1eeUL, 0x54ff9492UL, 0xa7c7a79cUL},
};

static short f0(short a0, unsigned short a1, unsigned short a2);
static unsigned short f2(signed char a0, signed char a1, short a2);
static long f4(unsigned long a0, unsigned short a1, unsigned short a2);

static short f0(short a0, unsigned short a1, unsigned short a2)
{
    unsigned short v0 = 02;
    unsigned char i1, i2, i3, i4;
    if (0) {
    }
    for (i1 = 0; i1 < 5; i1++) {
        v0 = (unsigned short)(~(unsigned char)(g_s16[1]));
    }
    if (1) {
        for (i2 = 0; i2 < 3; i2++) {
            (*p_u32) = (unsigned long)((unsigned long)((unsigned short)(t_s8[0 & 3]) ^ 00) >> ((g_u8[0]) & 31));
        }
    } else {
    }
    return (short)((unsigned char)((unsigned long)(a2) - (unsigned long)(v0)) < (unsigned char)((signed char)(g_u16[1]) >> 0));
}

static unsigned short f2(signed char a0, signed char a1, short a2)
{
    unsigned long v0 = (unsigned long)0xdeadbeefUL;
    unsigned short v1 = (unsigned short)0x8000U;
    unsigned char i1, i2, i3, i4;
    if (0) {
    } else {
        if ((unsigned short)(a0) % ((unsigned short)(g_s8[1]) | 1)) {
        } else {
            t_s32[(f0(t_s8[0 & 3], t_s16[0 & 3], g_u16[1])) & 3] = 01;
        }
    }
    return 00;
}

static long f4(unsigned long a0, unsigned short a1, unsigned short a2)
{
    unsigned long v2 = (unsigned long)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    t_u8[(f2(t_u32[0 & 3], 0xdeadbeefUL, t_u8[0 & 3])) & 3] += (unsigned char)(t_s32[0 & 3]);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((short)fz_in[j][0], (unsigned short)fz_in[j][1], (unsigned short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((signed char)fz_in[j][6], (signed char)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (unsigned short)fz_in[j][13], (unsigned short)fz_in[j][14]);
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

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
    {0x7a1UL, 0x7ebdUL, 0x2f58UL, 0xc46aUL, 0xb4d1UL, 0x993eUL, 0x881cUL, 0x4d1aUL, 0x80001153UL, 0xd170UL, 0xe3eaUL, 0x3016UL, 0x7fff82ecUL, 0x8000086aUL, 0x123ceUL, 0x3e10UL, 0xe5baUL, 0x3a5cUL, 0x1bb72UL, 0xdb3cUL, 0xe6ccUL, 0xffffd7f5UL, 0xa5f0UL, 0x15e23UL},
    {0x14e7UL, 0x80001c6dUL, 0x8b8eUL, 0x9567UL, 0x3ef0UL, 0x7fff5230UL, 0xffff95fdUL, 0xffffe802UL, 0x494aUL, 0x904bUL, 0x8098UL, 0x6d9UL, 0x5c57UL, 0x9a44UL, 0x1a537UL, 0x1fc7aUL, 0x1952cUL, 0xa873UL, 0xd4ceUL, 0x6d29UL, 0xc1f7UL, 0x80005e5aUL, 0xf204UL, 0x11279UL},
    {0x6111UL, 0xb091UL, 0x1bc9dUL, 0xa9edUL, 0x81a3UL, 0x5252UL, 0xd1cUL, 0x38c4UL, 0x2cfbUL, 0x7fff984eUL, 0xa0bbUL, 0xa00dUL, 0x800093cfUL, 0x4688UL, 0x2be6UL, 0xdeadbaecUL, 0xa42bUL, 0x4aecUL, 0x193aUL, 0x8d6cUL, 0xb34eUL, 0x19d9bUL, 0xfe7eUL, 0x2752UL},
    {0x9d90UL, 0xd55cUL, 0xb8e9UL, 0x7fffc9caUL, 0x6b6eUL, 0xcc49UL, 0xffff54f1UL, 0xf4f5UL, 0x8818UL, 0x62a8UL, 0x3aa2UL, 0x1ddebUL, 0xca9bUL, 0xcb97UL, 0x6459UL, 0xc092UL, 0x5504UL, 0x7fff0384UL, 0xffb4UL, 0x7fff8a33UL, 0xb1fdUL, 0x5fd4UL, 0x6cf9UL, 0x3eccUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xecc1a707UL, 0x2742df32UL, 0x5dccbfdbUL, 0x79645cfeUL, 0x838def6dUL, 0x59a67d31UL, 0x83f311afUL, 0x7b98ab76UL, 0xdf9cb7cUL, 0x27f1c763UL, 0xca9c320fUL, 0x78c16f60UL, 0x235ea8bbUL, 0x1a66d305UL, 0xed701b06UL, 0x7f14061dUL, 0x3d30b628UL, 0xeb06fdbcUL, 0xfa635c7dUL, 0x607e3d95UL, 0x9d946181UL, 0x682b12d0UL, 0x640516e7UL, 0x1f4cb6a7UL, 0x1de9ff58UL, 0xe96f6a22UL, 0xceb96400UL, 0x4ccd49bfUL, 0x37056c97UL, 0x6889f62bUL, 0xbf82410aUL, 0x41b43b1bUL, 0x6d0b73d2UL, 0x898caa98UL, 0x3351f822UL, 0x16bb72deUL, 0x6ecf14a7UL, 0x3188bce7UL, 0xd03a21deUL, 0x44f5fd80UL, 0x4e7b2ae2UL, 0x674fa235UL, 0x3c4a61c4UL, 0xcc0e5087UL, 0xa5717eebUL, 0x59667804UL, 0xbccabdd7UL, 0xa83eb175UL},
    {0xd938da89UL, 0x5ba6b7f5UL, 0xad308d9aUL, 0x8b1e32e8UL, 0x4c9f29eeUL, 0x5ca04f3dUL, 0x887c981dUL, 0xf6c4ff84UL, 0x98852415UL, 0x771d5047UL, 0x1231d604UL, 0x3dded5fbUL, 0x23400e40UL, 0x784c9ae2UL, 0xb6d478b1UL, 0x1c36fad4UL, 0x5c3c183UL, 0x12f933b5UL, 0x38bbecdcUL, 0x3a9c715cUL, 0xdeb99b8aUL, 0x4a879f99UL, 0x58e5c279UL, 0x8315d792UL, 0x9f6baa2aUL, 0xbe79e51UL, 0x79664e6bUL, 0xca7df12aUL, 0x8b5d23a4UL, 0xcd70ce30UL, 0x496f7de3UL, 0x909c1f2aUL, 0x86f00196UL, 0x1cb62ddbUL, 0xec61abd5UL, 0xf0a11d36UL, 0xaec9d2aaUL, 0x82890f07UL, 0x52be41e4UL, 0x656a0d15UL, 0x29314b46UL, 0x88627a8aUL, 0x66d0c821UL, 0xa55a9e20UL, 0x403fbe82UL, 0xa27e0299UL, 0x7402d9a9UL, 0x85ca654cUL},
    {0xa9745c7dUL, 0x8348fa17UL, 0x57cafd31UL, 0xdf1d53b3UL, 0x1d375e3eUL, 0x42b2bddcUL, 0x3a5ddeebUL, 0xa9426dffUL, 0x6e175d3cUL, 0x3b3b4fd9UL, 0xc2e00fa9UL, 0x8eb59ac6UL, 0x7e8c8f5UL, 0x69dd5cfUL, 0x66b84ff1UL, 0x59599837UL, 0xab8aeceUL, 0xadbc253cUL, 0x6625643dUL, 0x7094dfceUL, 0xb0be26e0UL, 0x81b7fd08UL, 0x894916a5UL, 0xe0e08a2fUL, 0x7eed20dfUL, 0xb17e4fcaUL, 0xdb847097UL, 0x502eb048UL, 0xfd26df5UL, 0x50acc15UL, 0x7dc3fc52UL, 0xa32f44edUL, 0x74a74f58UL, 0xcb88b1dUL, 0x61ae791bUL, 0x8ff87059UL, 0x70ff4e0aUL, 0x37fcf8f3UL, 0x36e49b28UL, 0x74cf951UL, 0xd3e0b147UL, 0xa71aa732UL, 0x2706431cUL, 0x538d7884UL, 0xd7217740UL, 0x1ed63a35UL, 0xef4746e8UL, 0x63ca03e7UL},
    {0xb4ad2ed9UL, 0x33887d0eUL, 0x1d4f8838UL, 0x81607cc2UL, 0x4b27cd0cUL, 0xe188736cUL, 0x6a36143fUL, 0x28ddfe49UL, 0x26bb61c9UL, 0x61ec543bUL, 0xfb74fcc3UL, 0x21f6a05bUL, 0x4725c415UL, 0x7cabb532UL, 0x643e83f6UL, 0xfb95986UL, 0x698dd706UL, 0x32b47c92UL, 0x28897e35UL, 0x845769f1UL, 0x923c6b66UL, 0x6d6127d6UL, 0x65b3438bUL, 0x4b998a9bUL, 0xa99a9e5cUL, 0x1a1e6eddUL, 0x707b1f4cUL, 0xc5c4e6b3UL, 0xa76cb9d9UL, 0xb7e21577UL, 0xdea5d876UL, 0xbd22259aUL, 0xd1b4a2d2UL, 0xb3786be1UL, 0xef6642a1UL, 0xa76509ddUL, 0xd7dc2546UL, 0xb003f3d1UL, 0x11ae2524UL, 0x467deb58UL, 0x9b3892c5UL, 0xfba655aUL, 0x92eb7156UL, 0x57139aa8UL, 0x9b66b621UL, 0x3200c3b5UL, 0xc884de4dUL, 0x9d35939cUL},
};

static long f5(long a0, unsigned short a1, signed char a2);

static long f5(long a0, unsigned short a1, signed char a2)
{
    short v0 = 05;
    unsigned char i1, i2, i3, i4;
    v0 = (short)((unsigned char)((long)(g_s8[0]) > 00) > (signed char)(0xffffffffUL));
    (*p_u32) = (unsigned long)(v0);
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
        fz_res[j * 8 + 5] = (unsigned long)f5((long)fz_in[j][15], (unsigned short)fz_in[j][16], (signed char)fz_in[j][17]);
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

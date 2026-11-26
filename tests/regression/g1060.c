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
    {0x18dbeUL, 0x2e01UL, 0x7fff12a4UL, 0x14bcUL, 0xfb1dUL, 0xffffe066UL, 0x307UL, 0xf816UL, 0xf4f2UL, 0xffffc1caUL, 0x77c2UL, 0xdead3a12UL, 0x9eb8UL, 0x12352UL, 0x106aUL, 0x135c2UL, 0x59adUL, 0x253eUL, 0xd34bUL, 0xdead8703UL, 0xc4dbUL, 0x388cUL, 0x2e89UL, 0x749bUL},
    {0x5ee9UL, 0x1dadUL, 0x800099ceUL, 0x9c1bUL, 0x7fff35b4UL, 0x5420UL, 0xc2a3UL, 0x6047UL, 0x27d5UL, 0xdeadab7aUL, 0x21d5UL, 0xffff0b8bUL, 0xf2bUL, 0x80005951UL, 0xcd59UL, 0xffff348eUL, 0x19649UL, 0x80002620UL, 0x2992UL, 0xb4e2UL, 0xdeb9UL, 0xdbabUL, 0xffffd94bUL, 0x2006UL},
    {0x6e1dUL, 0x165d2UL, 0x1f963UL, 0x80001c91UL, 0xffff1945UL, 0x5b2eUL, 0xa94fUL, 0x74a1UL, 0xffffd8ebUL, 0xc5a6UL, 0xb443UL, 0x7c53UL, 0x345dUL, 0x7fffd025UL, 0xdeadc581UL, 0x4968UL, 0x73aaUL, 0x1477UL, 0xdead5451UL, 0xd028UL, 0x897fUL, 0xffff9f3cUL, 0xf170UL, 0xe110UL},
    {0x818UL, 0x8c8fUL, 0x836aUL, 0x619dUL, 0xc333UL, 0xee81UL, 0xb1ccUL, 0x7fff7ae7UL, 0x43aeUL, 0xffff0ff1UL, 0x7fff535dUL, 0xf399UL, 0x8000ecb9UL, 0xb01UL, 0x3b31UL, 0x6edfUL, 0x80001ccbUL, 0xffff38d9UL, 0x593eUL, 0xdead0abdUL, 0x8000e3feUL, 0x3143UL, 0x767UL, 0x7fffd97bUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x7a4109cbUL, 0x5f7aaef1UL, 0xd89b02c1UL, 0xbbe33291UL, 0xbebbbdd4UL, 0x9ad0929eUL, 0xbce7d4f9UL, 0xa257cb45UL, 0xca14ac8cUL, 0x2b2ecee2UL, 0xf69c2e5fUL, 0xcdece844UL, 0xe546b7dfUL, 0x8f78edc5UL, 0x59ff6425UL, 0xcaf507aeUL, 0xfe6cd742UL, 0xab8b67fcUL, 0x411e51deUL, 0x5761c80aUL, 0x8fda4947UL, 0x8426d245UL, 0xc29d16aaUL, 0xe978a098UL, 0x9c82f017UL, 0x326746ebUL, 0x702dd444UL, 0xb59622e2UL, 0x4668e112UL, 0x8d3110b6UL, 0x7351601aUL, 0x4c684ad5UL, 0xfbb1dd87UL, 0xf128e3b2UL, 0x606e7b88UL, 0x2cdf27f2UL, 0x6f4f3c49UL, 0x99c5c93eUL, 0x8cf893f5UL, 0x8cd9f081UL, 0x43e6e1b2UL, 0x3c5df1b2UL, 0x7fbc9c56UL, 0xace15f09UL, 0xed09bbddUL, 0x506b1cebUL, 0x15188031UL, 0xc855a3b9UL},
    {0x8cd93f72UL, 0xf1a7a45bUL, 0x42d85a0bUL, 0x9783a9c7UL, 0x7dc30fdfUL, 0xe58e6f16UL, 0x40d930eUL, 0x4902daaUL, 0x621821d4UL, 0xad1ff4f8UL, 0xf71054abUL, 0x2b6c3124UL, 0x5e5acd8eUL, 0xf1a0bc7aUL, 0x56bc195dUL, 0xf3de87bdUL, 0xb1b33383UL, 0xbac6585eUL, 0x41315e56UL, 0x94af703bUL, 0x1d3f8418UL, 0xa28dbd95UL, 0xd5d8e571UL, 0x299169deUL, 0x2472d905UL, 0xc30a757cUL, 0x3e14f49dUL, 0x91762e4eUL, 0x831e1176UL, 0x9ec769a8UL, 0x48d2a175UL, 0x4aa286ddUL, 0x546a25b0UL, 0x11095b32UL, 0x113f593eUL, 0xab76c223UL, 0xc5085d30UL, 0x4e575d26UL, 0x79e1901UL, 0x13603824UL, 0xf4079c7aUL, 0xf3b4596cUL, 0xb1dadd47UL, 0x868954acUL, 0x73a27e21UL, 0xcfc5860UL, 0xb8072693UL, 0xb2c664a2UL},
    {0xfd08a296UL, 0xf6b36df6UL, 0xffd91e95UL, 0x8cad1140UL, 0xb52c4ae1UL, 0x8611da8aUL, 0x1b6dbb80UL, 0xea3a3814UL, 0xcf5818e8UL, 0x20b39a3dUL, 0xf6241c05UL, 0x720d32cdUL, 0x514711faUL, 0x113ecec0UL, 0x77484e09UL, 0xb067838bUL, 0xbbb7d08dUL, 0x329af4d3UL, 0x64bb623bUL, 0x85b10455UL, 0x21594c83UL, 0x45058735UL, 0xdda517f2UL, 0xef76e363UL, 0x1fc9f592UL, 0xd2281eb5UL, 0x68035840UL, 0xd1da5ba6UL, 0x9323898dUL, 0x65326463UL, 0x911d4f4cUL, 0xecfef2f2UL, 0x9e75146dUL, 0x3f7bac98UL, 0xcee999a0UL, 0xcaac4ac0UL, 0x722b3ddcUL, 0xd4e4dcb7UL, 0xac605ee8UL, 0xd8d9edcUL, 0xf2b78a0cUL, 0xfbb4821aUL, 0x8f692bd7UL, 0xe72626f7UL, 0x2cd437e9UL, 0x8cce9ec9UL, 0x628399a6UL, 0xfd007241UL},
    {0xf4bfeb89UL, 0x67289524UL, 0xcc365675UL, 0x481c0956UL, 0xd4049662UL, 0x679c4d27UL, 0x4b5af0a0UL, 0x99113858UL, 0xf29b0cdeUL, 0xae7c92cdUL, 0x9f34eb45UL, 0xe3eced34UL, 0xca67dc10UL, 0xd430f6fcUL, 0x6a7ad324UL, 0xabf4fd2aUL, 0x1e93a1dfUL, 0x2dffe9d5UL, 0x26a7e222UL, 0x319ce4d9UL, 0x4a44cf83UL, 0x9924f5cdUL, 0x333f12efUL, 0x5a9a2e4dUL, 0x4851012UL, 0xf36ba336UL, 0x1f75dac9UL, 0x3347a04eUL, 0x4cad7250UL, 0x1d27bcc2UL, 0xa3c819aUL, 0x6b04333bUL, 0x43741e2UL, 0x21defefbUL, 0x73da7a27UL, 0x7263e0f0UL, 0xdd2d60b6UL, 0x50e8cafUL, 0xeb5aa2c7UL, 0x892a725fUL, 0xc776ebd9UL, 0x416d5106UL, 0xc43a34dcUL, 0x468d8894UL, 0xf58de018UL, 0x2b657888UL, 0x26f561d3UL, 0x54ea60a5UL},
};

static signed char f3(signed char a0, unsigned long a1, short a2);
static unsigned short f5(unsigned long a0, long a1, signed char a2);

static signed char f3(signed char a0, unsigned long a1, short a2)
{
    unsigned char i1, i2, i3, i4;
    if (0) {
    } else {
        g_s8[1] = (signed char)((long)(1 ? (t_s32[0 & 3]) : ((unsigned char)(g_s32[1]) << 0)) >> (((unsigned long)(g_s8[0]) ^ (unsigned long)(a2)) & 31));
    }
    return 00;
}

static unsigned short f5(unsigned long a0, long a1, signed char a2)
{
    unsigned long v0 = (unsigned long)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
        if (t_u16[0 & 3]) {
            g_s16[3] = (short)(f3(0xffffffffUL, t_s8[0 & 3], a2));
        } else {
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
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (unsigned long)fz_in[j][10], (short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((unsigned long)fz_in[j][15], (long)fz_in[j][16], (signed char)fz_in[j][17]);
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

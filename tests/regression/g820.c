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
    {0x1184UL, 0x333UL, 0xbcecUL, 0x164dUL, 0x7fff1a38UL, 0xe8d5UL, 0x980UL, 0x5b61UL, 0x6cf7UL, 0x4619UL, 0x3af5UL, 0x7fffaf3dUL, 0x181e4UL, 0xa631UL, 0x5f09UL, 0x800031a6UL, 0x35e1UL, 0xb608UL, 0x7fff7a97UL, 0x38c1UL, 0xecf8UL, 0x97fcUL, 0xdeaddc0eUL, 0x24f6UL},
    {0x598dUL, 0x9f93UL, 0xdead7e85UL, 0x977fUL, 0xffff55a0UL, 0x142c0UL, 0x3c34UL, 0xf16aUL, 0x6046UL, 0x165b7UL, 0xddf5UL, 0xc8bbUL, 0xad99UL, 0x66dUL, 0x3505UL, 0xa6a8UL, 0xe59cUL, 0x2166UL, 0x5241UL, 0x2d81UL, 0xb036UL, 0x569eUL, 0x6f12UL, 0x1510UL},
    {0xa5edUL, 0xed63UL, 0xdead8b17UL, 0xd294UL, 0x2681UL, 0x77a6UL, 0x16a91UL, 0x9979UL, 0x1a0e5UL, 0x7fff61c3UL, 0x1c898UL, 0x377fUL, 0x7fffa6c7UL, 0x8decUL, 0x9ddaUL, 0x7fff99a2UL, 0x989fUL, 0x757aUL, 0xdeadd5faUL, 0x1a21UL, 0xffff62f6UL, 0xdead7f30UL, 0x8faUL, 0x6101UL},
    {0x80007178UL, 0x565aUL, 0x2790UL, 0x412bUL, 0x8000e749UL, 0x8af4UL, 0x1514cUL, 0xd530UL, 0xa7c7UL, 0x2bfcUL, 0xdfc7UL, 0x18058UL, 0x11258UL, 0x5acdUL, 0x6764UL, 0xf22aUL, 0xc3f0UL, 0x4ec5UL, 0x7fffa68eUL, 0x306fUL, 0xaaafUL, 0x32fcUL, 0x7fff2972UL, 0x4c42UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x3ad844a7UL, 0xc8e5b874UL, 0x415f19f6UL, 0x5eaae196UL, 0x275b1f06UL, 0xb3057c11UL, 0x6fd71d67UL, 0xdf166cd0UL, 0x289faf41UL, 0x3346a4d5UL, 0xc1d44702UL, 0xa7e8008eUL, 0xcc147890UL, 0x202ead08UL, 0xf761dfdeUL, 0x9c291f07UL, 0x3a6c346bUL, 0x77b10a82UL, 0x88858d75UL, 0xb30d188UL, 0x69e4e8bdUL, 0x6d971a2cUL, 0xfc924785UL, 0xb64edad1UL, 0x281fce85UL, 0x94a9adeeUL, 0x963cee3aUL, 0x2e709b6dUL, 0xc09ed37bUL, 0xd5a7ce99UL, 0x64f05c1eUL, 0xb930bbdeUL, 0x237108aaUL, 0x5a576fb5UL, 0x31dacb25UL, 0x5f0302d7UL, 0xa154a8d5UL, 0x7351c852UL, 0x92663399UL, 0xb0851a97UL, 0xeccae1baUL, 0xc2db475fUL, 0xe251a4a3UL, 0xaa1f7ac3UL, 0xbdd17ddbUL, 0xadc451daUL, 0x47f57e6dUL, 0xae067be9UL},
    {0xda8c0270UL, 0x7d549024UL, 0xc70970bdUL, 0xbe01b6ccUL, 0x68c37e63UL, 0x421fbbf5UL, 0xc87f99b6UL, 0x1720d3a0UL, 0xb6baf336UL, 0xb83fc6UL, 0xb03c3a0dUL, 0x48540d25UL, 0x975229f7UL, 0xadd96ee2UL, 0x241476c4UL, 0x3bbee8e5UL, 0xdd9ca3ffUL, 0x8b90c877UL, 0xa4d84fc2UL, 0x224a44dbUL, 0x5c52c99dUL, 0x20a114e9UL, 0x6b1b4a68UL, 0x54076ed3UL, 0xfdb12b5eUL, 0xc4388ef0UL, 0x53fe0a64UL, 0x2b4d44abUL, 0x37d131c5UL, 0x859141d3UL, 0xcd872824UL, 0xa1198a8bUL, 0x93f6b2b6UL, 0x7bac2c67UL, 0xb94de43UL, 0xac61297fUL, 0xd6de4033UL, 0x55535701UL, 0xde56187UL, 0x9c0cad55UL, 0xb741eaceUL, 0x27595063UL, 0xc2a79e93UL, 0x5637dbe0UL, 0x322f8565UL, 0x538e4f03UL, 0x26581a1bUL, 0x3ca85efdUL},
    {0xa3ab2f44UL, 0xe4f0a951UL, 0xbbd7d68UL, 0x85ecc4dfUL, 0x3de74f64UL, 0x15884ca9UL, 0x42c63772UL, 0xafa9c76dUL, 0xc78bbf88UL, 0x962b3df2UL, 0xd2d4294cUL, 0x9af86d74UL, 0xafc7cbf8UL, 0x80d0f087UL, 0xfa2976e5UL, 0xa35f1de2UL, 0x67b35095UL, 0xe770b0efUL, 0x43211678UL, 0x414ee512UL, 0x12657c79UL, 0xeb775ef7UL, 0xa3f31637UL, 0x1143879fUL, 0xa8621370UL, 0x2b5c8466UL, 0x598a753eUL, 0xe784486UL, 0x8c815ec5UL, 0xc8cca589UL, 0xcbf0059cUL, 0x503200f7UL, 0x276f5f38UL, 0x1d86ed34UL, 0x455dd2abUL, 0xbf03ce1bUL, 0xe113fdeaUL, 0x8201ab70UL, 0xafb2b817UL, 0x56cf9e3aUL, 0x32006670UL, 0x826d042fUL, 0x7a34f363UL, 0x81aacb22UL, 0xcc1ff947UL, 0x5bc2ee74UL, 0x925eb9f2UL, 0xcf18ac4eUL},
    {0x3c4c472UL, 0x344f15f4UL, 0xafb024b4UL, 0xbbf0641cUL, 0x1455964fUL, 0x5979b450UL, 0xf7d7f3f6UL, 0x14018948UL, 0xea221e81UL, 0x41b1dcb2UL, 0xbc9f4a8bUL, 0xa5443861UL, 0x99d27cdbUL, 0x5b58048cUL, 0x34b1c76fUL, 0x4a6f68a9UL, 0xc93e3618UL, 0xc9bfe506UL, 0x5d517490UL, 0xc2e1295cUL, 0x3e70834bUL, 0x558e288eUL, 0xa23a91e1UL, 0x6a9e762dUL, 0xfb380b85UL, 0x9ae7fa1cUL, 0x178b2ca1UL, 0xe7d3ada3UL, 0x12ad1710UL, 0xd80acc4cUL, 0x9c9ea545UL, 0x983cecb0UL, 0x6b7934c0UL, 0x9f50b8c9UL, 0x12d8dcf8UL, 0xc421a431UL, 0x419dc5d1UL, 0x845ae012UL, 0xdde8276dUL, 0xb886f31UL, 0x9b5bd6faUL, 0x78135377UL, 0x17736ed5UL, 0xd5511efcUL, 0x592a16eUL, 0xc3b839d2UL, 0xeebf2ba1UL, 0x8c893aa6UL},
};

static short f6(unsigned short a0, unsigned char a1, long a2);

static short f6(unsigned short a0, unsigned char a1, long a2)
{
    long v0 = (long)0xdeadbeefUL;
    short v1 = 032767;
    unsigned char i1, i2, i3, i4;
    if (0xffffU) {
        for (i2 = 0; i2 < 5; i2++) {
            a0 = (unsigned short)((long)(0xffffU) < (signed char)(0, v1, 0));
        }
        t_u32[(a0) & 3] = (unsigned long)(0);
    } else {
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
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned short)fz_in[j][18], (unsigned char)fz_in[j][19], (long)fz_in[j][20]);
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

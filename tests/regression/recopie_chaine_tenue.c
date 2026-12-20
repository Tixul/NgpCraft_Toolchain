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
    {0xeb41UL, 0xbdfcUL, 0xde3dUL, 0xc5e2UL, 0xb067UL, 0x90f4UL, 0x61baUL, 0xb52cUL, 0x80002e07UL, 0x8375UL, 0xf523UL, 0x97c5UL, 0x150c4UL, 0x1191UL, 0x85ddUL, 0x3195UL, 0x21aUL, 0x20c6UL, 0xffff8bf7UL, 0x682UL, 0x2752UL, 0xe882UL, 0x7be0UL, 0x12843UL},
    {0xce99UL, 0xdead2567UL, 0xf250UL, 0xce33UL, 0xffffee47UL, 0xb1aUL, 0xacc4UL, 0xee1aUL, 0xd0UL, 0xdd37UL, 0xdead1b27UL, 0x9461UL, 0x24ceUL, 0x5981UL, 0x97a7UL, 0xbca5UL, 0x7ffff7abUL, 0xffffe0a2UL, 0x1064dUL, 0x9464UL, 0x31aeUL, 0xd2ffUL, 0x18f3UL, 0x7fff194eUL},
    {0x8169UL, 0x17c28UL, 0x9e96UL, 0xa115UL, 0xcfcaUL, 0xad91UL, 0xb286UL, 0x98ecUL, 0xffff4da1UL, 0x7305UL, 0xcdc7UL, 0x42cfUL, 0xa303UL, 0xb7fcUL, 0xf81cUL, 0x80009009UL, 0xc5cdUL, 0xdead71e0UL, 0xdbafUL, 0x80005ff2UL, 0x1083bUL, 0x80008a2dUL, 0xb767UL, 0x270dUL},
    {0x800025faUL, 0x8748UL, 0x1ea66UL, 0xbc2UL, 0x1b252UL, 0x8000cf36UL, 0x6605UL, 0x45ccUL, 0xd80dUL, 0x8000d2a9UL, 0x4db0UL, 0x7fff4bd6UL, 0x1e4ddUL, 0x2693UL, 0xffff36b7UL, 0x4ec3UL, 0x71fdUL, 0x7dc1UL, 0x8000d033UL, 0xffff6753UL, 0xba5eUL, 0x17fd9UL, 0x1aca2UL, 0x2335UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x4c65efabUL, 0x401c8977UL, 0x3dc0443UL, 0xfb82a2b5UL, 0xe0b81095UL, 0x5d48e72aUL, 0x556cbeeUL, 0xdf2d97fUL, 0x9e6434a6UL, 0x7ce25768UL, 0x22d191e6UL, 0xeb581e31UL, 0x32eeb6baUL, 0xe00f6a66UL, 0xb7eac7e7UL, 0xb5e7d46cUL, 0x6932d18dUL, 0x99d45976UL, 0x5d9a14b7UL, 0xb6e76464UL, 0x3ed9b5feUL, 0xd92904adUL, 0x18b7aa99UL, 0xd2cfd3f4UL, 0xee17f023UL, 0x7f4ac613UL, 0x7b516139UL, 0x7f8f6b33UL, 0x274fec48UL, 0xe4184897UL, 0x4cfc93efUL, 0x6ffdffdfUL, 0xfdb38b2bUL, 0xf6fc1889UL, 0x1e13b25aUL, 0x994eae38UL, 0x7c2459d5UL, 0xb5a5516eUL, 0xd9e6da4eUL, 0xd49ab217UL, 0xd832e067UL, 0x5d5d2b1eUL, 0xd297a864UL, 0x8af8c34eUL, 0x99456832UL, 0xfbef96f1UL, 0xffd41098UL, 0x29ece336UL},
    {0x96101497UL, 0x4a3cdb00UL, 0xe18a9eb2UL, 0xd5fdf753UL, 0xff04cc7fUL, 0x6baf1bcdUL, 0x67debbdaUL, 0x152888e8UL, 0xada6218dUL, 0x3466fccbUL, 0x2e1d5769UL, 0x5c2d0e03UL, 0x244fc8beUL, 0xf0e7024cUL, 0x348a5f4cUL, 0x4c4bca1cUL, 0x72760cb0UL, 0xce90e395UL, 0x2df6fc67UL, 0xea330332UL, 0x5d587d28UL, 0x7831e3c5UL, 0x33f2b91cUL, 0xcb226bc2UL, 0xb4db7c41UL, 0x2ee3aa2cUL, 0x835db691UL, 0xc72eba14UL, 0x88567752UL, 0xb0cb2addUL, 0x800855eUL, 0x2745d9feUL, 0xc65a12b0UL, 0x1782916eUL, 0x9aa0f7f6UL, 0xaad048beUL, 0xa68cd80UL, 0x21d148fcUL, 0x1858444bUL, 0xc53e7316UL, 0xf6c0c30eUL, 0x5123088eUL, 0x40de43c9UL, 0xf068a77aUL, 0xe1b28027UL, 0x53696b41UL, 0x1992854bUL, 0x96f531b7UL},
    {0x96d404adUL, 0xfd325447UL, 0x6e2b314bUL, 0xbeb16a7dUL, 0x19c4e0d4UL, 0x69ba2479UL, 0x715f9ca1UL, 0xbae3c73fUL, 0xc2d55e64UL, 0x442001f0UL, 0x57306d40UL, 0x7a7479efUL, 0xfd7b0e72UL, 0x79a3a6c1UL, 0x1d5ecab6UL, 0xf0ee7a9fUL, 0x1474a82cUL, 0xca2a6246UL, 0xb5e8b6d8UL, 0x321b0126UL, 0xd1814ac9UL, 0x7234516cUL, 0x2523a8b3UL, 0x41be5156UL, 0xed565c6cUL, 0xf99d5eafUL, 0xb27f48abUL, 0x678fbafUL, 0x58cdc035UL, 0xf1f2d1c8UL, 0x9cc240ebUL, 0x1cb3b626UL, 0x3b18b9baUL, 0x128b12bfUL, 0x1be7a191UL, 0x8650c178UL, 0x3c13776aUL, 0x3deaa3a9UL, 0x517d801bUL, 0x75b58e07UL, 0xd29766f9UL, 0x8e3ef092UL, 0xdc3c3365UL, 0xb3aa58fUL, 0xc446e00bUL, 0x24d23813UL, 0x2fc905c2UL, 0x22bd294eUL},
    {0xd63144f9UL, 0xaaa98672UL, 0x8a6a5926UL, 0x76fc03eeUL, 0x6ea99256UL, 0xfb8e97cbUL, 0x24dbb451UL, 0xca45db8cUL, 0x6004822bUL, 0xcfcd3dbdUL, 0xb5f30d7eUL, 0xaa3bdb94UL, 0xcb37154cUL, 0x85e87b30UL, 0x7cc036b0UL, 0xcdd21a61UL, 0x7f1826b7UL, 0xf637d9e2UL, 0xa1b9c8c1UL, 0xb7bc2a07UL, 0x4e46f999UL, 0xaa2d53fUL, 0x215ac4a3UL, 0x7b5f73ccUL, 0x44918a6eUL, 0xdeb6e44cUL, 0xc556a0b7UL, 0x57bbfc56UL, 0x939caa96UL, 0x384d5dd6UL, 0xb51f703dUL, 0xe7565098UL, 0x7d0993bdUL, 0x420d79a2UL, 0x3e02c766UL, 0x4797340UL, 0x9b50d0baUL, 0x6d71ab0fUL, 0xe1c7b452UL, 0xc5e4c723UL, 0x88b28a47UL, 0xff292bd5UL, 0x76ea992eUL, 0x8ad620c2UL, 0xc194e645UL, 0x341c5942UL, 0xd5c5959UL, 0x84919e0UL},
};

static long f0(unsigned long a0, long a1, long a2);
static signed char f1(unsigned long a0, long a1, unsigned char a2);
static unsigned long f2(unsigned char a0, unsigned short a1, long a2);
static short f3(unsigned short a0, unsigned short a1, signed char a2);

static long f0(unsigned long a0, long a1, long a2)
{
    unsigned char i1, i2, i3, i4;
    return (long)0;
}

static signed char f1(unsigned long a0, long a1, unsigned char a2)
{
    unsigned char i1, i2, i3, i4;
    return (signed char)0;
}

static unsigned long f2(unsigned char a0, unsigned short a1, long a2)
{
    unsigned short v0 = (unsigned short)0x12345UL;
    unsigned char v1 = (unsigned char)0xffffU;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static short f3(unsigned short a0, unsigned short a1, signed char a2)
{
    short v0 = (short)0x8000U;
    unsigned long v1 = 05;
    long v2 = 01;
    unsigned char i1, i2, i3, i4;
    a2 = (signed char)(((unsigned long)0 ^ (unsigned long)(v2)) & 31);
    for (i1 = 0; i1 < 2; i1++) {
        if ((unsigned char)(a2) & (unsigned char)0) {
            a1 = (unsigned short)((unsigned long)(a0) - 00);
        } else {
            t_s16[(f2(t_s16[0 & 3], 0xffffU, 0)) & 3] = (short)(f0(((unsigned char)((unsigned char)(*p_u16) - (unsigned char)((long)(t_s16[(g_u8[2]) & 3]) <= (unsigned long)(a2))) | (unsigned char)(t_s8[((unsigned long)(v0) << 0) & 3])), 0, 0));
        }
        if (v1) {
        } else {
        }
        if (v2) {
            a1 = (unsigned short)(f1(0, 0, 0xffffffffUL));
        } else {
        }
    }
    if (1 & 31) {
        a2 = (signed char)((unsigned char)a2 + (unsigned char)(*p_u32));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (long)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned long)fz_in[j][3], (long)fz_in[j][4], (unsigned char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (unsigned short)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned short)fz_in[j][9], (unsigned short)fz_in[j][10], (signed char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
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

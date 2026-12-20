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
    {0x4fa4UL, 0xdeadd6b0UL, 0x7ce0UL, 0x890bUL, 0xd3acUL, 0xdbc0UL, 0x6022UL, 0x8000d077UL, 0xbea6UL, 0xa433UL, 0x7139UL, 0xc585UL, 0xe17UL, 0xfbfdUL, 0x27ffUL, 0x80000fc7UL, 0xffff069dUL, 0x1aa51UL, 0x2dfcUL, 0xffff7cc3UL, 0xa57cUL, 0x7fff78f6UL, 0xd327UL, 0xdead9f3bUL},
    {0x7fffa8fcUL, 0x855fUL, 0x5ba2UL, 0x1d74UL, 0xe9c8UL, 0x398cUL, 0x3b8UL, 0x9f11UL, 0xf6a9UL, 0x69deUL, 0xed91UL, 0x80008a40UL, 0x103e9UL, 0x3a32UL, 0x1950UL, 0xfdd3UL, 0x87f3UL, 0x767bUL, 0x8000543bUL, 0x7fff937bUL, 0xc082UL, 0x1a130UL, 0xce4UL, 0x5f38UL},
    {0x4ef7UL, 0x2cfaUL, 0x5965UL, 0x332bUL, 0x80007b80UL, 0x90ecUL, 0x50fUL, 0xae2UL, 0x1ed9aUL, 0xbc3UL, 0x126fUL, 0x94e9UL, 0x476dUL, 0xd204UL, 0xdcb8UL, 0x1596UL, 0xfdb1UL, 0x75a2UL, 0xffff99b8UL, 0xd573UL, 0xdeadd7bcUL, 0x7821UL, 0xe849UL, 0x4a48UL},
    {0xcc76UL, 0xb4e4UL, 0xc321UL, 0x121efUL, 0xa029UL, 0x7fff34b2UL, 0x242aUL, 0xc779UL, 0x6ac4UL, 0x86d5UL, 0x33feUL, 0x72a1UL, 0x169d2UL, 0x800UL, 0xea66UL, 0x107c6UL, 0x764cUL, 0xcb12UL, 0x1b5UL, 0x1d8cUL, 0xffff2237UL, 0x7fff0576UL, 0xb6ebUL, 0x1b75UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x742e1c2cUL, 0x29afbe01UL, 0xa8596229UL, 0x92ec051bUL, 0x2a6cc838UL, 0x507c16c3UL, 0x47d93617UL, 0x21e4b463UL, 0x32d92fc2UL, 0x74611f0eUL, 0x21443ef5UL, 0x30a53ffdUL, 0x77e431f7UL, 0x3046818aUL, 0x54759692UL, 0xf4933f94UL, 0x329bd69cUL, 0x2d1c6ae3UL, 0x4f05f06bUL, 0x8bf8dcd4UL, 0xaea4e932UL, 0xcacdcbafUL, 0x66954c44UL, 0xd91b2c26UL, 0x4ec79ea5UL, 0x919d002cUL, 0x9bea28caUL, 0x64eba4b2UL, 0x3660b0a3UL, 0x1e3ee9b6UL, 0x107fddeaUL, 0x2437226bUL, 0x5297c02fUL, 0x6f7f2d0cUL, 0xf0ee542bUL, 0x44d4dffeUL, 0x2b281e0aUL, 0x33653002UL, 0x15023c1aUL, 0xc98587c7UL, 0xeecb3a6cUL, 0x83f6f725UL, 0x98a55441UL, 0xe35896edUL, 0x7879502eUL, 0x5996f60fUL, 0xc10cda2dUL, 0x68ade614UL},
    {0x761c8de3UL, 0x7b033111UL, 0xa3574c95UL, 0x8953a712UL, 0x8d86d9f2UL, 0x54607607UL, 0xb4dce643UL, 0xaca0aad4UL, 0xa84e126cUL, 0x14f8968dUL, 0x2ccaa7b3UL, 0x9e14af69UL, 0xa6fabf43UL, 0x82d1a7ceUL, 0x47760e22UL, 0x6ef30411UL, 0xac156a11UL, 0x7dd54639UL, 0x11f3c5c8UL, 0x98c271caUL, 0x40d37368UL, 0x9ab263a6UL, 0xf5ae4f22UL, 0xa0bf28f8UL, 0x19d0477aUL, 0xb8565e9aUL, 0xee7e592cUL, 0x2b2d4faUL, 0xdb15cefUL, 0x76241242UL, 0xbcc43dfbUL, 0x756e2174UL, 0xe215e2c6UL, 0xb5addc85UL, 0xe91cffb5UL, 0x50d18717UL, 0x296bbc58UL, 0xac6c20f8UL, 0x7dc1e197UL, 0xbb48e8d1UL, 0xfbf772f5UL, 0x5d0517e0UL, 0xc3ca3c9UL, 0x4dc92fd1UL, 0x607363f1UL, 0xa411e98bUL, 0x29bd3a06UL, 0x586b6375UL},
    {0xcf6184d1UL, 0x78674db4UL, 0xbfcbda39UL, 0x928450e1UL, 0x6ea0da7aUL, 0xd1b602c1UL, 0xa8b2a479UL, 0xd69f020dUL, 0xe256bc99UL, 0x5f0216f5UL, 0x70013517UL, 0xd4e144a0UL, 0x967a6781UL, 0x5dc47db5UL, 0xa7cfbbaaUL, 0x5920c075UL, 0x8eda1aUL, 0xe819aebbUL, 0x7e00d9eUL, 0x120accdbUL, 0x55dd56b5UL, 0x5b54a0eUL, 0x3c2eee17UL, 0xa9d8fb17UL, 0xa173db0cUL, 0xcf5a6298UL, 0x8eb376cbUL, 0x44361eb6UL, 0xb1f0f845UL, 0x3795747cUL, 0xd399c43cUL, 0xef8473fdUL, 0x5ab93ae6UL, 0xebee6b37UL, 0x1aa2d92fUL, 0x953578f0UL, 0x2220d327UL, 0x487c6b55UL, 0x294ad2adUL, 0xbbca37bUL, 0xfe0731a7UL, 0xfa5c345aUL, 0x285513aaUL, 0x9133ee57UL, 0x39dc7e28UL, 0x1b6d26b6UL, 0x9ca290f5UL, 0x75a82e02UL},
    {0x73e85515UL, 0x6585d55dUL, 0xab769f21UL, 0x4b2e87b8UL, 0x23283516UL, 0xe42375b2UL, 0x40ba76ecUL, 0x6174d31fUL, 0x868d8e01UL, 0x5d311413UL, 0xaa54672aUL, 0x99fc1942UL, 0x9e1d387dUL, 0xb70ea24dUL, 0x51f5090UL, 0x7d9ed736UL, 0xd20bfc8bUL, 0xf7cbf919UL, 0x22678766UL, 0x8458ced5UL, 0x488959d7UL, 0xa07eb3ffUL, 0xc7ded6fcUL, 0xd6ba2545UL, 0x66764f3UL, 0xdfd1416eUL, 0xd4c67edfUL, 0x1dcbb28bUL, 0xe5f12a11UL, 0x72591216UL, 0x468fd40eUL, 0xe188bdb4UL, 0x58b8456eUL, 0x798f58f3UL, 0xf768878UL, 0x4bc7ac42UL, 0xccbf0909UL, 0x58415ca5UL, 0x6834a3ffUL, 0x6e74d1c1UL, 0xea546484UL, 0xe8a8e5edUL, 0xbdee0ac9UL, 0x69b36a26UL, 0xf0c1f344UL, 0x4cc8c87bUL, 0x2c8c06faUL, 0xdf51d287UL},
};

static unsigned short f0(unsigned long a0, long a1, unsigned long a2);
static signed char f1(long a0, long a1, unsigned char a2);
static unsigned char f3(unsigned short a0, unsigned short a1, signed char a2);

static unsigned short f0(unsigned long a0, long a1, unsigned long a2)
{
    short v0 = (short)0x8000U;
    long v1 = 00;
    unsigned char i1, i2, i3, i4;
    if (00 >> 0) {
        if (00 | 1) {
        } else {
        }
        for (i2 = 0; i2 < 4; i2++) {
        }
    } else {
        if (1) {
            (*p_u16) = (unsigned short)(1 ? (((unsigned char)(32767) | 00)) : 0);
        } else {
        }
    }
    if (a0) {
    }
    if (v1) {
    } else {
        for (i2 = 0; i2 < 5; i2++) {
        }
    }
    return 00;
}

static signed char f1(long a0, long a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)0x10000UL;
    signed char v1 = (signed char)0x8000U;
    unsigned char i1, i2, i3, i4;
    return (signed char)(a0);
}

static unsigned char f3(unsigned short a0, unsigned short a1, signed char a2)
{
    short v1 = (short)0x8000U;
    signed char v3 = (signed char)0xffffU;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
    }
    if (1) {
    } else {
    }
    g_u32[2] = (unsigned long)((unsigned long)(1 ? ((unsigned char)(g_s32[3]) << 0) : (0)) | (unsigned long)(f1(((unsigned short)(*p_u16) ^ (unsigned short)0), 0, 0)));
    return (unsigned char)(1);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (long)fz_in[j][1], (unsigned long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((long)fz_in[j][3], (long)fz_in[j][4], (unsigned char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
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

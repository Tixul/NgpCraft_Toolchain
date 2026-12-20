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
    {0x27dcUL, 0x7fffecb6UL, 0x3494UL, 0x19d9UL, 0x2bc6UL, 0xdd9fUL, 0x974cUL, 0x1b907UL, 0xafa3UL, 0x785fUL, 0x4effUL, 0x8000e64eUL, 0x64d5UL, 0x17da1UL, 0x4bb7UL, 0x1a81UL, 0x4ccaUL, 0xf4eUL, 0xce1fUL, 0xfffffce1UL, 0x2b3UL, 0x190ccUL, 0xf702UL, 0x5afcUL},
    {0x6b79UL, 0xa54fUL, 0x1f19aUL, 0xe068UL, 0xad67UL, 0x9c39UL, 0x8000429fUL, 0xffff8178UL, 0xdc10UL, 0x15beUL, 0x1161UL, 0x7fff1ae8UL, 0x86c9UL, 0x14df3UL, 0x84b5UL, 0xf9cUL, 0x88cdUL, 0x940fUL, 0x81aaUL, 0xb55bUL, 0x919cUL, 0x3648UL, 0xf73cUL, 0xcb1bUL},
    {0xdead7e66UL, 0x1d16bUL, 0xf13fUL, 0xf4d2UL, 0x1f4b0UL, 0x1390bUL, 0x1e9bdUL, 0x1cdb5UL, 0xffffa57bUL, 0x3689UL, 0x8312UL, 0x80001bfeUL, 0xdeade01cUL, 0x2b09UL, 0x12645UL, 0x2883UL, 0xfd11UL, 0x7fffbd2dUL, 0x197aUL, 0x7fff9edeUL, 0x18aUL, 0x80008011UL, 0x8199UL, 0xc078UL},
    {0x1567UL, 0x8000242cUL, 0x8000d478UL, 0x4ea7UL, 0x3649UL, 0x8000fc59UL, 0x18d6UL, 0x7218UL, 0x1d721UL, 0x1fbeUL, 0x57f3UL, 0xdd70UL, 0x8af2UL, 0x8000b741UL, 0x8d7eUL, 0x7fff5619UL, 0x97f6UL, 0x90c1UL, 0x2990UL, 0x78eeUL, 0xdead8b6bUL, 0x7ffff959UL, 0xf28fUL, 0x7fff021cUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xfd0962a7UL, 0x807f1a25UL, 0x156c4e2cUL, 0xf09c3d77UL, 0x5b1fe0e5UL, 0xfdfe5da0UL, 0x2f3f7939UL, 0xf7b0dc8UL, 0xf4a63728UL, 0x3335e2cbUL, 0x2f6da58bUL, 0x35a1f3cbUL, 0x588d8c83UL, 0x599a74cdUL, 0x1b51933dUL, 0xb0374251UL, 0x2fc1a653UL, 0x55a1ccabUL, 0x56886417UL, 0x6d53aa30UL, 0x6db328e4UL, 0x5576178fUL, 0x7919e380UL, 0xe79407d7UL, 0x9bcbd1a5UL, 0x8eab9722UL, 0x8c08cad4UL, 0x8b5f068dUL, 0x4f7e023cUL, 0xb69e498eUL, 0xe427a65dUL, 0xc208f1d1UL, 0x2c300574UL, 0xbd56e3d7UL, 0x181ddc4eUL, 0xc9939063UL, 0xeb38ca63UL, 0x883b3dcfUL, 0x70dbea7dUL, 0x1b8eb6dfUL, 0x8f409fe4UL, 0x6a4f5051UL, 0x66c31908UL, 0x6c473029UL, 0xf9db29d8UL, 0x1080efdfUL, 0xdb0c3a63UL, 0xbcd0c2efUL},
    {0x6599150bUL, 0x2a2af60cUL, 0x91d4228UL, 0xd9342275UL, 0x73dfb338UL, 0x2c97dc15UL, 0xd7c209d2UL, 0xa91f82b8UL, 0x7e2b1794UL, 0x1f1fc44eUL, 0xd9f663dbUL, 0xa5f88eb7UL, 0xe0256612UL, 0xe36304d0UL, 0x1e3f129eUL, 0x67044841UL, 0x8e7f7306UL, 0x5539eab7UL, 0xe958652fUL, 0x68e4a83dUL, 0x1039dbf4UL, 0xb647d21dUL, 0x309e57b9UL, 0xfb1dc7f2UL, 0x50f6aef6UL, 0x2df9bd23UL, 0xb29073e4UL, 0x7516782fUL, 0x6167e3d5UL, 0xb2442e42UL, 0xb93b5b79UL, 0xf4397f0dUL, 0xb2f47a9UL, 0x99986921UL, 0x5ea9d99UL, 0xd846db86UL, 0xabe458c5UL, 0x4557fd49UL, 0x311c4232UL, 0xd2a7bbb9UL, 0x8706fb5bUL, 0x9713d0aUL, 0x8488fbf6UL, 0xdf26eec4UL, 0xcafa3169UL, 0x385bd8f3UL, 0xb1dfb51eUL, 0x2f9ed7a9UL},
    {0x1f15f66fUL, 0xfe0cdaecUL, 0x634c09ffUL, 0x48fbf205UL, 0x5e8a5c25UL, 0xdb526176UL, 0xb8a90d90UL, 0x32524089UL, 0x1a4c3079UL, 0xaa9ed226UL, 0x1207a37eUL, 0x4aa01fe7UL, 0xe6802ea7UL, 0x54fe30fdUL, 0xc407eae2UL, 0x7f58f027UL, 0x55618153UL, 0x15cd7dd5UL, 0xab2c0aacUL, 0xa7e643c4UL, 0xc2119677UL, 0x80770d9bUL, 0xfd95f874UL, 0xbaacdbddUL, 0x4a14c9e6UL, 0x2df2c48fUL, 0x468df990UL, 0x7be1613bUL, 0xabee29d3UL, 0x688b44c9UL, 0x64f9e729UL, 0x2c2da065UL, 0x185baa02UL, 0xbcd5ae33UL, 0x482a7aa2UL, 0x543e82UL, 0x8ec1b882UL, 0x7a146b5fUL, 0xaa0542bfUL, 0x5b2deb36UL, 0x3f4cee3aUL, 0x5e6f1524UL, 0x5dd6ce6cUL, 0x2f334e68UL, 0xeaa13216UL, 0xbbc3595fUL, 0xd5e43046UL, 0x880eb650UL},
    {0x264e35aaUL, 0x207fa9b1UL, 0x8847cd7fUL, 0xf809e613UL, 0x8c732258UL, 0xb7921fbdUL, 0x1ff8030UL, 0x38819df9UL, 0xa5d99817UL, 0xb725bbadUL, 0x46d5028aUL, 0xc0d91f1aUL, 0xb953fb66UL, 0x9880a703UL, 0x61b7d939UL, 0xfafbd122UL, 0x71812602UL, 0xb90bcb69UL, 0x76c79feUL, 0xaf24bb51UL, 0x2f8c896fUL, 0x41de66e5UL, 0x5f0f3204UL, 0x88bc7877UL, 0x2b3ae90bUL, 0xd5f069f9UL, 0x805d33d9UL, 0x5e8a6168UL, 0xddc39167UL, 0x6e1cf89cUL, 0x6bb41abeUL, 0x256e840fUL, 0x62bb9f50UL, 0x3cfd026fUL, 0x9c362a3eUL, 0xdcb8fa13UL, 0x98f669cdUL, 0x237ce15UL, 0xd47d99b6UL, 0x6a7f3b95UL, 0x3804b304UL, 0xaf426fafUL, 0x96f4a70dUL, 0x38a891a1UL, 0x30ea1df0UL, 0xc403c142UL, 0x8b9a74eeUL, 0xf310e261UL},
};

static signed char f6(unsigned char a0, unsigned long a1, short a2);

static signed char f6(unsigned char a0, unsigned long a1, short a2)
{
    long v0 = 03;
    unsigned char i1, i2, i3, i4;
    if (g_u8[2]) {
        t_s8[(a1) & 3] = (signed char)(t_u8[((unsigned long)(t_u8[(g_u8[2]) & 3]) ^ (unsigned long)(v0)) & 3]);
    } else {
        (*p_u8) |= (unsigned char)((unsigned long)(a2));
    }
    g_s16[3] = (short)((unsigned long)(a2) & (unsigned long)((unsigned short)(a2) + (unsigned short)0));
    return (signed char)(g_u8[1]);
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
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned char)fz_in[j][18], (unsigned long)fz_in[j][19], (short)fz_in[j][20]);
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

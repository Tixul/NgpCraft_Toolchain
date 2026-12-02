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
    {0xb5d8UL, 0x8000a013UL, 0x89cfUL, 0x186a3UL, 0x674dUL, 0x3bcfUL, 0x9982UL, 0xe26cUL, 0x5991UL, 0xaa9bUL, 0x82a6UL, 0xffff38b8UL, 0x1fffUL, 0x3356UL, 0xffff0067UL, 0x52a8UL, 0x6c0aUL, 0x1accUL, 0xfcaUL, 0x20b7UL, 0x84c3UL, 0xf073UL, 0x1017aUL, 0x27c9UL},
    {0x1c4a1UL, 0x8000cef1UL, 0x7ffff491UL, 0x6760UL, 0x1c0d5UL, 0xd79cUL, 0xb016UL, 0x5e1fUL, 0xc91eUL, 0xfe2fUL, 0x16c3bUL, 0x7fffcc1bUL, 0x8b1eUL, 0x38f7UL, 0x1078UL, 0x85e6UL, 0x7fff4a13UL, 0x2c4cUL, 0xbf5dUL, 0xdeadd156UL, 0xfc96UL, 0xdead2439UL, 0xa413UL, 0x8cb3UL},
    {0xe31bUL, 0x7fff68bdUL, 0x1b66eUL, 0xffffaac1UL, 0xc3b3UL, 0x71c6UL, 0xdc50UL, 0xffffecbfUL, 0xccb5UL, 0x4a85UL, 0xa1c1UL, 0xd802UL, 0x1eee9UL, 0x1c6baUL, 0xe784UL, 0x4a57UL, 0x12c33UL, 0x3791UL, 0x1b0f2UL, 0x800090e2UL, 0x7fff930dUL, 0x4a73UL, 0xb290UL, 0x252dUL},
    {0xdc2cUL, 0xcd31UL, 0xa293UL, 0x5eb7UL, 0x14a1bUL, 0x800017a6UL, 0x8952UL, 0x904fUL, 0xdead32e0UL, 0xb39dUL, 0x7fffdb85UL, 0xe4fbUL, 0x480eUL, 0x5bddUL, 0x8000c2f0UL, 0x475cUL, 0x800094a0UL, 0x1896dUL, 0x8b66UL, 0xdead64a5UL, 0x4cfcUL, 0xdab2UL, 0x209eUL, 0x179b2UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x12832ef4UL, 0xf5954c6cUL, 0x66907cebUL, 0x26b3c1bfUL, 0x1ee61119UL, 0xa97fe6f5UL, 0x449636c5UL, 0xba376bc1UL, 0xc491bee6UL, 0x6e61d824UL, 0x40147239UL, 0x30479644UL, 0xca95e5d8UL, 0x344b09c6UL, 0x9472f062UL, 0xb27a771cUL, 0x503d026aUL, 0xa7a17276UL, 0x3c0ef37fUL, 0xdda45b1cUL, 0xcc74a2a5UL, 0x98960c9cUL, 0xb217b1ccUL, 0x316d1f7bUL, 0xae3866fUL, 0x68552b4dUL, 0x1059d2d0UL, 0xd686e75bUL, 0x70f5c242UL, 0xa409ade2UL, 0x3a7a3b70UL, 0xb950e9a1UL, 0x159abf61UL, 0xa89cc2ccUL, 0x830dcfecUL, 0x94439c17UL, 0xedbd0c5eUL, 0xa7dbf7f5UL, 0xfabdcdc4UL, 0x30a4eee0UL, 0x8c442f01UL, 0x20dfaf1fUL, 0xdc8bdcc6UL, 0xf3193d67UL, 0xc4c615c1UL, 0x126a73c7UL, 0xb4e77fefUL, 0x84799adfUL},
    {0x7aa72478UL, 0xcb1c2dcfUL, 0xdd9cd260UL, 0xe09ebee2UL, 0x91939c8bUL, 0xb0fae161UL, 0x7ae13490UL, 0xe14ad5ebUL, 0x36fc648cUL, 0xf2692011UL, 0xdf4e1969UL, 0x7141fbb2UL, 0x40e90d28UL, 0x306e6315UL, 0xb43bbc5aUL, 0x37e566aUL, 0xb244f7cbUL, 0xb707c443UL, 0x6da70a3bUL, 0xeea43312UL, 0x584d439aUL, 0x5e302fb8UL, 0xd17c6a2dUL, 0xdfe4b2f4UL, 0x6f277084UL, 0xbbd96e0bUL, 0x11feb78dUL, 0xcd013911UL, 0x710c9febUL, 0x355a286eUL, 0xcdb1b1ecUL, 0x33ce5fbaUL, 0x97fec499UL, 0x76da8650UL, 0x55db7fd1UL, 0x7218c783UL, 0xabdf3dbeUL, 0x9ca5d4fdUL, 0x1a2eb473UL, 0xc1777120UL, 0x5d91d3caUL, 0x1847ef87UL, 0x53e1be69UL, 0xbc52a73fUL, 0x969ad44fUL, 0x843bec6cUL, 0xb21b4a44UL, 0x19abd55dUL},
    {0xad0aef8aUL, 0xc65bc09eUL, 0x6b20ae9dUL, 0x3e638b9fUL, 0xe6779ffdUL, 0x55cfe75UL, 0x814b95fbUL, 0xa02a8306UL, 0x8c0b2121UL, 0xf807facbUL, 0xf9b76bc5UL, 0x224ab4cdUL, 0x5adbdf5dUL, 0x963341a6UL, 0xb7d0e852UL, 0x183fb37eUL, 0x613097b4UL, 0x92611d27UL, 0xce518fecUL, 0xa948c852UL, 0x97d893d0UL, 0x81d963e3UL, 0xcb92cb77UL, 0xfab996f9UL, 0x6ca18b10UL, 0xf4df19a8UL, 0x9ce0e5f9UL, 0x6ab4e613UL, 0xc77a9b7bUL, 0xb66b0cd3UL, 0x2001f6a5UL, 0x6847f9c5UL, 0xe96c153eUL, 0xed66cb35UL, 0xffa36ee3UL, 0xaccb3b63UL, 0x23bca458UL, 0xa546be3dUL, 0x5c0c43b7UL, 0x2e7994b7UL, 0xfc3af8b4UL, 0xdbebbf75UL, 0x3a1c834fUL, 0x524bb234UL, 0xea4012c7UL, 0x4f9f98b6UL, 0x2f580d5UL, 0x91e78087UL},
    {0xcb2f251dUL, 0x8e356f9eUL, 0xfa13b84cUL, 0x53cde4bfUL, 0xfb9a1129UL, 0x8215c7feUL, 0x40413037UL, 0xc497350UL, 0xf7fabfa2UL, 0x71aedff6UL, 0xe1a1e410UL, 0x986f7b7aUL, 0x9f3758c1UL, 0xafcf876bUL, 0xe3d7fc00UL, 0xc243c98fUL, 0x920b0645UL, 0x99128b4cUL, 0x62de02bbUL, 0x7fdbde35UL, 0xba989485UL, 0xb3be0022UL, 0x8895a990UL, 0x9f4da7a6UL, 0x3c356a53UL, 0xd2b0e407UL, 0x8e15b1aaUL, 0x479c17a3UL, 0xf507636bUL, 0x432c8a9eUL, 0x76d9a497UL, 0x56b22da4UL, 0xd0d52ebUL, 0xfae6ec5bUL, 0xe913c331UL, 0xb1995a5UL, 0xdd0dcb30UL, 0xef2529c2UL, 0xc1a747e3UL, 0xd2c6b072UL, 0x777568f6UL, 0x10844637UL, 0x5bc5a2a2UL, 0x7674502eUL, 0x6e79a561UL, 0xccf87d65UL, 0x1a1e413bUL, 0x209f5c0bUL},
};

static unsigned char f2(unsigned char a0, signed char a1, short a2);

static unsigned char f2(unsigned char a0, signed char a1, short a2)
{
    unsigned char v0 = (unsigned char)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    g_s32[2] = (long)((unsigned long)(*p_u8) == (unsigned long)(t_u8[(a1) & 3]));
    g_u32[1] = (unsigned long)(t_s32[((unsigned short)(a1) ^ (unsigned short)((unsigned char)(32767) % ((unsigned char)(a0) | 1))) & 3]);
    v0 = (unsigned char)(v0);
    return 01;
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
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (signed char)fz_in[j][7], (short)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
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

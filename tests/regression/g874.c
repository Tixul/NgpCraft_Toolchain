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
    {0x101aUL, 0xf3afUL, 0x6a34UL, 0x7fff01e8UL, 0x8000c327UL, 0xb5d6UL, 0x7987UL, 0x166cUL, 0xb12dUL, 0xa601UL, 0x7fffdfdbUL, 0x80000e9aUL, 0xc658UL, 0xa5cbUL, 0xdd7eUL, 0x564fUL, 0xe1e3UL, 0x11cedUL, 0x5af0UL, 0xffff8079UL, 0x577bUL, 0xffff9398UL, 0xffffb7e1UL, 0x7729UL},
    {0x91f0UL, 0x2c98UL, 0x91faUL, 0x22fUL, 0xdead9729UL, 0x188bcUL, 0x1873aUL, 0xb69bUL, 0x7b25UL, 0x7ce4UL, 0x73b2UL, 0x125dUL, 0xd732UL, 0x35baUL, 0x8d28UL, 0x80007e91UL, 0x33e8UL, 0x800045adUL, 0x7ffface3UL, 0x7be0UL, 0x5406UL, 0x6a85UL, 0x83deUL, 0xec21UL},
    {0xdead1f01UL, 0x70e3UL, 0x7fff0261UL, 0x4a9bUL, 0xd27UL, 0x8cb7UL, 0xa238UL, 0x1315UL, 0xe1dbUL, 0x6808UL, 0xdcdfUL, 0x8c2bUL, 0x7fffeb1aUL, 0xcd53UL, 0xffff64a8UL, 0x2885UL, 0x15371UL, 0x61aeUL, 0x9497UL, 0x7372UL, 0x47f8UL, 0x2bd0UL, 0x13d8fUL, 0xa6fbUL},
    {0x80004781UL, 0x9639UL, 0xeaa8UL, 0x8131UL, 0xa632UL, 0xf7f8UL, 0xde17UL, 0x3b24UL, 0x17a6fUL, 0xdeadfac9UL, 0x8790UL, 0xffffcc6eUL, 0x45c5UL, 0xdcb4UL, 0xffff52daUL, 0x8000c437UL, 0x9239UL, 0x891bUL, 0x245eUL, 0x80009e24UL, 0xaaefUL, 0xffff6aaeUL, 0xfadcUL, 0xe476UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xde7f9e43UL, 0xc818ae15UL, 0x1971f133UL, 0xe54d2d08UL, 0xc48b1b14UL, 0xa10da5dfUL, 0x7161a24dUL, 0x727628aUL, 0x2d85955eUL, 0xa7724d6fUL, 0xed091e13UL, 0x4e664893UL, 0x217f24b3UL, 0xd9c3231cUL, 0x6b5b514bUL, 0xec4b04dbUL, 0x93cde47cUL, 0xfb988596UL, 0x7f03612bUL, 0x83c18d36UL, 0xf3121e26UL, 0xc9c339aaUL, 0x95cfd4bUL, 0xdbe2ed3eUL, 0xc71066b8UL, 0x6935b088UL, 0xe743ae47UL, 0x3cd177a2UL, 0xc1529c26UL, 0x196c1eecUL, 0x42035c6fUL, 0xad2761bUL, 0x2af0ef6UL, 0x5f9e81d2UL, 0x7f7c5bd9UL, 0x6e56fb42UL, 0x12e23855UL, 0x2fa0b1e2UL, 0x2cfff3a0UL, 0xd3501547UL, 0x6339ea9eUL, 0x9c4ba278UL, 0x6442d971UL, 0x7a14be47UL, 0x2908cb6aUL, 0x796e3b5fUL, 0xfb2beb1dUL, 0x3cf06f80UL},
    {0xa1cc5d3eUL, 0x3d5f9134UL, 0x2005e282UL, 0x8cef7111UL, 0x149dd208UL, 0xce0e6753UL, 0x4d9778dbUL, 0x24894032UL, 0x86b2b906UL, 0xe13a6fdcUL, 0xb4463f0cUL, 0xe1fb4699UL, 0x9ea914fbUL, 0xf86f1a59UL, 0xe45ab7cdUL, 0x2f592681UL, 0x69910100UL, 0xbbe13ccfUL, 0xc508323cUL, 0x33cc2932UL, 0xb08949d3UL, 0x56b21bd7UL, 0x672c075fUL, 0xdb576957UL, 0x6885f24fUL, 0x6c971cf4UL, 0x520334f2UL, 0x3af374aaUL, 0x70e7c9c5UL, 0x1f3dd7b4UL, 0x530398f9UL, 0x8394f169UL, 0x560e28f2UL, 0xdf797b64UL, 0x9e756786UL, 0xa8f2f3e0UL, 0x623b1b27UL, 0x5dace766UL, 0xc75b94c3UL, 0x204a2dceUL, 0xaf55d5aeUL, 0x376c98d6UL, 0x58a5b73fUL, 0x36fd0393UL, 0x9702ff5aUL, 0xe9e6f5f0UL, 0xd65b955eUL, 0xb9de6f19UL},
    {0x80a34540UL, 0xcb9b3a47UL, 0x350b8d99UL, 0xf24461bdUL, 0x702cc038UL, 0x1da0553bUL, 0x351990e8UL, 0x19d81e20UL, 0x419dd4b7UL, 0xbe9e9e33UL, 0xc34f819fUL, 0x768a8c2bUL, 0x2f369945UL, 0x6570bd5UL, 0xb3cf2f72UL, 0x98f56ecUL, 0xf6b1f718UL, 0xe3d02939UL, 0x261dcd2eUL, 0x163ae901UL, 0x94742199UL, 0xf09436afUL, 0x137962a6UL, 0x924659acUL, 0x144aeb17UL, 0x52c708a4UL, 0xbb1c3303UL, 0x9987671eUL, 0x40312fcbUL, 0xa0084974UL, 0xc86a945cUL, 0x5c689f98UL, 0x69e3b3cbUL, 0xbe914e5bUL, 0xbf6e4838UL, 0xf47fc121UL, 0xf17d6ad4UL, 0xfeffb8ddUL, 0xc11d983eUL, 0x148a5f2dUL, 0xaf17f033UL, 0x6625cb21UL, 0xaa5fdf9UL, 0x40a7c2d2UL, 0xb602e417UL, 0x222aafb4UL, 0x6bd6ac13UL, 0x749e652bUL},
    {0xe709ac00UL, 0x9d5e44d1UL, 0x7d81e306UL, 0xe72cfcfaUL, 0xf2a79417UL, 0xd7b3a160UL, 0x7b6a51f9UL, 0x3fcbd366UL, 0xfb088a6cUL, 0xe224fcd6UL, 0x4b7a16f1UL, 0x6b57d9f1UL, 0x2e823547UL, 0xfb3da72aUL, 0x46d2c0b5UL, 0x1c0c64f7UL, 0x2ab8376UL, 0x2101c8a8UL, 0x193c5e55UL, 0x894f404dUL, 0x5efdf4dbUL, 0xed59ee15UL, 0xeec3b06aUL, 0x57a2ea0UL, 0x195a0215UL, 0x7428b5b1UL, 0xb4243ea2UL, 0x72162592UL, 0x558963b8UL, 0x4e1bd247UL, 0x642222caUL, 0xc6e48753UL, 0xd2d60729UL, 0xd0729b19UL, 0xdd5eb67cUL, 0xe53a6a0bUL, 0xc9017592UL, 0xcc5c8e45UL, 0xf9e634dUL, 0x89c235e1UL, 0x6e543d47UL, 0xedf1a839UL, 0xabde9a12UL, 0x6a97ec1cUL, 0x248abd6dUL, 0xe6f898b0UL, 0x557afc15UL, 0xe59d573dUL},
};

static unsigned short f2(unsigned char a0, short a1, long a2);
static unsigned long f3(signed char a0, long a1, short a2);

static unsigned short f2(unsigned char a0, short a1, long a2)
{
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned long f3(signed char a0, long a1, short a2)
{
    unsigned char v1 = (unsigned char)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    a1 = (long)((g_s32[0]) & 15);
    t_s16[0 & 3] = (short)((unsigned short)((unsigned char)(t_u32[0 & 3]) ^ (unsigned char)(0)) / ((unsigned short)((unsigned char)(t_s16[(0) & 3]) * (unsigned char)(g_u32[3])) | 1));
    a1 = (long)((unsigned short)(7) | (unsigned short)(*p_u32));
    (void)f2(0xffffffffUL, 0, t_s32[0 & 3]);
    return (unsigned long)(v1);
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
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (short)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (long)fz_in[j][10], (short)fz_in[j][11]);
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

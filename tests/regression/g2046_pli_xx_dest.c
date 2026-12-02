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
    {0x7456UL, 0xe906UL, 0x56c2UL, 0x8688UL, 0xd47bUL, 0x7fff4f79UL, 0xd2f6UL, 0xc5a5UL, 0xdead8a22UL, 0x67dUL, 0x8000bb28UL, 0x80004098UL, 0x1caa4UL, 0x293fUL, 0x80009dc4UL, 0xdeadeca6UL, 0x1a4a8UL, 0x52e6UL, 0x2eebUL, 0x8000c976UL, 0xdfddUL, 0x7fff5839UL, 0xa01fUL, 0x18e7bUL},
    {0xffff61e6UL, 0x4eabUL, 0xe195UL, 0xb2acUL, 0xd1eUL, 0x1ceeUL, 0xa148UL, 0x13985UL, 0xf7ecUL, 0x1e17fUL, 0x3706UL, 0x79cdUL, 0x10701UL, 0x8000ef15UL, 0xdead5f18UL, 0xd201UL, 0xc0dbUL, 0x10cedUL, 0xffffe8ddUL, 0x699fUL, 0x800085bbUL, 0x8f94UL, 0x4a7eUL, 0x468aUL},
    {0xd034UL, 0xbbb1UL, 0x1380dUL, 0xc3cbUL, 0xc9d3UL, 0xda10UL, 0xcd53UL, 0x896dUL, 0x80001707UL, 0xc298UL, 0xc620UL, 0x1385UL, 0x7fff4f86UL, 0x663UL, 0xede2UL, 0xfc01UL, 0x3a7fUL, 0xe19aUL, 0x4bcbUL, 0x1782UL, 0x3a03UL, 0x5c8fUL, 0x16c1fUL, 0x33c0UL},
    {0xf096UL, 0x4010UL, 0x7372UL, 0x8674UL, 0x1b2dbUL, 0x9ec5UL, 0xdead7ddfUL, 0xf15aUL, 0x1458UL, 0xba45UL, 0x9ac0UL, 0x1b4dUL, 0x10f62UL, 0x1b4bUL, 0x2df9UL, 0x7a55UL, 0xdead1a04UL, 0x76e9UL, 0x7fffe62fUL, 0x8000160dUL, 0x203aUL, 0x5befUL, 0xe2bfUL, 0x2fc5UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x339b3d0aUL, 0x96db835fUL, 0x2f2f835UL, 0xe26f52e8UL, 0x416bc2f8UL, 0xe21a400aUL, 0x491ef99bUL, 0x77116af7UL, 0xbcc63103UL, 0x5844e734UL, 0xdfd2e0aUL, 0x91d2a352UL, 0xfce5b20dUL, 0xf6c1cc17UL, 0x9dd169deUL, 0xd0460ef9UL, 0x2fbdd293UL, 0x963dce6fUL, 0xbcc625b1UL, 0x75ab8022UL, 0xe6777616UL, 0x44e15de4UL, 0xe4c6e138UL, 0xb781196UL, 0x198397UL, 0xdb86fb5UL, 0xcf92fcb4UL, 0x3e4988a0UL, 0xb13cf50dUL, 0xc28f0cf2UL, 0x603e57dUL, 0xa611f315UL, 0x7bc496e1UL, 0xf198a47aUL, 0x1b755fe1UL, 0x135ae94eUL, 0xcfe6e761UL, 0x9c35b941UL, 0x6a38256eUL, 0x7596156aUL, 0xe5f77226UL, 0x97a200b7UL, 0x3cc45d21UL, 0xb7988609UL, 0x6ec94920UL, 0xc4271d98UL, 0x43144846UL, 0x258e216bUL},
    {0xbbd1cec3UL, 0x4c4da391UL, 0xd86271d6UL, 0x9e86024dUL, 0xcefc4dc3UL, 0xb61d9530UL, 0xbd3e90f4UL, 0x4770c4f0UL, 0x6e1ce9a6UL, 0xb599e540UL, 0xd82cf01dUL, 0x76ae93a4UL, 0x93745c8fUL, 0xf2716d2dUL, 0x823c3430UL, 0x4ca85eb2UL, 0x3730cc0cUL, 0x1864d0c2UL, 0x8922e5abUL, 0x4e79c928UL, 0x4307224UL, 0x8f89ae5cUL, 0x45966ca4UL, 0xf615aa73UL, 0xc02f1888UL, 0x7206121fUL, 0x23d8bed3UL, 0x975a5481UL, 0x742d7f18UL, 0x32f7a9d0UL, 0x1813ee68UL, 0xa556dfc4UL, 0x2e0fc766UL, 0x9970d418UL, 0x9906cb76UL, 0x3310cb78UL, 0xf1c21537UL, 0xb2b7b631UL, 0x2f60ba1fUL, 0x30fff1e5UL, 0x9add4277UL, 0x86ef205eUL, 0xa6ed7fcfUL, 0xf956ec2fUL, 0x327e41cdUL, 0x1760a0d8UL, 0x2495f563UL, 0x67d94a6bUL},
    {0x2573f710UL, 0xd2248372UL, 0xb43fc5a0UL, 0xa601bd2cUL, 0x1634bbc5UL, 0xaa206324UL, 0x30873377UL, 0x675c5a8bUL, 0x987fed7eUL, 0xfac38a3UL, 0x526c7ea3UL, 0x61be0fa9UL, 0x3afed194UL, 0x398d7025UL, 0xa0be2c78UL, 0x79acf4a8UL, 0x56ae438eUL, 0x5c2b0f32UL, 0x4bfad379UL, 0xe2baf8b5UL, 0x5a20207dUL, 0xc7a16668UL, 0x53c9a92cUL, 0x32579657UL, 0xc4ab9008UL, 0xe1f7d8afUL, 0x1302f64aUL, 0x1f08d5d4UL, 0xb79dd13UL, 0x5c03c162UL, 0xdbf38572UL, 0x5d8e6eeUL, 0x1da85a18UL, 0xbde69c48UL, 0xa706398cUL, 0x45f8dce8UL, 0xf1ae7769UL, 0xa17f3cddUL, 0x430622b0UL, 0x8a445534UL, 0x15f4fdc0UL, 0x56d8ead3UL, 0x71367d10UL, 0xd7f92da8UL, 0xc36c42e5UL, 0xd315689cUL, 0x4c5abed7UL, 0x1ce269b4UL},
    {0xa0268d11UL, 0xa6c75450UL, 0x31ff78b6UL, 0x35a91f71UL, 0x8f63b125UL, 0x66fdbc7dUL, 0xd65c8573UL, 0x5a73774cUL, 0x1dafe6f1UL, 0x9c93b624UL, 0x70e7b61dUL, 0xb175aaffUL, 0x294d28d6UL, 0xbef87de2UL, 0x51ab8215UL, 0x225045e1UL, 0x41b2bec5UL, 0xeb069598UL, 0x4e665cefUL, 0xd946f7bfUL, 0x59ac208dUL, 0xc6327396UL, 0x8c553065UL, 0xc06dac0UL, 0x88a331b2UL, 0xa6f6c94cUL, 0x14d1fe37UL, 0x11f9712UL, 0x6866ebaeUL, 0x30cc2f63UL, 0xb4c89d14UL, 0x3d1f0f42UL, 0x6818443bUL, 0xd6f7d9ebUL, 0x232bc0a3UL, 0x50cac334UL, 0x60b4eddcUL, 0xced79cf2UL, 0x7d5782f5UL, 0xd2897ab9UL, 0x14808aeeUL, 0xe9590600UL, 0x9a026f96UL, 0x2f9cffeaUL, 0xd536aae0UL, 0xf0a61cddUL, 0x9cafc1c1UL, 0xd0baf08aUL},
};

static unsigned long f1(long a0, unsigned long a1, signed char a2);
static signed char f5(long a0, signed char a1, unsigned char a2);
static unsigned long f7(unsigned short a0, signed char a1, signed char a2);

static unsigned long f1(long a0, unsigned long a1, signed char a2)
{
    unsigned char i1, i2, i3, i4;
    t_s32[(a0) & 3] = 00;
    return 00;
}

static signed char f5(long a0, signed char a1, unsigned char a2)
{
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned long f7(unsigned short a0, signed char a1, signed char a2)
{
    unsigned long v0 = 07;
    unsigned char i1, i2, i3, i4;
    if (1 & 15) {
        (void)f5(0, a0, ((unsigned long)(v0) - (unsigned long)(v0)));
    } else {
    }
    (*p_u8) += 01;
    if (f1(((unsigned short)(*p_u8) * (unsigned short)(v0)), 1, 0)) {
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
        fz_res[j * 8 + 1] = (unsigned long)f1((long)fz_in[j][3], (unsigned long)fz_in[j][4], (signed char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((long)fz_in[j][15], (signed char)fz_in[j][16], (unsigned char)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned short)fz_in[j][21], (signed char)fz_in[j][22], (signed char)fz_in[j][23]);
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

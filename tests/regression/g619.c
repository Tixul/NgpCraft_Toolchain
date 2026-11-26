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
    {0xad9cUL, 0xa04fUL, 0x5086UL, 0x474dUL, 0x119f4UL, 0xffffa68aUL, 0x7a8dUL, 0x9c46UL, 0x712UL, 0x4b9cUL, 0xf9ffUL, 0x31f7UL, 0x2d52UL, 0x2e2eUL, 0xa26eUL, 0xdead17baUL, 0x2afeUL, 0x17776UL, 0x8000970bUL, 0x8000b387UL, 0xdead813eUL, 0x8241UL, 0xb2e1UL, 0x8000431cUL},
    {0x9f45UL, 0x1712bUL, 0xdead3ed8UL, 0x2271UL, 0x5774UL, 0xffff710aUL, 0xb2c6UL, 0x7176UL, 0x4918UL, 0x8000d7a7UL, 0xdead27b7UL, 0x32d3UL, 0xc3fUL, 0x72d0UL, 0x178c9UL, 0x1f8UL, 0x365aUL, 0x7fff425eUL, 0x810cUL, 0x73bUL, 0xfeb6UL, 0x7ba8UL, 0x7fff735eUL, 0xbe54UL},
    {0x2858UL, 0xffff4eafUL, 0xb984UL, 0x7fff9680UL, 0x31d5UL, 0x8000ef02UL, 0x4fafUL, 0x863UL, 0x8000deecUL, 0x73e2UL, 0x8000da3bUL, 0xa5adUL, 0xdead5806UL, 0x3a73UL, 0x80006f02UL, 0x174aUL, 0x15d9cUL, 0x4afcUL, 0xdead29fcUL, 0x62d0UL, 0x96c3UL, 0x1c998UL, 0xffffc3f7UL, 0x17ccUL},
    {0x498cUL, 0xbb84UL, 0xc6ccUL, 0x9166UL, 0xcfaUL, 0x9fc7UL, 0x7fff947bUL, 0xc969UL, 0xe43fUL, 0xb239UL, 0x87c7UL, 0x2f89UL, 0x31aUL, 0x64bUL, 0x7f69UL, 0xf9c6UL, 0x1f01UL, 0xd3UL, 0x7fffc636UL, 0x7fffd5a5UL, 0xc1d3UL, 0x733bUL, 0x7fff618fUL, 0x10d04UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x547ed9d1UL, 0xa96e7d9bUL, 0x7fce0ccfUL, 0x66caf58eUL, 0x8862a9a0UL, 0x9f71e484UL, 0x6a8d5f8UL, 0xb3f012ffUL, 0xb53e716UL, 0x5f1d07aUL, 0x58f6da25UL, 0xae49507dUL, 0x4e7221bfUL, 0x668140e3UL, 0xe617af48UL, 0x17f6b34eUL, 0xd2652a44UL, 0xdeb032aeUL, 0x19412afdUL, 0x151b907aUL, 0x91a32ecfUL, 0xb7ef1868UL, 0x9f34b12aUL, 0xc3d943b3UL, 0xfbeceae4UL, 0x114693ebUL, 0x57f23fdaUL, 0xbe26711aUL, 0xa30a7492UL, 0x70c720b6UL, 0x374765eeUL, 0x33698346UL, 0x279827dbUL, 0x48edba49UL, 0x7aa19f21UL, 0x5d9436dUL, 0xc1134773UL, 0x5de2c4c9UL, 0xfde78c66UL, 0xa7b61469UL, 0x4dfd948cUL, 0x40896b88UL, 0x77289372UL, 0x2a780ebbUL, 0x20e63422UL, 0x59bec94bUL, 0x2c8ac464UL, 0x3cd71d57UL},
    {0x3ab9808eUL, 0x4da9d9dbUL, 0x5cb33657UL, 0x5e4de58aUL, 0xc1a15b13UL, 0xbc3797d5UL, 0xd8fb02ddUL, 0x3054c5f6UL, 0x720db263UL, 0xf01298a3UL, 0x69742302UL, 0xe8e84222UL, 0x7d14bdb1UL, 0x431fde1aUL, 0x87774897UL, 0xff10233bUL, 0x38288216UL, 0x8cc1b362UL, 0xbd250997UL, 0x7ea18de2UL, 0x12ede67eUL, 0xf8ecd69aUL, 0x761fab68UL, 0xbc90cbd1UL, 0xc60eed6eUL, 0x17d9b252UL, 0x564b2f8aUL, 0x29bfd0edUL, 0x82d8d760UL, 0xc41f49efUL, 0x34132255UL, 0x2c719090UL, 0x8c6e5306UL, 0x5746fe19UL, 0xde75167fUL, 0xfb28eabaUL, 0x7ba76e4UL, 0xc85e4c2aUL, 0x791bbf1fUL, 0x12aa1d3UL, 0xd5939196UL, 0x18434947UL, 0x3bedcafcUL, 0x1fb42d65UL, 0xe548d105UL, 0xca3a7f20UL, 0x651cc79bUL, 0x649a552cUL},
    {0xa3ef510UL, 0x6e01ba0aUL, 0xd454658cUL, 0xd517042dUL, 0x329c66d3UL, 0xc26775ddUL, 0x62701f5bUL, 0x1eb9d09cUL, 0xd7631163UL, 0x4b4233c1UL, 0xf1551417UL, 0xec377599UL, 0xc1096456UL, 0x979db1b9UL, 0x213506d3UL, 0x21500b6bUL, 0xdf4ae83aUL, 0x3e94a1edUL, 0x783026dUL, 0x5cbab49UL, 0xe0bb7443UL, 0xdd539f86UL, 0x41693972UL, 0x3b0654edUL, 0x1a4cc717UL, 0xb00927dbUL, 0xf00ff679UL, 0x1f5e53eUL, 0x8cde83f9UL, 0xb8d75e91UL, 0x7d7f0449UL, 0xd9a8e6bUL, 0xac203593UL, 0xb6aef32dUL, 0x4f2ea220UL, 0x77928c5eUL, 0xb9ad67a1UL, 0x1bb8aea5UL, 0xb80750b9UL, 0xa5c1cad9UL, 0x30e356d2UL, 0x1f137c74UL, 0x8f5ea7b5UL, 0xa59a537eUL, 0x35a5543UL, 0xe440bec1UL, 0x7196b978UL, 0xc7c4ee46UL},
    {0x54b2917fUL, 0x6cad4fd5UL, 0xf96bb6a4UL, 0x8f2d8c9dUL, 0xd1d53b79UL, 0x69d8e59dUL, 0xa212c5eUL, 0x95afb662UL, 0x82105745UL, 0xdd4018acUL, 0x35a68c74UL, 0xa6b36db7UL, 0x9f468c3aUL, 0xd647f443UL, 0x7e25656dUL, 0x177dd67UL, 0xfae14bb3UL, 0xc6fe5ee2UL, 0x2f6e83dfUL, 0xcb867d2eUL, 0xfff653f3UL, 0x4a13490fUL, 0x158e1aafUL, 0xe9d6ce4dUL, 0x25d01c2dUL, 0xa3a2a1d3UL, 0x24333a9aUL, 0x2ebcf809UL, 0xbf36b2f9UL, 0x79782efeUL, 0x7355180UL, 0x393281dfUL, 0xdd0fba0aUL, 0x207da4bfUL, 0x16fe3f34UL, 0xf0b019bcUL, 0x4303d641UL, 0x7716f20aUL, 0xea7992f6UL, 0x920c4d50UL, 0x6a2b0c6fUL, 0x7c8d3aa9UL, 0x8b6ac132UL, 0xb0689bb5UL, 0xb4735e82UL, 0xc152f2cbUL, 0xa8f45945UL, 0x88ebd385UL},
};

static unsigned char f6(short a0, unsigned long a1, short a2);

static unsigned char f6(short a0, unsigned long a1, short a2)
{
    signed char v3 = (signed char)0xffffU;
    unsigned char i1, i2, i3, i4;
    return (unsigned char)(((unsigned short)((unsigned long)(32767) & (unsigned long)(256)) <= (unsigned char)(a2)) ? 0 : 1);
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
        fz_res[j * 8 + 6] = (unsigned long)f6((short)fz_in[j][18], (unsigned long)fz_in[j][19], (short)fz_in[j][20]);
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

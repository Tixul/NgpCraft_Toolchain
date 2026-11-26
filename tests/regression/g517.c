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
    {0x72UL, 0x1ddfUL, 0x8a06UL, 0x74caUL, 0x120aaUL, 0xffffaff0UL, 0x116ceUL, 0x9007UL, 0x16a91UL, 0x1261UL, 0xe6d9UL, 0xffff3627UL, 0xffffbefaUL, 0x9718UL, 0xbe3dUL, 0xd5d8UL, 0x8103UL, 0x4f35UL, 0x8000d1d9UL, 0x8af4UL, 0x2af0UL, 0x1c9ccUL, 0x8189UL, 0x80005be1UL},
    {0x7fff8ad8UL, 0x2956UL, 0x6a26UL, 0x6b11UL, 0x96b6UL, 0xd522UL, 0x4528UL, 0xe8e1UL, 0xfb0bUL, 0x800015bcUL, 0x1a0cUL, 0xffff7779UL, 0x8d0eUL, 0x9446UL, 0xab1bUL, 0x20e0UL, 0xdead7509UL, 0x3426UL, 0x8c3cUL, 0x7d67UL, 0xa54bUL, 0xdead52e8UL, 0x10e4cUL, 0x56a8UL},
    {0x576eUL, 0x67adUL, 0xe09bUL, 0x365cUL, 0x200cUL, 0xdbcUL, 0x1a628UL, 0xd34dUL, 0x34ecUL, 0x91c3UL, 0x88f9UL, 0x5f77UL, 0xede5UL, 0x19ce7UL, 0x44e2UL, 0x116UL, 0x5d46UL, 0x8000d2cdUL, 0x7fff21c8UL, 0xcafdUL, 0x9efeUL, 0x669bUL, 0x7fffd363UL, 0x1625UL},
    {0xc277UL, 0x3931UL, 0x8000ffe1UL, 0x1589UL, 0xc4a4UL, 0xbaa4UL, 0xffff8ffeUL, 0xe067UL, 0xb70aUL, 0xcad9UL, 0x99edUL, 0xc31bUL, 0xd439UL, 0x800053a0UL, 0x82aaUL, 0xdead489aUL, 0x4537UL, 0x19d54UL, 0xc91dUL, 0x8000f4f0UL, 0x7fff8551UL, 0x8264UL, 0xd002UL, 0x3e61UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xef0c46aUL, 0xf1388fd6UL, 0xdc8efc5eUL, 0x3d1eaadeUL, 0x868228deUL, 0xbf6b47eUL, 0xb3d7456dUL, 0xfb8edd85UL, 0x79d208a8UL, 0x7c2a7f60UL, 0x47c309a8UL, 0x4f7d4194UL, 0x44fb1961UL, 0x82d5f48UL, 0xfea799c8UL, 0x6a0e22e7UL, 0x41e3f0aaUL, 0xffc4f1e2UL, 0xc2155658UL, 0x67c0d635UL, 0xd53bf07bUL, 0xdc201ecfUL, 0xb7b24de8UL, 0x2e1b3e24UL, 0x372ec0b6UL, 0x4d6aa24UL, 0x43274713UL, 0xaec0d2c9UL, 0xf04693b8UL, 0xc17288a5UL, 0x1bba54c6UL, 0x39ddeb0dUL, 0xbd13a1baUL, 0xb5fb4ba4UL, 0x80115a78UL, 0x9de44d87UL, 0x4ec7e5faUL, 0x66816570UL, 0x8291bb8aUL, 0xd07777c9UL, 0xebd941efUL, 0x252edafdUL, 0xb31af75fUL, 0x22ad2d43UL, 0x4365a4feUL, 0xe7782ad6UL, 0xccf13d35UL, 0xe8e15865UL},
    {0x1354f2c5UL, 0xa5929c2fUL, 0x31556e72UL, 0x18e06dccUL, 0x9d20d6dfUL, 0xae70348eUL, 0xeac1158fUL, 0x96af1453UL, 0x7ada6f3bUL, 0xccd09201UL, 0x48765d61UL, 0x31b0b16bUL, 0x1186ae24UL, 0x338f6f07UL, 0x852bf95eUL, 0x2a86ce7dUL, 0xd7ae8f25UL, 0x5936bf7fUL, 0xa6c05730UL, 0x9d72b8f5UL, 0x7a4a670bUL, 0xf3459e63UL, 0x5c4da427UL, 0xa8514c1fUL, 0xd6c34b5eUL, 0x2c495ffeUL, 0x2f163983UL, 0x9381569bUL, 0xa1df403UL, 0x3c84cf35UL, 0x59c5e008UL, 0x84ae9989UL, 0xb9d4aed1UL, 0x9ec576d8UL, 0x9fd73605UL, 0x745ab805UL, 0xb7cd88bdUL, 0x7bdae1e7UL, 0x572b21c0UL, 0xa22d105UL, 0x7e2efbc7UL, 0xceb65cfaUL, 0x5d05fb6fUL, 0x7ccbdc39UL, 0x6841b102UL, 0x167d6038UL, 0x45c27d73UL, 0x11d562d3UL},
    {0xd3cdaa8aUL, 0x756b8781UL, 0x656cb81cUL, 0x33af2f6aUL, 0x6d95f43eUL, 0xfe92e1b6UL, 0x3301ed7eUL, 0x9801f731UL, 0x9801a852UL, 0xab13c017UL, 0xe4b0829bUL, 0xa34fa84bUL, 0x94cadc67UL, 0x10802f26UL, 0x74210324UL, 0x311e3da5UL, 0x8797e31aUL, 0xb0559251UL, 0x27fd4dc2UL, 0x114d269fUL, 0xa4aa6b24UL, 0x7f312dbfUL, 0xf63fc1a0UL, 0x8a2bca1cUL, 0x7c4c3754UL, 0xb62b30b3UL, 0xf80e12fcUL, 0xe6900c34UL, 0x2805557UL, 0xba3faf57UL, 0x6f05f08eUL, 0xdd778eb1UL, 0x8409a2e2UL, 0xc5b9bdf6UL, 0xaf7a987UL, 0x4a70fa0fUL, 0xf0ef77c0UL, 0xb605966cUL, 0xfa766a24UL, 0xf4dc96e1UL, 0x69a73ed0UL, 0xc7c4601aUL, 0xc4882cbaUL, 0x829aa593UL, 0xf69f946aUL, 0x2db6ce66UL, 0xdc0a54b7UL, 0x38b64a5eUL},
    {0x149c50c7UL, 0x4de842fdUL, 0x1683c437UL, 0xaa7ac6beUL, 0x65a4d54bUL, 0x88f88f13UL, 0xa2ab81bcUL, 0x20ae40d4UL, 0x8a591228UL, 0x997f6835UL, 0xd4d882adUL, 0xe1a1ecbfUL, 0xe4a73255UL, 0xc1f4672bUL, 0xa8dbf8edUL, 0x648d707aUL, 0x302f3423UL, 0xf989f5d0UL, 0xe82d7922UL, 0xc3a6edb6UL, 0x3c819914UL, 0xde181b0cUL, 0x6831bbc1UL, 0x7ed4d7b3UL, 0xe075893dUL, 0xe3db71eUL, 0xc473a7a0UL, 0x307a0ffdUL, 0x4033b60cUL, 0x6ca16156UL, 0x514c9206UL, 0x9bcfe056UL, 0xdce74cc7UL, 0x94f89e18UL, 0x16399339UL, 0x2c6d29dcUL, 0xebfca24aUL, 0xcffa3be2UL, 0xcc8f7011UL, 0xbe7057aaUL, 0x8795fdc3UL, 0xb628e270UL, 0x2fbe1a99UL, 0x993b6430UL, 0xd5b7a130UL, 0xa215d4c6UL, 0x41358672UL, 0x19037411UL},
};

static unsigned char f3(unsigned char a0, long a1, long a2);

static unsigned char f3(unsigned char a0, long a1, long a2)
{
    unsigned long v1 = (unsigned long)0x10000UL;
    unsigned char i1, i2, i3, i4;
    t_s32[0 & 3] = (long)((signed char)(t_u32[((signed char)(a1) >> ((g_u8[2]) & 7)) & 3]) == (signed char)((unsigned short)(*p_u32) & 01));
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
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned char)fz_in[j][9], (long)fz_in[j][10], (long)fz_in[j][11]);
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

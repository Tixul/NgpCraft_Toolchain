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
    {0x3a99UL, 0x7fff4c4aUL, 0x24d4UL, 0x282UL, 0x80007832UL, 0xffff29efUL, 0x7712UL, 0xdeade04fUL, 0xba67UL, 0x3a6fUL, 0xdeade0f6UL, 0xffff52f9UL, 0xdd76UL, 0x6144UL, 0xdead5e76UL, 0x2da8UL, 0x2433UL, 0x5695UL, 0x140UL, 0xb2bdUL, 0xbc72UL, 0xdead0b8dUL, 0x7fff223dUL, 0x9b80UL},
    {0x59f8UL, 0xffff5874UL, 0xe786UL, 0x7ffffc52UL, 0x2d30UL, 0x800055f1UL, 0xe175UL, 0x44acUL, 0x12a6aUL, 0xffff91c3UL, 0x17f9UL, 0x1fa92UL, 0x1a462UL, 0xfe2bUL, 0x8000066cUL, 0x3d8eUL, 0xb472UL, 0x7fff2126UL, 0x1e828UL, 0xb995UL, 0x3ad5UL, 0x5a49UL, 0xffff40edUL, 0xad6eUL},
    {0xffff03f3UL, 0x550fUL, 0x5970UL, 0x43aUL, 0x1e1fUL, 0x8000b274UL, 0x9affUL, 0xb227UL, 0xe0cfUL, 0xa317UL, 0x800063b4UL, 0x13cbUL, 0xffff75afUL, 0x1bf3fUL, 0x1dc9UL, 0x8128UL, 0x945cUL, 0x9564UL, 0x8000e4cdUL, 0x3eaaUL, 0x8000e597UL, 0x2caeUL, 0xfffffc4aUL, 0xeb14UL},
    {0x16e43UL, 0x893eUL, 0xa51dUL, 0x29d8UL, 0x403bUL, 0xa36UL, 0x7fffd718UL, 0x1decbUL, 0xf413UL, 0xd055UL, 0x2906UL, 0x21c8UL, 0x8305UL, 0xc3e3UL, 0x6647UL, 0xbb61UL, 0xdead03f2UL, 0x84baUL, 0xdeade31cUL, 0xb5bdUL, 0x1bf5cUL, 0x2302UL, 0x7fff2083UL, 0xfffff481UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x28ed45b5UL, 0xa1c73854UL, 0xd4ddbddUL, 0x8aa817f3UL, 0xaae45e53UL, 0xad5b07a2UL, 0x9774cd71UL, 0xc049191fUL, 0xf6d1d016UL, 0x70354d7cUL, 0x43db8c90UL, 0xb8144fa2UL, 0x41499f33UL, 0xcd4457b7UL, 0xdfb6849cUL, 0x905b8413UL, 0x18a3e245UL, 0xeadd0103UL, 0x3ad74698UL, 0x69e9761eUL, 0xd5dca230UL, 0x2e8df755UL, 0xd9e558bfUL, 0xfcc1969fUL, 0xf7e18294UL, 0x3e536391UL, 0xeaeb746fUL, 0x9b78bf2cUL, 0xfa143eeaUL, 0xfef257eaUL, 0xa04d6189UL, 0xc9769b97UL, 0xd179c1eaUL, 0x25c1c725UL, 0xb8857e7fUL, 0xc87c315cUL, 0xd7f51198UL, 0xb2e444ddUL, 0xf8606a31UL, 0x38ff49bfUL, 0x30bba8a2UL, 0x5aae7c1aUL, 0x4522347fUL, 0x2c9a0f01UL, 0xda4ca17eUL, 0x54ea49e3UL, 0x11001bc4UL, 0x2d1ee42bUL},
    {0xd3111c2dUL, 0x8d8b8e61UL, 0xa1318e7UL, 0x52b098c0UL, 0x1f14d8b6UL, 0xe8a00c59UL, 0x9b145881UL, 0xbbb12396UL, 0x1e14d51dUL, 0xe789752dUL, 0xb8a9c42eUL, 0xcfb7fbaUL, 0x5d35628aUL, 0xbb492254UL, 0xa017a195UL, 0xe686957cUL, 0x6120ed60UL, 0x20244fd6UL, 0x3303419cUL, 0x37e33b4dUL, 0x4753af29UL, 0x9d612588UL, 0x9d8bbef8UL, 0x8f4731c1UL, 0xc777994cUL, 0xcdff2f01UL, 0x1ab78ea8UL, 0x7c33f5d0UL, 0x6d997787UL, 0xf09c63abUL, 0x6248e14aUL, 0x39e15461UL, 0x63576f97UL, 0x2bd110d9UL, 0x9f96c227UL, 0xa8a38a3bUL, 0x703a4576UL, 0xb350a4c0UL, 0x8e6ff0e4UL, 0x66731b85UL, 0xdb74f9e1UL, 0x4c129fe0UL, 0xd0a5a794UL, 0x30b860ebUL, 0xd245d60bUL, 0xc9ad04f5UL, 0x247dd4c1UL, 0xd64fe995UL},
    {0x7a8e173cUL, 0xa05913dbUL, 0xfcd788ddUL, 0x5373e05aUL, 0x2fe267edUL, 0xfac562dbUL, 0xdd71aadeUL, 0x887d3234UL, 0x76c9fa3cUL, 0xfd1f10eaUL, 0xf39e78daUL, 0x68298058UL, 0xd29adb5eUL, 0x3fce134dUL, 0x8cc8e51eUL, 0x95618048UL, 0xaea8100cUL, 0x4894467fUL, 0x2089dd7UL, 0x415eb17UL, 0x7db9df54UL, 0x21227380UL, 0x50740962UL, 0x7d39e922UL, 0x63205c7eUL, 0x787dc10cUL, 0x12205f93UL, 0x43985f7eUL, 0xfc713f56UL, 0x635fe2d9UL, 0x58e842cUL, 0x921b2866UL, 0x49ec79a0UL, 0x64b80c48UL, 0xfac8e801UL, 0x98f6ff9aUL, 0xbd235bfeUL, 0xfad8444cUL, 0x40f40eeeUL, 0x6917162aUL, 0x6cc5abc0UL, 0xc9ff9bd0UL, 0x5bbfb9f0UL, 0x3e73bd63UL, 0x382ab9ccUL, 0xfc0f1b78UL, 0x366366b9UL, 0x81050743UL},
    {0x9a201e2cUL, 0x3ad3374bUL, 0xdcd9bff7UL, 0x242b1d7aUL, 0xf64988cbUL, 0x8047717eUL, 0xf8e72698UL, 0x41a86afUL, 0x4bbd6a01UL, 0x8f3b4cf8UL, 0x58573fc5UL, 0x80a8e4f0UL, 0x1c19524fUL, 0xe2c41286UL, 0x64de462UL, 0x9ea4c51dUL, 0xaf12ca3eUL, 0x108e4a31UL, 0xc4bff32fUL, 0x2d1d62f0UL, 0x30ee4477UL, 0x7cb25935UL, 0xf65f90f8UL, 0x7aea5c2aUL, 0x24335723UL, 0x2b2b19dUL, 0x58074ab8UL, 0x7937df7dUL, 0x20d706e2UL, 0xf4fa5acdUL, 0x3938b1eeUL, 0xe9ddcf8eUL, 0xa13290d4UL, 0x5d62a62UL, 0x693ac09dUL, 0x74a0298bUL, 0x38cbf0e0UL, 0x43c31dc0UL, 0x98ce4e3aUL, 0x4df74743UL, 0xc0adb0d9UL, 0xe8f9db49UL, 0x744a4f8bUL, 0x486bb9d8UL, 0xdfd65b24UL, 0x2d897956UL, 0x174fefd7UL, 0x44ca4f46UL},
};

static unsigned short f4(long a0, unsigned short a1, unsigned char a2);
static unsigned long f7(signed char a0, unsigned char a1, signed char a2);

static unsigned short f4(long a0, unsigned short a1, unsigned char a2)
{
    signed char v0 = (signed char)0x80000000UL;
    signed char v1 = (signed char)0xffffffffUL;
    unsigned long v2 = (unsigned long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned long f7(signed char a0, unsigned char a1, signed char a2)
{
    unsigned char v0 = 1128;
    unsigned char i1, i2, i3, i4;
    a1 = (unsigned char)(f4(((unsigned short)(2) * (unsigned short)(v0)), ((unsigned short)((unsigned short)(g_u32[3]) | (unsigned short)(g_u16[2])) >> ((t_u8[((unsigned short)(g_u8[0]) | 1) & 3]) & 15)), 0));
    return (unsigned long)((unsigned char)(*p_u32) | (unsigned char)(1 ? ((g_u32[0]) ? 0 : (t_s32[((unsigned char)(a1) | 1) & 3])) : (00 | (unsigned long)0)));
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
        fz_res[j * 8 + 4] = (unsigned long)f4((long)fz_in[j][12], (unsigned short)fz_in[j][13], (unsigned char)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((signed char)fz_in[j][21], (unsigned char)fz_in[j][22], (signed char)fz_in[j][23]);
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

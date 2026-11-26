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
    {0xe626UL, 0x939fUL, 0x2973UL, 0xf495UL, 0x4be4UL, 0x8ecfUL, 0x92eaUL, 0x9501UL, 0xf3faUL, 0xffffa1beUL, 0xfbebUL, 0x23c6UL, 0xcdd4UL, 0xd74dUL, 0x8000075cUL, 0x906dUL, 0xe1f3UL, 0x7fff88d6UL, 0x4c6dUL, 0xffffc907UL, 0x1b626UL, 0x4333UL, 0x6cbfUL, 0x80007fe9UL},
    {0xdead4eddUL, 0x5768UL, 0x140e6UL, 0x5b9bUL, 0xeecdUL, 0x387fUL, 0x80008c0aUL, 0x3c61UL, 0x9b5eUL, 0xec7eUL, 0x60feUL, 0xdead8022UL, 0xb472UL, 0x799eUL, 0x7fff5cb2UL, 0x7e7UL, 0x212UL, 0x7f07UL, 0x1cb01UL, 0x1b2b5UL, 0xcff7UL, 0xcd97UL, 0x143b2UL, 0x5104UL},
    {0x18042UL, 0xeac9UL, 0x9e87UL, 0x8000820bUL, 0xffffc190UL, 0xdead7d89UL, 0x5259UL, 0xe4eeUL, 0x2a81UL, 0x7301UL, 0xa513UL, 0x1d251UL, 0xd687UL, 0x25c8UL, 0xebb8UL, 0x912UL, 0xdde3UL, 0x32e6UL, 0x7427UL, 0xa324UL, 0x705fUL, 0xf48eUL, 0xf2b9UL, 0x7ceaUL},
    {0x305bUL, 0x7fff9d7fUL, 0xf5dcUL, 0xe846UL, 0x11f67UL, 0x16ef1UL, 0xc0e0UL, 0xdeadc121UL, 0xffff41c7UL, 0xafe6UL, 0x800092fdUL, 0x1bef1UL, 0x4438UL, 0xdead5268UL, 0xce0dUL, 0xb503UL, 0x1ff59UL, 0x542eUL, 0xcbacUL, 0x6ce0UL, 0xc577UL, 0x80ebUL, 0x3f21UL, 0xda6UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xa345f011UL, 0x100dd77eUL, 0xa5dfcf0aUL, 0xc72ae723UL, 0xb76d2b31UL, 0x1f3eae23UL, 0x44a7d7aUL, 0x6f64ab3cUL, 0x7f4a0f6UL, 0xbc46fa01UL, 0xf0c72a26UL, 0x8a8b118aUL, 0xc60df0a7UL, 0x2be74f4bUL, 0xd241ac40UL, 0x2a5f1143UL, 0x7b2d78e7UL, 0x4fd3277eUL, 0xfc4a9a15UL, 0xc0995701UL, 0x94babf76UL, 0xfc4f508fUL, 0x6a07ee3dUL, 0xd85b1e28UL, 0x4a80e0caUL, 0x590648b7UL, 0x5d12b1b5UL, 0xf31881a2UL, 0x4e304520UL, 0x457c876aUL, 0xa9b466c3UL, 0x68b6ddd6UL, 0xfc96e179UL, 0x9ed96367UL, 0xff7f6611UL, 0x3846d9cfUL, 0xd2552477UL, 0xa9c03c9fUL, 0x4b07ec37UL, 0x31a95cb3UL, 0xa3ce3578UL, 0xd2d22c5bUL, 0x58d4bb6UL, 0x89e63ac6UL, 0x247e5444UL, 0xab8a4b87UL, 0x65b4565eUL, 0xb6013599UL},
    {0xe302a3c3UL, 0xf2a3f8f8UL, 0x9521e161UL, 0x26bc2b92UL, 0x9870c297UL, 0xb608f507UL, 0xd181fb9cUL, 0xef4c3db6UL, 0x51e15f56UL, 0x44f1a095UL, 0x38819c89UL, 0x7f469059UL, 0xc30770d5UL, 0x6c0aac66UL, 0x22dc4e16UL, 0x6050632aUL, 0x8cfe7174UL, 0xde4fea02UL, 0x78f273cUL, 0xe66e2159UL, 0xd8b936f2UL, 0xd0c51117UL, 0x89a67216UL, 0x5f6e3c3UL, 0xd3592799UL, 0x58cf5728UL, 0x13372469UL, 0x4ce2d1f7UL, 0xa83c48b3UL, 0xcab9fcdeUL, 0x5b1037e5UL, 0x650e7206UL, 0xcc956147UL, 0xcbe4c3aeUL, 0x5e6d78f2UL, 0xf68acec2UL, 0x9ea5b96bUL, 0xbde5d597UL, 0x993461e8UL, 0xc56104dcUL, 0x3324fba0UL, 0x58e5086cUL, 0xe27b476bUL, 0xb486500eUL, 0x4e3930eUL, 0x50c5c420UL, 0x62c4f082UL, 0x9435ce2cUL},
    {0x5368cd58UL, 0x63e8d409UL, 0x42243371UL, 0x8f459201UL, 0x3119c6bcUL, 0xf4f3be7eUL, 0x96164cf7UL, 0xacf37fd2UL, 0xe1b2b9ceUL, 0x555b93d2UL, 0x2728b163UL, 0x7345b406UL, 0x4d3014b8UL, 0x498314f6UL, 0xf11baad8UL, 0x9406337cUL, 0x5e3e2b29UL, 0xab150448UL, 0x54832c23UL, 0x24705779UL, 0x6d1d1cefUL, 0x21a57479UL, 0xeb03acc4UL, 0xe77b0bbfUL, 0x18ea908eUL, 0xb611a574UL, 0xc802911UL, 0x723b5de0UL, 0xa3f4c61aUL, 0x8cad0be8UL, 0x9561a42fUL, 0x71fe7becUL, 0x5a4a8160UL, 0x168660cfUL, 0x6d064212UL, 0xf75e1395UL, 0x994b9a23UL, 0xa98bcf33UL, 0x228ddb17UL, 0x33f88af9UL, 0x27ab0a92UL, 0x58c245f8UL, 0x48941fe7UL, 0x40e906fbUL, 0xcb4ecb57UL, 0x6f49c77bUL, 0x78fd6805UL, 0xc3d19fc3UL},
    {0x3fc85fUL, 0x71f74486UL, 0x9728895cUL, 0x6c265082UL, 0x7dd7ab10UL, 0xf32980b0UL, 0x48524d11UL, 0x4ed7f159UL, 0xa6c75dffUL, 0x248046e6UL, 0x409b13d2UL, 0x32d15684UL, 0xe9da41faUL, 0xb0f441d6UL, 0xc8c3129aUL, 0x2fd6793dUL, 0xadab89bcUL, 0xc9d17ebUL, 0xe9fea619UL, 0x1ace04b3UL, 0x3c31b259UL, 0xfbb8d841UL, 0xe15f27bbUL, 0x77812d2aUL, 0x5e7f382eUL, 0x766656fbUL, 0x4e794fd0UL, 0x78df1b16UL, 0xa3907e4bUL, 0x2bef6777UL, 0x614dd28aUL, 0xe521cf23UL, 0x255a7282UL, 0xdfe9e9feUL, 0xc35f82e0UL, 0xd12ab259UL, 0x1af2e90UL, 0xbc9d1505UL, 0x79928650UL, 0x7e5a4edfUL, 0xed72988dUL, 0x36fa35adUL, 0x5c9216c2UL, 0x254ec4e2UL, 0xee3f2068UL, 0x9057da27UL, 0xc786c110UL, 0xd5273adfUL},
};

static unsigned long f0(unsigned short a0, signed char a1, long a2);
static short f2(unsigned short a0, unsigned short a1, signed char a2);
static unsigned short f4(unsigned long a0, unsigned long a1, long a2);
static unsigned short f7(unsigned long a0, signed char a1, unsigned long a2);

static unsigned long f0(unsigned short a0, signed char a1, long a2)
{
    short v0 = (short)0x10000UL;
    unsigned char i1, i2, i3, i4;
    if (g_u8[2]) {
        t_s16[0 & 3] = (short)(1 && ((unsigned short)(g_u8[3]) & (unsigned short)(a2)));
    } else {
    }
    for (i1 = 0; i1 < 4; i1++) {
    }
    return (unsigned long)(0);
}

static short f2(unsigned short a0, unsigned short a1, signed char a2)
{
    unsigned char i1, i2, i3, i4;
    g_s8[2] = (signed char)(g_s8[1]);
    return (short)((unsigned short)(f0(a0, a0, g_s32[2])) | 1);
}

static unsigned short f4(unsigned long a0, unsigned long a1, long a2)
{
    unsigned short v0 = (unsigned short)0x12345UL;
    unsigned short v1 = (unsigned short)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    (void)f2(0, 0, 0);
    return (unsigned short)(0);
}

static unsigned short f7(unsigned long a0, signed char a1, unsigned long a2)
{
    unsigned char i1, i2, i3, i4;
    g_s16[3] = (short)(f0(t_s16[0 & 3], 0x7fffffffUL, g_s8[2]));
    t_s32[0 & 3] = (long)((unsigned long)((unsigned char)(f4(a0, t_s8[0 & 3], t_u8[0 & 3])) + 01) & (unsigned long)(t_s16[0 & 3]));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned short)fz_in[j][0], (signed char)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (unsigned short)fz_in[j][7], (signed char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned long)fz_in[j][12], (unsigned long)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned long)fz_in[j][21], (signed char)fz_in[j][22], (unsigned long)fz_in[j][23]);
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

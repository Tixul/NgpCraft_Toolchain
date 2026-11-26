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
    {0xbab4UL, 0x29c4UL, 0xb57eUL, 0xe6aUL, 0x8650UL, 0xbf33UL, 0xffffa7b9UL, 0xc68UL, 0xc92aUL, 0x1f54dUL, 0x3917UL, 0x636cUL, 0xdbebUL, 0x2605UL, 0x1c7cUL, 0xcdaeUL, 0xffffef0aUL, 0x652bUL, 0x19610UL, 0x871fUL, 0x10491UL, 0xcfd7UL, 0xad23UL, 0xab62UL},
    {0xde78UL, 0x4fc7UL, 0xffffe9ceUL, 0x576aUL, 0x3048UL, 0x51e3UL, 0x9815UL, 0x7fff5186UL, 0xd674UL, 0x1af81UL, 0x32ffUL, 0xdead482eUL, 0xc04fUL, 0xf9b0UL, 0xc445UL, 0x7fffee50UL, 0x8000e1bcUL, 0x2e2dUL, 0xffff634cUL, 0x7e97UL, 0xdead2ca2UL, 0xd337UL, 0x8580UL, 0x9ef0UL},
    {0xb0a9UL, 0xdeadefaeUL, 0xdeadab1bUL, 0xdd04UL, 0x5f01UL, 0x1b7d5UL, 0x8d1dUL, 0x6e74UL, 0x972eUL, 0xa118UL, 0x8000eef5UL, 0x1cdeUL, 0xffff832dUL, 0x59ecUL, 0xb983UL, 0xd3b0UL, 0x5420UL, 0x99afUL, 0xa56UL, 0x189a7UL, 0x8000a6efUL, 0x7c24UL, 0xdead06a3UL, 0x6012UL},
    {0x8000df85UL, 0x1a1e7UL, 0x91d9UL, 0x10948UL, 0xb1a8UL, 0x1f3e6UL, 0xbc15UL, 0x89feUL, 0xb5b0UL, 0xa4abUL, 0x43dbUL, 0x1810UL, 0x800005ffUL, 0x6beUL, 0xc0f8UL, 0xea55UL, 0x7ffffab4UL, 0x7d53UL, 0xb3f0UL, 0xdead2f3dUL, 0x74fcUL, 0xffff8845UL, 0xdffUL, 0xa6deUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x41bbe3d5UL, 0x9c1b26d8UL, 0x3a57f9c7UL, 0x4ce31870UL, 0x99817d30UL, 0xa9e6502UL, 0xb66fd771UL, 0xde7c6b59UL, 0x7ca8d8eaUL, 0xbd385c7dUL, 0x974f9c3fUL, 0x344de979UL, 0x9ecf41cUL, 0x1d0b438fUL, 0xb1a5b13eUL, 0x4e67e085UL, 0x119f297UL, 0x10e99481UL, 0x43cdc26bUL, 0xdbbfd4f9UL, 0xdf86e771UL, 0x6a495b09UL, 0x47b70eadUL, 0xba94c546UL, 0x5716cbadUL, 0x7b110fffUL, 0x21641c50UL, 0x99c6c101UL, 0xbab80e6eUL, 0x3269db14UL, 0xde7cfff4UL, 0x5f4bd2bfUL, 0x6a06894eUL, 0x87ece4efUL, 0xfd83a482UL, 0x5b25f979UL, 0x8c43e59fUL, 0x94240216UL, 0x48b90e0UL, 0x77d51d1bUL, 0x36926133UL, 0x93852e6bUL, 0x9b88ddb4UL, 0xcd756351UL, 0x89f59375UL, 0xfbd65fd0UL, 0xe9675195UL, 0x538d6927UL},
    {0x778bf960UL, 0x43300eceUL, 0xea14d52eUL, 0xfc460ef4UL, 0x2bc89d4bUL, 0x3cb75fcbUL, 0xe9c2acbdUL, 0xd800dcdbUL, 0x7aef66a3UL, 0xad8e7fdfUL, 0xcf9991f1UL, 0x5d8f50acUL, 0x21b39bb5UL, 0xa8d822a6UL, 0xb93d10eeUL, 0xa3377362UL, 0x862f5520UL, 0x13cc80c7UL, 0x9dc47bd5UL, 0xbd6eb53UL, 0x9635fcdbUL, 0x10f2122dUL, 0xcd252d35UL, 0x3c282f80UL, 0xe55a831aUL, 0x897ab59aUL, 0x831410e8UL, 0xdb5e92d4UL, 0xe5179993UL, 0x2e23fbd6UL, 0x628582caUL, 0xd4fd89deUL, 0xfae4f0efUL, 0x8dfd377fUL, 0x4d645968UL, 0x33a2383aUL, 0xc4cd59edUL, 0x9308cceeUL, 0xc72d7350UL, 0xe05a611fUL, 0x5d84b7f0UL, 0x6b636ee3UL, 0x1f7b6e18UL, 0x783c404eUL, 0x3cfa41fcUL, 0xe98d84abUL, 0xb4db14d3UL, 0xa9a7460UL},
    {0xcd4c3929UL, 0x60b80e7aUL, 0xed4e2782UL, 0x75cca64bUL, 0x75519f91UL, 0xa6e69fddUL, 0x1e738d37UL, 0x564d864UL, 0xa4f1f6fbUL, 0xdc43e3b4UL, 0x254f201bUL, 0xb71495a8UL, 0xeb4ae990UL, 0x2a0b9c2fUL, 0x58326753UL, 0xdadbe82dUL, 0x1b41aa63UL, 0xd0b4840fUL, 0x6cf4b6d3UL, 0xe4960b59UL, 0x26a40ad5UL, 0x9c77fdbeUL, 0x2ad82adbUL, 0xd43aafe5UL, 0xcdff78cUL, 0x2520850UL, 0x6c50fb97UL, 0xe0370abbUL, 0x32e396b4UL, 0x3a975b0dUL, 0xfc7f776bUL, 0x96be1dafUL, 0x98b03336UL, 0x2c0dcfa8UL, 0xfd37f22dUL, 0x5f15d293UL, 0x6a4868c6UL, 0xed16605bUL, 0x84fb3bfeUL, 0x29725847UL, 0xd058dc7UL, 0xb807c86aUL, 0x99ebfcffUL, 0xf0a6af58UL, 0x84e22f5dUL, 0xe8142653UL, 0x1cc410fUL, 0x9eccd81dUL},
    {0xab4e66cUL, 0xac24ec2fUL, 0xa7659c11UL, 0x8e1cc661UL, 0xae4424c9UL, 0x33170ffdUL, 0x32bf6e54UL, 0x9a1916a2UL, 0xe5e397a7UL, 0xdf9e5226UL, 0x2e2bc0edUL, 0xd640795aUL, 0x84db819aUL, 0xb3862b96UL, 0x2f96af28UL, 0x5274247UL, 0x5795c768UL, 0xd4cc5ab2UL, 0xd163e24fUL, 0xa41727deUL, 0xcd39878eUL, 0x53bbb4d0UL, 0x8483b64cUL, 0xae6a7e0UL, 0x7d9b6d73UL, 0x30cacdacUL, 0xddf5d184UL, 0xa928484UL, 0xe8079e38UL, 0x56bf2543UL, 0x4a77cbdUL, 0xc4a7cf27UL, 0xbebc48caUL, 0x6fff3cc8UL, 0x9230c27fUL, 0x42d73a86UL, 0x3f967261UL, 0x33434818UL, 0x57b3180cUL, 0x92871f5bUL, 0x39196831UL, 0x97fccc14UL, 0x46de250cUL, 0x2f7d737bUL, 0xf18f00baUL, 0xee983a26UL, 0xa07a4f60UL, 0xd280a35fUL},
};

static signed char f1(unsigned short a0, unsigned short a1, long a2);
static long f4(signed char a0, unsigned char a1, long a2);

static signed char f1(unsigned short a0, unsigned short a1, long a2)
{
    unsigned long v0 = (unsigned long)0x10000UL;
    unsigned short v1 = (unsigned short)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    a0 = (unsigned short)((unsigned short)(a1) / ((unsigned short)((unsigned short)(7) / 1) | 1));
    p_u32 = &t_u32[((a0) & 31) & 3];
    return 00;
}

static long f4(signed char a0, unsigned char a1, long a2)
{
    signed char v0 = (signed char)0xffffffffUL;
    unsigned char i1, i2, i3, i4;
    if (1) {
        (void)f1(0, (1 ? (g_s8[0]) : (*p_u8)), 0);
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
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (unsigned short)fz_in[j][4], (long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((signed char)fz_in[j][12], (unsigned char)fz_in[j][13], (long)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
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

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
    {0x250cUL, 0x1d718UL, 0xf91aUL, 0xdead30b2UL, 0x85aaUL, 0x297fUL, 0x3e11UL, 0x53f8UL, 0xd814UL, 0xd7f9UL, 0x5a5cUL, 0xffffa280UL, 0x5bbaUL, 0xe1ccUL, 0xeb72UL, 0x9f01UL, 0x11e3fUL, 0x13620UL, 0x9d42UL, 0xffffb22eUL, 0xfa29UL, 0xffff5636UL, 0xea44UL, 0xdc5cUL},
    {0xb6e3UL, 0x9c3cUL, 0xf37bUL, 0xffff9847UL, 0x80002543UL, 0x8000ca72UL, 0x9c0eUL, 0xec7bUL, 0x8000255eUL, 0xbd19UL, 0xf779UL, 0x1dce7UL, 0xf081UL, 0xfea8UL, 0x71feUL, 0x7fff4154UL, 0xffffc74eUL, 0x6278UL, 0x21ffUL, 0x155aaUL, 0x7fffa6b3UL, 0xb25dUL, 0xbb0cUL, 0xfc2cUL},
    {0xdead886fUL, 0x5347UL, 0xdeadbc60UL, 0xd277UL, 0x8000ae41UL, 0x15329UL, 0xbaefUL, 0xbb65UL, 0x5f0cUL, 0xf59fUL, 0x80000edaUL, 0x7fff72c5UL, 0x4262UL, 0x5106UL, 0x756fUL, 0x2145UL, 0x2c3dUL, 0xdead8cbaUL, 0xdead13a0UL, 0x7ffff44fUL, 0xffff1cd4UL, 0xcc96UL, 0xbb78UL, 0x59eaUL},
    {0x18142UL, 0xe9f1UL, 0x82dcUL, 0x16817UL, 0x8643UL, 0x7e82UL, 0xe0a0UL, 0xb35UL, 0x96fbUL, 0x7fff54e7UL, 0xdaecUL, 0xace8UL, 0x8d6eUL, 0xc906UL, 0xdead7c62UL, 0x4da6UL, 0xe2bcUL, 0x8000f1d7UL, 0x74aUL, 0x1360UL, 0xdead6d41UL, 0x7fff2426UL, 0x3af0UL, 0x3e59UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xe8839e99UL, 0x962a2eeaUL, 0x9b5d4e34UL, 0x3126b4daUL, 0xe92f71eUL, 0xc953cea2UL, 0x8080c3d8UL, 0xecdb26b3UL, 0x70554748UL, 0x379c869fUL, 0x4643d3ecUL, 0xe60b34ffUL, 0x5ec124afUL, 0xfff372fbUL, 0xeed5ed14UL, 0x9d70b1e3UL, 0x870daacdUL, 0xe3861851UL, 0xe5421f8dUL, 0x2726489UL, 0xb3744f26UL, 0x26f3eee4UL, 0x8fa6868bUL, 0x189019d1UL, 0x2c269ea4UL, 0x3fcc88d8UL, 0x5e963ff1UL, 0xbb690187UL, 0xcb2ac259UL, 0x988a0225UL, 0xd3c5096bUL, 0xd9f2aaa8UL, 0x9097d35bUL, 0xf6f61f3aUL, 0x91e9789aUL, 0x43cbb3cdUL, 0x595e13e1UL, 0xc611b9bfUL, 0xeb5e61dcUL, 0xbae9c3d1UL, 0x4eb7a586UL, 0x676dacddUL, 0x123da64UL, 0x8752f6a6UL, 0xd8f53f2dUL, 0x1e73e457UL, 0x58a166c5UL, 0x5f4d3032UL},
    {0x3d239ce7UL, 0xdafa2723UL, 0xd03d2311UL, 0xfcb5d9b0UL, 0xd195af28UL, 0x2b9c7c37UL, 0x6f1dc06cUL, 0xd7b400eeUL, 0x31a129fcUL, 0xbeae6ca8UL, 0x73e01665UL, 0xed981ae2UL, 0x6463e386UL, 0x2e156fafUL, 0x8fba1d70UL, 0x77e6c24dUL, 0x925e6003UL, 0x711097f0UL, 0x828998edUL, 0xaf780ce6UL, 0x6f672a74UL, 0x42cf8093UL, 0x90a11d5dUL, 0x240cabacUL, 0xaf68484bUL, 0xab41302bUL, 0xc27d66eaUL, 0x1ad9c132UL, 0xcfe2c351UL, 0x8f93deedUL, 0xb04c8607UL, 0x577bf1d1UL, 0xf764f0a9UL, 0x35d3864fUL, 0x4f0ed54cUL, 0x771d86f9UL, 0xd9d42d09UL, 0x9f7ff30fUL, 0x9d81865fUL, 0xbb97d856UL, 0x72ac128aUL, 0x16bb4bUL, 0x6d35afdeUL, 0x50c28a3eUL, 0xe1237fd3UL, 0x684bfb0UL, 0xa2ac5611UL, 0x9086e3ebUL},
    {0xad68c997UL, 0x1895a8fcUL, 0xe6ae2607UL, 0xf03628a9UL, 0xdaec733fUL, 0xeb345ef6UL, 0x2c146426UL, 0x7d9a7d8eUL, 0x25717660UL, 0xda2179a9UL, 0x7754a01fUL, 0x4d065b8UL, 0xb5592401UL, 0x5bc1efa8UL, 0x578f21a7UL, 0x6615731cUL, 0x5da781c8UL, 0xf3f16442UL, 0x504cf64aUL, 0x3a882ffbUL, 0x8d640731UL, 0xff5db1b2UL, 0xa529011bUL, 0x3bdc861fUL, 0xed13bc76UL, 0x6fa405c5UL, 0x531da058UL, 0xdabf5e64UL, 0xf0e28182UL, 0x8e29d254UL, 0xc6f5337dUL, 0xdfc8d76fUL, 0xa4e2ef9eUL, 0xdcfde2c6UL, 0xc1f64573UL, 0x38beb131UL, 0xc69942d1UL, 0x4e1f84d4UL, 0x5b97bb8UL, 0x46745c54UL, 0x52e3eabeUL, 0x57504e83UL, 0xfffc7fcbUL, 0x446a834cUL, 0x2f26cdf9UL, 0x2ade0d60UL, 0xb5592217UL, 0xd3c50253UL},
    {0xc3470a51UL, 0xd35551e1UL, 0x381f7b84UL, 0x342d1598UL, 0x94bba779UL, 0x49c6c413UL, 0xa290314aUL, 0x72113a50UL, 0xfddc3bbaUL, 0x48ca0d12UL, 0xbf49c3afUL, 0x51cc7275UL, 0xd22d9bbbUL, 0x373af744UL, 0x346bcf08UL, 0x76bb9d18UL, 0x60b2feaeUL, 0x905eead8UL, 0x3ad56637UL, 0xb5c37e5dUL, 0x1be7728eUL, 0x78067a4bUL, 0xf66f8b96UL, 0x1a70cf4bUL, 0x19ea070UL, 0x1ef6dc5aUL, 0x27fefd71UL, 0xfdec8502UL, 0x5838e818UL, 0x5075b07bUL, 0x1a307416UL, 0xc0074075UL, 0xea416de4UL, 0x61fe47e7UL, 0xffc3544dUL, 0x8aae21d9UL, 0x3b824ef8UL, 0x1f6e58b9UL, 0x969cab08UL, 0xaa87167fUL, 0xf2369e3eUL, 0xe9a9031dUL, 0xc173a562UL, 0xeefb18b6UL, 0x1d93402UL, 0xe849ccd6UL, 0x3ac40ffdUL, 0x8e497f84UL},
};

static short f0(long a0, unsigned long a1, short a2);
static unsigned short f2(unsigned long a0, short a1, long a2);
static unsigned short f7(unsigned long a0, long a1, unsigned long a2);

static short f0(long a0, unsigned long a1, short a2)
{
    unsigned char i1, i2, i3, i4;
    t_u32[0 & 3] = 00;
    return 00;
}

static unsigned short f2(unsigned long a0, short a1, long a2)
{
    long v0 = (long)0x10000UL;
    unsigned char i1, i2, i3, i4;
    (*p_u8) = (unsigned char)(7);
    (*p_u8) = (unsigned char)((unsigned short)(*p_u32) / ((unsigned short)((unsigned char)(*p_u8) * (unsigned char)(255)) | 1));
    return 00;
}

static unsigned short f7(unsigned long a0, long a1, unsigned long a2)
{
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[1 & 3];
    if (1 & 31) {
        if (f2(0, 0, 0)) {
        } else {
        }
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (unsigned long)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (short)fz_in[j][7], (long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned long)fz_in[j][21], (long)fz_in[j][22], (unsigned long)fz_in[j][23]);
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

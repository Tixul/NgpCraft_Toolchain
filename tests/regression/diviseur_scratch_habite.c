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
    {0xb0b7UL, 0x62f3UL, 0x7fffb3c5UL, 0x1558UL, 0xffff42b0UL, 0x1a775UL, 0x1521dUL, 0x68e1UL, 0x9398UL, 0xf6d7UL, 0x193bfUL, 0x14c24UL, 0xce8dUL, 0x11da7UL, 0x7fff89e2UL, 0x6da5UL, 0x7ffff414UL, 0x281UL, 0x80009c45UL, 0x8202UL, 0x4b0aUL, 0xf84eUL, 0xffff3e82UL, 0x7fff73b3UL},
    {0x169c4UL, 0xdeadf5aeUL, 0xb47dUL, 0x7900UL, 0x4990UL, 0xb7d1UL, 0xffffa3dbUL, 0x3f91UL, 0xa378UL, 0x14696UL, 0x3417UL, 0x2edaUL, 0x8c07UL, 0x80aeUL, 0x5f29UL, 0x551eUL, 0x107c8UL, 0x8035UL, 0x1fb0UL, 0x5ddaUL, 0x113cfUL, 0x1619bUL, 0x2405UL, 0x7fff5b61UL},
    {0x8ec2UL, 0x8fe6UL, 0xd89aUL, 0x53a2UL, 0x7f7UL, 0x2cdbUL, 0x385dUL, 0xffff2d6eUL, 0x41f8UL, 0x1d58dUL, 0xb886UL, 0x7fff3155UL, 0xffff0df0UL, 0x8000a5c2UL, 0xb7caUL, 0xdeadeb36UL, 0xd778UL, 0xf53cUL, 0xfb67UL, 0x593aUL, 0x10390UL, 0xffff7da3UL, 0x7fff2d39UL, 0x8978UL},
    {0xdead62aaUL, 0x775UL, 0x89abUL, 0xb93dUL, 0x1cfaUL, 0x138b5UL, 0x572dUL, 0xffff2a3bUL, 0x16340UL, 0xdeadd907UL, 0x7600UL, 0xa15eUL, 0xdead48cfUL, 0xa22cUL, 0xcd26UL, 0xee32UL, 0xd07dUL, 0xc6dfUL, 0x2f52UL, 0x69b3UL, 0x5df2UL, 0xffff5ac4UL, 0x1e07fUL, 0x80006e50UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x678e089eUL, 0x261a2488UL, 0x281418daUL, 0x873401bUL, 0xea2b82f7UL, 0x6a8f2e04UL, 0x14843cdcUL, 0x43a94b84UL, 0xcf2bc060UL, 0x68891128UL, 0x2ac63fc6UL, 0x6fcf6498UL, 0x65f66665UL, 0x17efa5fbUL, 0x728bac46UL, 0xcb3de16UL, 0xe2cecbd9UL, 0x2c93b634UL, 0xa08a5391UL, 0xc9dc2b6UL, 0x87d664afUL, 0x89a1b56aUL, 0x6e8a6a85UL, 0x98703098UL, 0x6947461cUL, 0x70a3f7c3UL, 0x21f997c2UL, 0x4e6ce1ebUL, 0xb01c4ec8UL, 0x93731e6UL, 0x9daeb69aUL, 0xdc79617dUL, 0x1dfbf21fUL, 0xab912fd7UL, 0x2ee0ed72UL, 0xac9b5972UL, 0x5d3ebbaaUL, 0xd4f2e4c8UL, 0xbc3b044eUL, 0x4b480f4bUL, 0xfef0fffeUL, 0x87ac041dUL, 0x9981d5a8UL, 0x5a294a07UL, 0xf97cbac3UL, 0x6a52d61fUL, 0xb36ccc35UL, 0xe701bb1dUL},
    {0x2f2662a1UL, 0x4a57b3bdUL, 0x8306db25UL, 0x4b48846bUL, 0x15b45c30UL, 0xbff984faUL, 0xf5cdc5ccUL, 0x76cd0f3bUL, 0x5bf68462UL, 0xe0272bfbUL, 0xbb5aabfdUL, 0x9c75374bUL, 0x2c1697d5UL, 0x59b70c6fUL, 0x21c9e94eUL, 0x59a59f8cUL, 0xa81f76feUL, 0xc725af12UL, 0xe5af97cbUL, 0xc91adeb7UL, 0xcea03756UL, 0xa7af23e3UL, 0x4d72682eUL, 0xdd6d4d2aUL, 0xbf89c246UL, 0xe61e490cUL, 0x97789603UL, 0x109a7935UL, 0x39bf81cUL, 0xaa41401UL, 0x5b45f73eUL, 0x60ee2acbUL, 0x91f4c1ecUL, 0x7ea5957aUL, 0x9ecf15ebUL, 0xfc3e08fdUL, 0xb88d055aUL, 0x5c24a042UL, 0xb7be3e55UL, 0xd3ca1a4bUL, 0x3b2980ffUL, 0x95500e83UL, 0xeb5bb38dUL, 0x89e222bUL, 0xcd564bb9UL, 0x11ca8316UL, 0xea3336a6UL, 0xf52452e2UL},
    {0xcace9e8UL, 0x95249dbfUL, 0xd3d2555UL, 0x68635b50UL, 0xd2666803UL, 0x84e0f9c1UL, 0xa63dcdecUL, 0x28ed969bUL, 0xc92665c3UL, 0xca1d4c13UL, 0x8112645fUL, 0x4f7dde39UL, 0xacd39e30UL, 0x720e0028UL, 0x72aa4f09UL, 0xebb5cd9UL, 0x170df7b7UL, 0x5ec2bcc1UL, 0x8676accUL, 0xd2d2e450UL, 0xc52cbf87UL, 0x6d7af2e6UL, 0x7bdc18efUL, 0x2bb55f77UL, 0x69b88cafUL, 0x1a37f785UL, 0x6cf45f69UL, 0x25169f8dUL, 0xfa88ddf2UL, 0x71ffb93UL, 0x5bc0b1a1UL, 0x209eeadeUL, 0x95c939d9UL, 0xb1061fd6UL, 0x5e8a83b2UL, 0x1ab4a6a4UL, 0xd99ddcc5UL, 0xe0e3bf8aUL, 0xab99e0d9UL, 0x632b7c4UL, 0x2e11002UL, 0x64c6c651UL, 0xa1837439UL, 0x2c70b168UL, 0xf343ec7fUL, 0x8a9712caUL, 0xc1bd7a9dUL, 0x8910fbbUL},
    {0xfd2550a0UL, 0x23d70194UL, 0xfd4ad449UL, 0xdd7ac1ebUL, 0x6f70ee6dUL, 0xf8dadf5eUL, 0xf5a5729UL, 0xb1936fc7UL, 0x5124f799UL, 0x81b10f0cUL, 0x172e30c5UL, 0x4645c007UL, 0x2f15eb30UL, 0x88edfdd6UL, 0xfef351dcUL, 0x8145b3bbUL, 0x9151288bUL, 0x76022402UL, 0x2a73e68bUL, 0xda7bd154UL, 0xb697193bUL, 0x32396476UL, 0xa2951a81UL, 0x5554047aUL, 0x752987bbUL, 0x6de665e9UL, 0x7c25cc0bUL, 0x66d58c62UL, 0x7594b284UL, 0x37d66f1eUL, 0x26b68e34UL, 0xc569030dUL, 0x759b66ecUL, 0xf7ad465eUL, 0x14ab3f0dUL, 0x20fcd542UL, 0x20a64289UL, 0x2dbbaf34UL, 0xa81ec01fUL, 0x9fdca5bdUL, 0x6feb55fdUL, 0x165b782cUL, 0x6f3decb1UL, 0xcaf3a04UL, 0xfec04b84UL, 0x759d865aUL, 0xf30ea5deUL, 0xc4c5b497UL},
};

static unsigned char f0(unsigned long a0, short a1, unsigned char a2);

static unsigned char f0(unsigned long a0, short a1, unsigned char a2)
{
    unsigned short v0 = 05;
    unsigned long v1 = (unsigned long)0x12345UL;
    signed char v2 = 04660;
    unsigned long v3 = (unsigned long)0xffffU;
    unsigned char i1, i2, i3, i4;
    a0 = (unsigned long)((unsigned long)((signed char)(a1) >> ((t_s16[(7) & 3]) & 7)) >> ((g_s8[1]) & 31));
    v0 = (unsigned short)((unsigned short)(t_s16[((unsigned short)(t_u16[(*p_u16) & 3]) | (unsigned short)0) & 3]) * (unsigned short)(t_u8[((unsigned long)(g_u8[2]) << ((g_s8[1]) & 31)) & 3]));
    for (i1 = 0; i1 < 4; i1++) {
        g_u8[1] += (unsigned char)((a1) ? ((unsigned long)(g_s16[1]) >> 0) : 0);
        for (i2 = 0; i2 < 5; i2++) {
            (*p_u8) = (unsigned char)((unsigned long)((short)((unsigned char)(v0) ^ (unsigned char)0)) - (unsigned long)(((unsigned char)(g_u8[3]) / ((unsigned char)(*p_u32) | 1)) ? ((long)(v2) >> ((*p_u8) & 31)) : ((unsigned long)(t_u32[((unsigned short)(v3) % ((unsigned short)(g_s16[0]) | 1)) & 3]) | (unsigned long)(t_u32[((signed char)(a0) > (unsigned long)0) & 3]))));
            t_u16[0 & 3] = (unsigned short)((unsigned char)((unsigned char)(7) ^ (unsigned char)(g_u32[0])) << (((unsigned short)(g_s32[0]) * (unsigned short)(t_s8[((unsigned char)(*p_u16) % 1) & 3])) & 7));
        }
    }
    if (1 & 31) {
    } else {
    }
    return (unsigned char)(*p_u16);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (short)fz_in[j][1], (unsigned char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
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

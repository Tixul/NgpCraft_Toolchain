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
    {0x2e09UL, 0xec58UL, 0x500eUL, 0x339UL, 0xe37aUL, 0xdd69UL, 0x7fffe07eUL, 0x9d76UL, 0xba53UL, 0x80000b34UL, 0xdead2f68UL, 0x8666UL, 0x104f4UL, 0xf929UL, 0x80009c87UL, 0x1240UL, 0x709cUL, 0x837eUL, 0x7fffab71UL, 0x2353UL, 0x2cd1UL, 0x406eUL, 0x3a0cUL, 0x6952UL},
    {0x7fffabf0UL, 0x9b44UL, 0x3f10UL, 0x6eedUL, 0x5f07UL, 0x1955UL, 0x2bfcUL, 0xb13eUL, 0x3678UL, 0x14f08UL, 0xdeadc61dUL, 0xd44UL, 0x85c2UL, 0xd80UL, 0xc5baUL, 0xceb4UL, 0xa41cUL, 0xdead5058UL, 0xa714UL, 0x4025UL, 0xdead5a2aUL, 0x2d49UL, 0x9b4bUL, 0x6781UL},
    {0x7fff1c9fUL, 0xffff67a5UL, 0xaa9dUL, 0x6beaUL, 0xd259UL, 0xdb2UL, 0x5ffUL, 0x12ab9UL, 0x91b7UL, 0x7f95UL, 0xb452UL, 0x15132UL, 0xffff4143UL, 0x48bbUL, 0x7301UL, 0x8c2aUL, 0x7fff8911UL, 0xffffd3cbUL, 0x66f3UL, 0xdead3e1bUL, 0x30edUL, 0x7fffbb57UL, 0x243fUL, 0x270eUL},
    {0x69fbUL, 0x6323UL, 0xd063UL, 0x93acUL, 0xef94UL, 0x1e5fUL, 0x565bUL, 0xf2a8UL, 0xda44UL, 0xdeade01eUL, 0x1ac8fUL, 0x1b1fdUL, 0x1f5e7UL, 0x8995UL, 0xd0cUL, 0x1f4bfUL, 0xf071UL, 0x7606UL, 0x5e0dUL, 0x9443UL, 0x693fUL, 0x320dUL, 0x3ecaUL, 0x7f38UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xbcfe70eeUL, 0x1b8bdfeeUL, 0xdf200bf0UL, 0xc7e4698bUL, 0x805ebde3UL, 0x1128a346UL, 0x65a2c746UL, 0x3c288279UL, 0xd4d6ef80UL, 0xe5da5141UL, 0x56d9ac6UL, 0xebc67d2fUL, 0x199cd962UL, 0x555e51faUL, 0xd907d967UL, 0x732e65edUL, 0x603f3d9dUL, 0x3b911af1UL, 0xf5c516e0UL, 0xc6df1347UL, 0x97a9576UL, 0x577cc365UL, 0x8bd78d7dUL, 0x761e3eeeUL, 0xb779d1c3UL, 0x1a0d9742UL, 0xe9f2a115UL, 0x847212d5UL, 0x557edafcUL, 0xab012fa3UL, 0x6ef587afUL, 0xfbdbf72dUL, 0x85364f36UL, 0x300c9dc2UL, 0xf80f4fbcUL, 0xef8d91e9UL, 0xa49915d3UL, 0x985ef84UL, 0x3ba166e1UL, 0xc0e34c06UL, 0xa371baeUL, 0x940a90cdUL, 0xce164eceUL, 0xa55360bbUL, 0x1d57aa39UL, 0xfc8e137fUL, 0x6cf5a82aUL, 0x769c3c2cUL},
    {0xe3f470c7UL, 0x91d19100UL, 0xc548e12aUL, 0x3ccc05adUL, 0x4d69990bUL, 0x36085667UL, 0x4ba0a510UL, 0x4302f5feUL, 0x9a5a3cbeUL, 0x87d94870UL, 0xbc33f4ffUL, 0xcc6b482eUL, 0x92aafdeaUL, 0x8a0c0d6aUL, 0x57cc7c32UL, 0x1a563a29UL, 0xc559a672UL, 0x774c48ccUL, 0xf4c625fUL, 0x5bce2893UL, 0xa1b8b53aUL, 0x813c15e9UL, 0x401b3d96UL, 0xde4621c9UL, 0x376d6454UL, 0x88c74384UL, 0xbc5abbeaUL, 0xfe9369f9UL, 0x3657be3cUL, 0xb0801abbUL, 0xe6093c12UL, 0xd39b1f7fUL, 0x63eef11dUL, 0x9a299268UL, 0x6d27ef9dUL, 0xe468b2f1UL, 0x21f7176bUL, 0x5c58e24fUL, 0xf2ed2278UL, 0x8c4f848cUL, 0xfbaaf315UL, 0x4c226a8cUL, 0x2e9b11bbUL, 0x6c7a3c17UL, 0x5bfa217bUL, 0xa3ddde5cUL, 0xcc688d54UL, 0xc570ced5UL},
    {0xf6ce6cb5UL, 0x258908e6UL, 0xed6e11dcUL, 0xa06899e5UL, 0x934fb4e3UL, 0xd9f37176UL, 0x47b67993UL, 0x24184f63UL, 0x61bfd8b9UL, 0x49cbfaabUL, 0xec448bd5UL, 0xa432d1edUL, 0xf9d51996UL, 0x1cb84e0fUL, 0x6c9644bbUL, 0x2815a07UL, 0xd89100e2UL, 0xa144d3ecUL, 0x326fa1a5UL, 0xb07bf443UL, 0xa811f7e8UL, 0x5be706abUL, 0x271a6d2UL, 0x9f08c485UL, 0x52af809eUL, 0xd5241941UL, 0xe3c3c696UL, 0xe5c3def3UL, 0x7eb0d976UL, 0x48042655UL, 0x24e06b1dUL, 0xe3f6cd48UL, 0x52665233UL, 0x20536ad8UL, 0xad3f72b7UL, 0x48848a7bUL, 0xd19168c8UL, 0x9b7cbc71UL, 0x8c06d548UL, 0x45ef9623UL, 0xdaa3dfd3UL, 0x1a8cebbaUL, 0x2002a31fUL, 0x29758d5dUL, 0x3e5080d1UL, 0xced9a5e3UL, 0x347a4ed1UL, 0x98660453UL},
    {0x203b8fa4UL, 0x6c0f4a73UL, 0xe19f19b1UL, 0x7ec89527UL, 0x3bc798d3UL, 0x6023f47cUL, 0xce57f60aUL, 0x67ee2824UL, 0x54f9f224UL, 0x7e8b7e34UL, 0x5e85c1c5UL, 0x8b1efed4UL, 0xe854f6abUL, 0x8d12f1cbUL, 0x8e6fa27fUL, 0x72629cb2UL, 0x7a7aff28UL, 0x51315649UL, 0xc0ceffceUL, 0x9f099937UL, 0x467689b8UL, 0x8779e9e8UL, 0x5756e246UL, 0x874fc55bUL, 0xcc61144cUL, 0x4faebcfbUL, 0xb7cf5692UL, 0xe5f0271cUL, 0x9846c930UL, 0x8fca393eUL, 0xe8118136UL, 0x78fc07bbUL, 0x8ccff6a6UL, 0x71c4937eUL, 0x258cd124UL, 0x7621299UL, 0xc0013e48UL, 0xfd8c1d2cUL, 0x2fb8ba21UL, 0x69ba278UL, 0xac85886dUL, 0x89c2ed53UL, 0x3dc9d6cdUL, 0x205ca3a5UL, 0x62a28363UL, 0xe1b7add0UL, 0xffcccb64UL, 0x39fdad3UL},
};

static unsigned char f1(unsigned char a0, signed char a1, unsigned char a2);
static unsigned long f2(long a0, unsigned char a1, short a2);

static unsigned char f1(unsigned char a0, signed char a1, unsigned char a2)
{
    unsigned char v0 = (unsigned char)0xffffU;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 5; i1++) {
        for (i2 = 0; i2 < 2; i2++) {
            (*p_u8) = 00;
        }
    }
    return 00;
}

static unsigned long f2(long a0, unsigned char a1, short a2)
{
    unsigned short v0 = 03;
    long v1 = (long)0xffffU;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        if (00 | 1) {
            t_s32[((unsigned char)(*p_u8) >> ((a0) & 7)) & 3] = 00;
        } else {
            v0 = 00;
        }
    }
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
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned char)fz_in[j][3], (signed char)fz_in[j][4], (unsigned char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((long)fz_in[j][6], (unsigned char)fz_in[j][7], (short)fz_in[j][8]);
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

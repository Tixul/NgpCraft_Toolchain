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
    {0x243aUL, 0x8c73UL, 0x7d63UL, 0xff5UL, 0xcb61UL, 0x28d8UL, 0x8f43UL, 0x7b7bUL, 0x832dUL, 0x981cUL, 0x942eUL, 0x80006e6fUL, 0x9ab9UL, 0x3444UL, 0x7932UL, 0xdeadc4ecUL, 0xf566UL, 0x9a9bUL, 0x71f2UL, 0x361fUL, 0xd2f1UL, 0xcf9UL, 0x80000585UL, 0xffffc3a7UL},
    {0xffff1f9fUL, 0xfc75UL, 0xc292UL, 0x788aUL, 0x4e87UL, 0xe5a7UL, 0xa6a9UL, 0x4531UL, 0xb118UL, 0x7f13UL, 0x210eUL, 0xdead9efbUL, 0xdead2c9fUL, 0xffffd181UL, 0x9bf8UL, 0xdf7fUL, 0x7160UL, 0xf7d7UL, 0x7fff38a7UL, 0x8000396eUL, 0x42adUL, 0x1e8e5UL, 0x7479UL, 0xcb36UL},
    {0xb19dUL, 0xf93bUL, 0xdead3710UL, 0xd5b2UL, 0x6851UL, 0xc233UL, 0xffffa48aUL, 0x1badUL, 0x30f1UL, 0x2d66UL, 0x8000dd8cUL, 0x66ccUL, 0x1d16UL, 0xcb4cUL, 0xb023UL, 0xcbaaUL, 0xb881UL, 0x60d2UL, 0x5b90UL, 0xc1afUL, 0x1724UL, 0x4419UL, 0xb281UL, 0x15d14UL},
    {0x14b21UL, 0x19e6eUL, 0x7d54UL, 0x53a2UL, 0x80009f08UL, 0xffffb6aeUL, 0xb09cUL, 0xa29bUL, 0x5b71UL, 0x7fff8c66UL, 0x954fUL, 0x80006ed8UL, 0x84c3UL, 0x9d18UL, 0xe0e1UL, 0x7fff3400UL, 0x9a8dUL, 0xdee2UL, 0x691cUL, 0xdbf3UL, 0x3906UL, 0xdeada747UL, 0xe9a4UL, 0x845cUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x385ac707UL, 0x95d128dUL, 0xe688c7f5UL, 0x4c930d7aUL, 0x2aececc2UL, 0x354f7c73UL, 0x67d6b17bUL, 0x32c70d55UL, 0x7cbde1d3UL, 0x6db034d6UL, 0xd6b6c069UL, 0xdd53de1eUL, 0x35e30b2fUL, 0xf2c803c8UL, 0xc5e4e8adUL, 0xae8fb7a0UL, 0x78134a36UL, 0xf61c486cUL, 0xab326d69UL, 0xb0b27453UL, 0xcb977a77UL, 0x11185ed8UL, 0xd862e99aUL, 0xf43b327eUL, 0x4c78e01fUL, 0x6fc070beUL, 0xb04c1ff5UL, 0xc290b149UL, 0x1b36341UL, 0x28dd49e8UL, 0x7fb6d78dUL, 0xedd75846UL, 0x43efac74UL, 0x7e91196fUL, 0x3551dae8UL, 0x9f475a22UL, 0x10875461UL, 0x9129dcdfUL, 0x5c502285UL, 0x9191cb3aUL, 0x7890e59eUL, 0x8a4e268UL, 0xe9a1c56fUL, 0x126e89f0UL, 0x879093d1UL, 0x1b73da3aUL, 0xef8b0890UL, 0xf6f34b5cUL},
    {0xb7b1cb96UL, 0xe1a16aadUL, 0x2e7ee5fdUL, 0xa3703138UL, 0x61f7a6b0UL, 0x3d4ec886UL, 0xf8d7961eUL, 0x92af34dbUL, 0xf296adaUL, 0x944a784eUL, 0x272cb60aUL, 0xbb432538UL, 0x6f069cf4UL, 0xca88dd95UL, 0xdaf5c458UL, 0xdba610eUL, 0xe4de6187UL, 0xa89af341UL, 0x4f03bf82UL, 0xf7459eb8UL, 0xa0a19a5fUL, 0xc9f9a02cUL, 0x99e7c590UL, 0x38da6f04UL, 0xdd2db115UL, 0x2bed9e88UL, 0xcc7b4cb6UL, 0xccc8c93fUL, 0xa9859ff4UL, 0xed3b3983UL, 0x4a35e80fUL, 0x64dda738UL, 0xf69ca3d4UL, 0x47f7ef80UL, 0x2753e99dUL, 0x488ee35aUL, 0xe6423fbbUL, 0x4283e274UL, 0xc1545b4aUL, 0x54a9f184UL, 0xda5db888UL, 0xaaf0f26UL, 0x32c2848cUL, 0x5fcf9d3eUL, 0x609aa1fUL, 0x4e289b82UL, 0x59d24abaUL, 0xc0cea003UL},
    {0x547e6f23UL, 0xb634a447UL, 0x835d510UL, 0xaa7a1c01UL, 0xe58af0b0UL, 0x7a306f79UL, 0x1d86e677UL, 0x548f48c0UL, 0x1e2a0084UL, 0xe9ff607eUL, 0x6341acffUL, 0xf4e940dbUL, 0x54090949UL, 0x70bac6e3UL, 0xb7fa91f4UL, 0x8f5cb89dUL, 0x695f2517UL, 0xb00ea027UL, 0x3d738411UL, 0xea7b98baUL, 0x489d5151UL, 0xd8514656UL, 0x5cb85b8aUL, 0x20b39010UL, 0xeec21357UL, 0xcc8a8b37UL, 0x9cfc6aacUL, 0xb0b47d60UL, 0x90478c47UL, 0x9432e349UL, 0x84fc4a35UL, 0xfebe8ae8UL, 0x47cbcdb6UL, 0xe2c9092bUL, 0x1cab4990UL, 0xf75089f7UL, 0x8df86ea8UL, 0x4cc7fe1fUL, 0xcfce0304UL, 0xa47cb265UL, 0xefcd2ed1UL, 0xdd817e5bUL, 0x64690e42UL, 0x7f674ab7UL, 0xa0883dddUL, 0x85d7387eUL, 0xb3908691UL, 0xfce97f69UL},
    {0xc8c379a8UL, 0xc4d71d8fUL, 0x8fafc8baUL, 0x9aad20aaUL, 0x36f09bb2UL, 0xbc3e09f4UL, 0xbb33b71fUL, 0xac048a43UL, 0x9cefdb9eUL, 0x7a30e5beUL, 0x76d3bd10UL, 0xd5516e3dUL, 0xa4b70428UL, 0x5dcf1278UL, 0x6e292cbfUL, 0xb2b1d1a9UL, 0xe7798299UL, 0xe7474f66UL, 0xf033ac96UL, 0xfeda75eaUL, 0x935c74aUL, 0xafaadcaeUL, 0xe06d056cUL, 0x5fb3e41dUL, 0xd273d0acUL, 0x464433b2UL, 0x10edb3a2UL, 0xa0789ff6UL, 0x69500e85UL, 0x58bc3005UL, 0xf754b9cfUL, 0x981d58c0UL, 0xf216ffabUL, 0x47f07f22UL, 0xa067335dUL, 0xe342f074UL, 0x2f953204UL, 0xd457fb0cUL, 0x72ff774aUL, 0x298051c0UL, 0x67f50125UL, 0xad897bb8UL, 0x78dd00a3UL, 0x64e1e81cUL, 0x4ae889ceUL, 0x45892402UL, 0x7f5a02f0UL, 0x8826f6b9UL},
};

static short f0(unsigned long a0, unsigned long a1, short a2);
static unsigned long f1(long a0, signed char a1, unsigned long a2);
static short f2(unsigned short a0, signed char a1, signed char a2);
static unsigned short f4(unsigned char a0, long a1, unsigned short a2);

static short f0(unsigned long a0, unsigned long a1, short a2)
{
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 3; i1++) {
        if (0) {
        } else {
        }
    }
    return (short)(0);
}

static unsigned long f1(long a0, signed char a1, unsigned long a2)
{
    unsigned char i1, i2, i3, i4;
    if ((signed char)0 >= 00) {
    }
    if (0xffffffffUL) {
        g_u32[0] = (unsigned long)(a0);
    } else {
    }
    return 00;
}

static short f2(unsigned short a0, signed char a1, signed char a2)
{
    signed char v0 = (signed char)0xffffU;
    unsigned short v2 = (unsigned short)0x80000000UL;
    unsigned char i1, i2, i3, i4;
    if (01 == 00) {
    } else {
        t_s16[(f1(g_s32[0], v2, g_s32[3])) & 3] = 00;
    }
    for (i1 = 0; i1 < 1; i1++) {
    }
    return 00;
}

static unsigned short f4(unsigned char a0, long a1, unsigned short a2)
{
    unsigned long v0 = 0255;
    unsigned long v1 = (unsigned long)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
    }
    return (unsigned short)(((unsigned char)(t_u8[(f2(v0, 32767, 7)) & 3]) << ((f1(3, 0, g_s8[1])) & 7)) & 15);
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (unsigned long)fz_in[j][1], (short)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((long)fz_in[j][3], (signed char)fz_in[j][4], (unsigned long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned short)fz_in[j][6], (signed char)fz_in[j][7], (signed char)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((unsigned char)fz_in[j][12], (long)fz_in[j][13], (unsigned short)fz_in[j][14]);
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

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
    {0x8000c361UL, 0x317cUL, 0x8000ee12UL, 0x1754UL, 0x2de7UL, 0x1e9d2UL, 0x1e258UL, 0xd6caUL, 0xffffca3eUL, 0x800088e3UL, 0xffff3982UL, 0x7fff41f5UL, 0xa075UL, 0x21a7UL, 0xf1ddUL, 0xdead297fUL, 0xdead8ff6UL, 0xb521UL, 0xffffecf2UL, 0x8d10UL, 0x226cUL, 0x80005412UL, 0xbab9UL, 0x5ba3UL},
    {0xb051UL, 0x7fffd6c9UL, 0x7fff32f3UL, 0x58c7UL, 0xd004UL, 0xdeadf600UL, 0xd3acUL, 0x1e514UL, 0x8fc4UL, 0x68a2UL, 0x778UL, 0xdead1024UL, 0x3415UL, 0xf86UL, 0xffff9549UL, 0x4820UL, 0xe44bUL, 0x1d4UL, 0x857UL, 0x96eaUL, 0x2fe3UL, 0x687cUL, 0x97beUL, 0x110e9UL},
    {0x824fUL, 0x1cf0UL, 0x2942UL, 0x8000806cUL, 0x843fUL, 0x153UL, 0x9e1bUL, 0x32UL, 0x2722UL, 0x4f38UL, 0xcd63UL, 0x7ef6UL, 0xffff9927UL, 0xdead6098UL, 0x7fff00abUL, 0x4ce3UL, 0x1fbb7UL, 0xbcfdUL, 0x265cUL, 0xb659UL, 0xadabUL, 0xeeaeUL, 0xf760UL, 0x8831UL},
    {0xea38UL, 0xfb12UL, 0x1a573UL, 0x87fbUL, 0x16dUL, 0xf182UL, 0x9f0fUL, 0x4751UL, 0x7ffffc24UL, 0xc185UL, 0xfd0UL, 0x2a41UL, 0xca0cUL, 0x9283UL, 0xe987UL, 0x1df8UL, 0xe2cdUL, 0x9f60UL, 0xfa72UL, 0xd459UL, 0x5bffUL, 0x7fff84f2UL, 0xffffc0eeUL, 0xf79aUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xc36d3c44UL, 0x2ebbc54eUL, 0xe8d5df6UL, 0x7caa07c1UL, 0xa6b7ca54UL, 0x79bc9164UL, 0x72a71e69UL, 0xeec63255UL, 0xc831f00cUL, 0x178c0181UL, 0xedd90c3eUL, 0xba978beUL, 0x86f726dbUL, 0x5c4a93e3UL, 0xb9c2f47aUL, 0xb3efb96dUL, 0x5f37b979UL, 0x3b8b153dUL, 0xadba2eccUL, 0xfc817050UL, 0xa288b12UL, 0x30b0aad9UL, 0xa96eac45UL, 0x890dd88cUL, 0xf6f1eb16UL, 0x6a32b456UL, 0xc1c383c2UL, 0xae97225fUL, 0xf571f563UL, 0xeb41b7f9UL, 0x3043d471UL, 0x1da7db6dUL, 0x8716ba44UL, 0x4eccc755UL, 0x50cae9bUL, 0xae849772UL, 0x63727f6cUL, 0xa733a117UL, 0x6aec6588UL, 0x994134aUL, 0x8438af1cUL, 0x73b13045UL, 0xcb075d78UL, 0x2376d881UL, 0x909227d2UL, 0x1aebe26aUL, 0x5667b8c7UL, 0x37091266UL},
    {0x7aafcebbUL, 0x2fc55137UL, 0xc88ba874UL, 0x61a0f43eUL, 0x4a261bb1UL, 0xc3b69590UL, 0x66e27ae5UL, 0x410f8ba1UL, 0x99dccef1UL, 0x6bb60122UL, 0xb89d0384UL, 0xe275e2bbUL, 0xc810df6cUL, 0x7355d901UL, 0x850e8c23UL, 0xf87c9f45UL, 0xe651c385UL, 0xa75a3b70UL, 0xd84057caUL, 0x6b3f6756UL, 0x440d3c76UL, 0xf77e21c0UL, 0xb7adbe17UL, 0x96afa119UL, 0x3cdb8fecUL, 0xf149448fUL, 0xadd4c8d3UL, 0xb392b2e5UL, 0xcd758bb9UL, 0xa317d59bUL, 0x365b193fUL, 0x6c1ef2bUL, 0x64e19e54UL, 0x57379ddeUL, 0xa77ff72aUL, 0x97a6ad57UL, 0xb22064cUL, 0x95ac5aa6UL, 0x1e8b0584UL, 0x95594836UL, 0x530f6083UL, 0x8ee47558UL, 0x829e524aUL, 0x7a83d12aUL, 0x312f5d6UL, 0x849c3938UL, 0xef92d9beUL, 0x1c3fb66aUL},
    {0x92385171UL, 0xe27525c8UL, 0xc346fce4UL, 0x2d0808ceUL, 0x23cd97ccUL, 0xabb5a8cfUL, 0xf677a95bUL, 0x7f640aebUL, 0x3141daf7UL, 0xd8d02e5aUL, 0x646eb603UL, 0xb33b9643UL, 0xbbe3f8edUL, 0x519b6bdfUL, 0xd0f79e11UL, 0x96785c2fUL, 0x29cfbfb2UL, 0x6972baa5UL, 0xb43ed995UL, 0x13c57fe3UL, 0xe2f969UL, 0xbd9ab29dUL, 0x9e767248UL, 0x1c2c457aUL, 0xca07dc5cUL, 0xd50982a3UL, 0x77029387UL, 0xfab63e3dUL, 0x627f00a3UL, 0x9294372cUL, 0xf76b27a4UL, 0xd7be4fc6UL, 0xae3485e0UL, 0x1d4c2610UL, 0x59fa3f38UL, 0xb9631a90UL, 0x8ad50ae3UL, 0x63cd1357UL, 0x7ab9102UL, 0x1b56e78eUL, 0x3e698b65UL, 0xc6bac1aUL, 0x4769872cUL, 0x5b9577b2UL, 0xa5f5f5bbUL, 0xe877f0e0UL, 0x903c256UL, 0x1976f85eUL},
    {0xb8b76748UL, 0xad886dcbUL, 0x2dd04d48UL, 0x5b559f13UL, 0xdb619a4fUL, 0x7863970aUL, 0x8382cdddUL, 0xdb1bc630UL, 0x7433a32UL, 0x83a3d0deUL, 0x92de4e53UL, 0xaab29b6cUL, 0x497d48beUL, 0x2805bc4UL, 0xc46e37a6UL, 0x420443d4UL, 0xff9ed209UL, 0xcb00b50dUL, 0x70e0cb4aUL, 0x7491be00UL, 0xb4c0900cUL, 0xa6647ee8UL, 0x1d1ca21cUL, 0xf6794281UL, 0x480c383cUL, 0xbff54e6UL, 0x5073c3bbUL, 0x6e56de77UL, 0x59eb7616UL, 0x96759b90UL, 0x4ba88dceUL, 0x1eef58a5UL, 0xfc302a61UL, 0x59c1baceUL, 0x63df15a4UL, 0xacdb763eUL, 0x28b7e862UL, 0x65e499e2UL, 0xff1f939bUL, 0x57272405UL, 0x7a27cc6UL, 0x47a8fd8cUL, 0xc485f74eUL, 0xae4310a3UL, 0x4d5c7f89UL, 0x1c3fcbbeUL, 0x466802d8UL, 0x15814df4UL},
};

static unsigned short f1(unsigned short a0, unsigned long a1, unsigned long a2);
static signed char f6(short a0, unsigned char a1, short a2);

static unsigned short f1(unsigned short a0, unsigned long a1, unsigned long a2)
{
    unsigned char i1, i2, i3, i4;
    return 00;
}

static signed char f6(short a0, unsigned char a1, short a2)
{
    long v1 = 0127;
    unsigned short v2 = (unsigned short)0x8000U;
    signed char v3 = 05;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 5; i1++) {
        for (i2 = 0; i2 < 2; i2++) {
            v3 = (signed char)(a0);
        }
        (*p_u16) = (unsigned short)(((signed char)(f1(2, v1, g_s16[2])) < (long)((unsigned long)(g_s8[1]) ^ (unsigned long)(t_s8[(g_u16[0]) & 3]))) & 7);
    }
    if (00 | 1) {
        if (g_s8[0]) {
            v2 = (unsigned short)0;
        } else {
        }
        for (i2 = 0; i2 < 3; i2++) {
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
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned short)fz_in[j][3], (unsigned long)fz_in[j][4], (unsigned long)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((short)fz_in[j][18], (unsigned char)fz_in[j][19], (short)fz_in[j][20]);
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

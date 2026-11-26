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
    {0xffffec49UL, 0x99bbUL, 0xe94eUL, 0xad80UL, 0xdeadf754UL, 0xffff829aUL, 0x7fff9569UL, 0xa1d8UL, 0x132f4UL, 0xdead3ffaUL, 0xffff24bfUL, 0x17f2UL, 0x81c5UL, 0x7fff9617UL, 0x55abUL, 0xfffff6d3UL, 0x110a1UL, 0xd1b7UL, 0x409fUL, 0x2e0eUL, 0x349UL, 0x80001bf2UL, 0xa470UL, 0xfe84UL},
    {0x7076UL, 0x2948UL, 0x51d0UL, 0x26e0UL, 0x86a8UL, 0xcf2fUL, 0x1c23aUL, 0x80008eb1UL, 0xb721UL, 0xae31UL, 0xd1bUL, 0x9b52UL, 0xe55aUL, 0xdead951cUL, 0x62d4UL, 0x3847UL, 0x52b0UL, 0x13263UL, 0x9791UL, 0x2c9bUL, 0x2f90UL, 0x7fff287bUL, 0x7808UL, 0x6312UL},
    {0x1097fUL, 0x663fUL, 0xa036UL, 0x8000af96UL, 0xe08bUL, 0x1ac5UL, 0x4931UL, 0x60faUL, 0x126UL, 0xe508UL, 0x70e7UL, 0xe1feUL, 0xa9faUL, 0xbfc0UL, 0x19daaUL, 0xb180UL, 0xfefeUL, 0x6d19UL, 0x6c48UL, 0x1c406UL, 0xd468UL, 0x5de9UL, 0x6b8aUL, 0xbcb5UL},
    {0x559eUL, 0x10732UL, 0x2e36UL, 0x795cUL, 0x22d1UL, 0xffffde26UL, 0xfa64UL, 0xffff12eaUL, 0x66b4UL, 0xbf9dUL, 0xffff1b08UL, 0xd140UL, 0x2fc6UL, 0x2d23UL, 0xe329UL, 0x20f3UL, 0x30cdUL, 0x20e2UL, 0xf5faUL, 0xffffa125UL, 0x1aaceUL, 0x1e4c3UL, 0x7ffff4dfUL, 0x75dfUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x41502080UL, 0x48d22d9fUL, 0x52f8e4bdUL, 0x97e4d44cUL, 0x6742065dUL, 0x41a0cc9dUL, 0x428c7fe6UL, 0x8b8c7dedUL, 0x223c35aUL, 0x46f68acUL, 0x2be65be0UL, 0xe88c3afbUL, 0x1f0db0b6UL, 0x4e3f0a5aUL, 0xa4face48UL, 0x5bde0878UL, 0xe3328502UL, 0xc16b372UL, 0x3ffa190cUL, 0x6c5c1b68UL, 0x5306853fUL, 0xd1b19b75UL, 0x8fcb9f41UL, 0x11209afeUL, 0x664196dbUL, 0x22576fe8UL, 0x3480ee28UL, 0x683e6b27UL, 0xcc4720c4UL, 0xc05950bdUL, 0x29503794UL, 0xc74fdfdeUL, 0x7f074aafUL, 0x1f02bebbUL, 0xbcca2a54UL, 0x88e4b610UL, 0xa81e8fb8UL, 0xda811d75UL, 0xb8aa908aUL, 0x43af2f7bUL, 0x6ece697aUL, 0xbe36bc0aUL, 0x5bcee6a1UL, 0x24debd2dUL, 0x1f749963UL, 0x9383101aUL, 0x407d14a7UL, 0xa6b510efUL},
    {0x977f136eUL, 0x80974cb5UL, 0x1adc6ae2UL, 0x35d89bfUL, 0xa0ad901dUL, 0x24a84b5UL, 0x4f14fbeaUL, 0xa8d9b48eUL, 0x7a96ee61UL, 0x2b43b743UL, 0xc12117f2UL, 0x46eaba16UL, 0xa1fe570bUL, 0x3721f3dcUL, 0xdc14220UL, 0x35b56c45UL, 0x6684058aUL, 0x10ecd1c6UL, 0x3e9d98feUL, 0x3475dd5UL, 0xe00eab65UL, 0x7b065857UL, 0xfe8e8582UL, 0xd0e462a8UL, 0xe11892b5UL, 0x97b5e0e6UL, 0x75b22b41UL, 0xd2ffe942UL, 0x79fd08e4UL, 0x19b50b33UL, 0x4a37a93fUL, 0x5f902c40UL, 0xcfd88abfUL, 0xc3562e27UL, 0x690476efUL, 0x878a262dUL, 0x6c081bccUL, 0xb61b42bfUL, 0xe990dc30UL, 0x143f946fUL, 0x5e6e25e2UL, 0xf4f9dfc3UL, 0x7be8ed98UL, 0x2507f61aUL, 0xcbfc226dUL, 0xb6822e74UL, 0xef1211b3UL, 0x69dc0b4fUL},
    {0x12779ef0UL, 0x5cc0d061UL, 0x68b47e0aUL, 0xbdd25dd9UL, 0x36066098UL, 0xd39da364UL, 0xb461b898UL, 0x154d2b09UL, 0x5a69a3e9UL, 0x3afafbe9UL, 0x85b802cdUL, 0xeedc15d3UL, 0xa7d1828fUL, 0x3027955bUL, 0x30654d15UL, 0x635c5b9bUL, 0xf1e45f52UL, 0x30ac2982UL, 0x978a5eedUL, 0x362c9791UL, 0xe6c5922eUL, 0xf4df54daUL, 0xfed4778aUL, 0x22b26c55UL, 0x9756d7faUL, 0xd4f95c83UL, 0x83b941c3UL, 0x5e489ce4UL, 0xc998d00eUL, 0xcf62d3b1UL, 0x7a08b99bUL, 0xb930bc74UL, 0x4f64e8UL, 0x1f60c7e3UL, 0x6a0ebdc2UL, 0x90928928UL, 0xc943e3beUL, 0xb221fbddUL, 0x573b5cb5UL, 0xae0dae6bUL, 0xbd6ff7ccUL, 0x4f130592UL, 0xab366402UL, 0x8f394b0dUL, 0x9ee76be0UL, 0x3a71facdUL, 0x83badf12UL, 0x350573acUL},
    {0xfbf205a2UL, 0x1489ef2dUL, 0x6b61ff8cUL, 0x4e3c3a2dUL, 0x80da6a9cUL, 0x5190fabeUL, 0xf174230dUL, 0xa917d7faUL, 0xefe562dfUL, 0xfa8aef0bUL, 0xdea3a97dUL, 0xf4266f70UL, 0x59086ab6UL, 0xd5e40855UL, 0x94f7a809UL, 0x10d37af8UL, 0x68203fb5UL, 0xecb60857UL, 0x662b9141UL, 0x9c9be5cfUL, 0x50dad962UL, 0xb9879404UL, 0x9fade15bUL, 0x60b40cdfUL, 0x2e3b231cUL, 0xef915d5cUL, 0x2f5fff36UL, 0xa46ce50fUL, 0xd48226caUL, 0xb830bc40UL, 0x913f0b5eUL, 0x2a7c8b3dUL, 0x7bdc4802UL, 0xf3dab866UL, 0x4db05ca9UL, 0x7a59dad0UL, 0x49b7cc2aUL, 0xa0eeabbaUL, 0xeae54f93UL, 0xaa95499cUL, 0xccd3f5cdUL, 0xf55d890bUL, 0xbf1b7224UL, 0x63440f88UL, 0x2bcdb5faUL, 0xa214fc2bUL, 0xc57be532UL, 0x125326fcUL},
};

static signed char f0(short a0, short a1, unsigned char a2);

static signed char f0(short a0, short a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)0xffffU;
    unsigned long v1 = (unsigned long)0x80000000UL;
    unsigned short v2 = (unsigned short)0xdeadbeefUL;
    unsigned char i1, i2, i3, i4;
    if ((unsigned char)(v0) / ((unsigned char)(g_u8[0]) | 1)) {
        p_u8 = &t_u8[((v1) ? (t_u32[((unsigned char)(*p_u16) | 1) & 3]) : 0) & 3];
        for (i2 = 0; i2 < 4; i2++) {
            v1 = (unsigned long)((unsigned short)(1) / ((unsigned short)(g_s16[1]) | 1));
        }
    } else {
        v2 = 00;
    }
    return (signed char)((signed char)(3) < (long)(v0));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((short)fz_in[j][0], (short)fz_in[j][1], (unsigned char)fz_in[j][2]);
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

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
    {0x3d25UL, 0x14185UL, 0x1a970UL, 0x29e9UL, 0x80008694UL, 0x80008123UL, 0xa4aaUL, 0x1d9d8UL, 0x7a7UL, 0xc6e3UL, 0x640eUL, 0x30faUL, 0xf789UL, 0x9c2UL, 0xf383UL, 0x1788fUL, 0x194cUL, 0x148fUL, 0xe5f6UL, 0xffff4328UL, 0xab80UL, 0xdead057aUL, 0x777bUL, 0xa52fUL},
    {0x8490UL, 0x7429UL, 0x558dUL, 0x8000ceafUL, 0x9fa6UL, 0x7fff7af1UL, 0x777cUL, 0x1ddc0UL, 0xe992UL, 0xe032UL, 0x84beUL, 0x6a5eUL, 0x1ebdfUL, 0x1d0c3UL, 0x8750UL, 0x1a3a7UL, 0xd44dUL, 0xa273UL, 0xce30UL, 0x24UL, 0x698UL, 0xffff00feUL, 0xae7UL, 0x307bUL},
    {0x4964UL, 0x4f19UL, 0x32dUL, 0xdead185bUL, 0x7fff6850UL, 0xb97aUL, 0xdfd5UL, 0xae62UL, 0xdbe4UL, 0x8000b647UL, 0x7ff6UL, 0x7f23UL, 0xc3e1UL, 0xea10UL, 0x11a4bUL, 0xa36fUL, 0x64ceUL, 0x17187UL, 0x8000c9b9UL, 0xffff7f22UL, 0xdd1UL, 0xd572UL, 0xd295UL, 0x16c1UL},
    {0x4907UL, 0x7b33UL, 0xf198UL, 0xa0f6UL, 0xb3b4UL, 0x1eacUL, 0x35c8UL, 0xf9d4UL, 0x23daUL, 0x57f2UL, 0xa509UL, 0xcc50UL, 0x17feUL, 0x7fff2bedUL, 0x78daUL, 0x8000c59dUL, 0x3377UL, 0xde92UL, 0xffff98f3UL, 0xdeadcba8UL, 0x58aaUL, 0x5fb5UL, 0x60afUL, 0xdeadc071UL},
};
static const unsigned long fz_gl[4][48] = {
    {0xc531ee7cUL, 0x7c6a9f38UL, 0x799c9e99UL, 0x65954425UL, 0xb564cdebUL, 0x427ddf66UL, 0x6510df3fUL, 0x966218e0UL, 0xed403ab2UL, 0xe2a27d85UL, 0x6ed2e54dUL, 0xdb292faUL, 0x1162d124UL, 0x565bfc83UL, 0x2ad3fc4fUL, 0x9a30e512UL, 0xb41655faUL, 0x3167f0f0UL, 0xc2b1e93bUL, 0xf0a6e278UL, 0xc7864669UL, 0xa30b0d61UL, 0xeb4ef26fUL, 0x51433942UL, 0x12498cc3UL, 0xb3d59da5UL, 0x982ef3a2UL, 0x85fac016UL, 0x11978c94UL, 0x5f589607UL, 0xe266daaUL, 0xb935fdadUL, 0xed34137UL, 0xf2562f47UL, 0x4fde607aUL, 0x560dbb01UL, 0x75126e0fUL, 0xd5d4eed5UL, 0x3a04bc5bUL, 0xf37cb509UL, 0x6c590a7cUL, 0x7c88d06cUL, 0x1d9494acUL, 0xf1226db8UL, 0x5dcd9b6dUL, 0x219294dUL, 0x257202b7UL, 0xfc93f69cUL},
    {0x7c97a787UL, 0x5ba9243fUL, 0xeae8ded0UL, 0x97962d2fUL, 0xc1cba30dUL, 0xb322d164UL, 0xec2c0a48UL, 0x51024c7dUL, 0xb2b54e9bUL, 0x95fb65e4UL, 0xcac902bdUL, 0xc49dc2acUL, 0xddb4cffbUL, 0xa0400121UL, 0xccec284cUL, 0x5d8ef170UL, 0x3931e0c2UL, 0x7e02b5c9UL, 0xc3402dd8UL, 0x8415b2b9UL, 0xec5a29d4UL, 0x857dc5e3UL, 0xcdb0ff2aUL, 0x49140872UL, 0x4b98b4c2UL, 0x493ec89bUL, 0x7683b077UL, 0x7dac036dUL, 0x91455056UL, 0x84e978eUL, 0xff66145aUL, 0x1e35f976UL, 0x726d8ad3UL, 0xbb8f6d61UL, 0x9c522599UL, 0x3080cd85UL, 0xac57581UL, 0x30dfb721UL, 0x777bfe26UL, 0xe3d8071aUL, 0x149dc872UL, 0x6335e6f8UL, 0xd4bd3c33UL, 0xb8fe85f9UL, 0xc9c8d41fUL, 0xa223596fUL, 0xc9aa4c23UL, 0x9823758cUL},
    {0x71a6b58UL, 0x5e09e386UL, 0x591a0586UL, 0xe3fd8e60UL, 0xb37860a1UL, 0xa6e7780bUL, 0x9b7e0568UL, 0xfa2b65acUL, 0xc63041e1UL, 0x117e9000UL, 0x1354df57UL, 0x45944e43UL, 0xc3138332UL, 0x84518abfUL, 0xbded449cUL, 0x109a1444UL, 0xec5a8919UL, 0x77646457UL, 0x397a4452UL, 0x9cb4d0a0UL, 0x1a44c790UL, 0x1dcc59cdUL, 0x61e5fe90UL, 0x5f389de4UL, 0x5351a096UL, 0x2de879eaUL, 0xba57e7d8UL, 0x744272c4UL, 0x626783d5UL, 0x80c09bdcUL, 0x1ce14701UL, 0xf62f6472UL, 0x4873c747UL, 0x1f4bc66cUL, 0x688b8145UL, 0x914c3260UL, 0x4169215eUL, 0xfda90322UL, 0x1eb95937UL, 0x465068e3UL, 0xc3b13f18UL, 0x818a186fUL, 0xeff789eUL, 0xd50dd025UL, 0x1e82acdaUL, 0x8f81046cUL, 0xea48d809UL, 0xc2d80a2aUL},
    {0x9711e51UL, 0xcbef5962UL, 0x74d1dc84UL, 0x286ddb5aUL, 0x73c0f41aUL, 0x99e3d21bUL, 0x848b5404UL, 0x1ed80a63UL, 0xd1b8d7dfUL, 0xfc07748bUL, 0x2b00fe7UL, 0xca9d113aUL, 0x6e1065f0UL, 0x30fcbc4fUL, 0xeca07484UL, 0x7f6ade6dUL, 0xf760ed72UL, 0x26d98761UL, 0x598d614cUL, 0xdf05d28cUL, 0xcd11842aUL, 0xd08d18e5UL, 0xcf9b2d08UL, 0xca956a85UL, 0xba1c507fUL, 0x5836b330UL, 0x5b470999UL, 0x5abf1380UL, 0xac5c994bUL, 0x52476973UL, 0x1fbde0fbUL, 0x21f51140UL, 0xe2ab43d4UL, 0x30539312UL, 0xfcd191efUL, 0x60994875UL, 0x9d6c4a0dUL, 0x8ada1878UL, 0x39dfa545UL, 0xfb108cdbUL, 0xddd03604UL, 0x71f4f8a3UL, 0xc8930df1UL, 0xd9d81b40UL, 0xfb6e1dd2UL, 0x60b8e541UL, 0x73d8b9d2UL, 0x53ca19b7UL},
};

static long f1(short a0, short a1, unsigned char a2);
static unsigned char f3(unsigned long a0, short a1, signed char a2);
static unsigned long f4(long a0, unsigned short a1, short a2);

static long f1(short a0, short a1, unsigned char a2)
{
    long v0 = (long)0x8000U;
    unsigned char i1, i2, i3, i4;
    p_u32 = &t_u32[((a1) & 31) & 3];
    if (0 & 15) {
    } else {
    }
    return 00;
}

static unsigned char f3(unsigned long a0, short a1, signed char a2)
{
    unsigned long v0 = (unsigned long)0x7fffffffUL;
    short v1 = 04660;
    unsigned char i1, i2, i3, i4;
    if (0 & 15) {
    } else {
    }
    return (unsigned char)(f1(v1, a1, 4660));
}

static unsigned long f4(long a0, unsigned short a1, short a2)
{
    unsigned char v1 = (unsigned char)0x7fffffffUL;
    unsigned char v2 = (unsigned char)0x7fffffffUL;
    unsigned char i1, i2, i3, i4;
    return (unsigned long)((unsigned short)((unsigned long)((g_u32[1]) ? (*p_u16) : 0) >> ((f3(0, v1, t_u16[0 & 3])) & 31)) >> ((f1(1, g_u32[3], 0)) & 15));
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
        fz_res[j * 8 + 1] = (unsigned long)f1((short)fz_in[j][3], (short)fz_in[j][4], (unsigned char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (short)fz_in[j][10], (signed char)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((long)fz_in[j][12], (unsigned short)fz_in[j][13], (short)fz_in[j][14]);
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

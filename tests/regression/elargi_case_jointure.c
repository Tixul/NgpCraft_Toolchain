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
    {0xf83aUL, 0x1b94UL, 0x839eUL, 0xb6b3UL, 0xa8b3UL, 0x4ad1UL, 0x7d7dUL, 0x887cUL, 0x7ba0UL, 0x3b6UL, 0x333UL, 0xe4eeUL, 0xa6cfUL, 0x5c1fUL, 0xd2aaUL, 0x722fUL, 0x3335UL, 0xfc85UL, 0x981eUL, 0xdead0eb4UL, 0xa6a4UL, 0x5911UL, 0xc92UL, 0x210bUL},
    {0xed43UL, 0xc7a2UL, 0x1dcdfUL, 0x80005eacUL, 0x9ed2UL, 0x6fc9UL, 0x80001ca0UL, 0xe135UL, 0xef98UL, 0x13422UL, 0x5f2bUL, 0x4a4UL, 0x605eUL, 0x8000df25UL, 0xe77dUL, 0x94cdUL, 0x7365UL, 0xd99UL, 0xf9c4UL, 0x1d73UL, 0x2b05UL, 0x9b89UL, 0xb14cUL, 0x10a6dUL},
    {0x47a7UL, 0xdead37baUL, 0xff62UL, 0x12efUL, 0x3843UL, 0x7fffe0b9UL, 0x7fff0f21UL, 0x44d6UL, 0xdead8c71UL, 0x84cfUL, 0x8d7fUL, 0x19ccUL, 0xcca9UL, 0x22a9UL, 0x2661UL, 0x1043eUL, 0xe870UL, 0x6509UL, 0xdeaddd3eUL, 0x7d73UL, 0xffff42e0UL, 0x8000fe23UL, 0x4aacUL, 0xbb6fUL},
    {0x249aUL, 0x5c04UL, 0x10d3UL, 0x8b72UL, 0x18de6UL, 0x347eUL, 0xe718UL, 0x67a8UL, 0x7fff01e7UL, 0x21c3UL, 0x6f94UL, 0x9064UL, 0x5930UL, 0x3d10UL, 0xfffffd20UL, 0xdead7384UL, 0xb012UL, 0xf26cUL, 0x7726UL, 0xd44dUL, 0x103f0UL, 0xd4e8UL, 0xdead6507UL, 0x11288UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x791e9e15UL, 0x727d9762UL, 0x45814b10UL, 0x19c36597UL, 0xb669439eUL, 0x4cfb58aUL, 0x71c36d01UL, 0x8ae21078UL, 0x70560099UL, 0xf5b7d809UL, 0x566081dUL, 0x310590ceUL, 0x276fbc73UL, 0x4afacbdaUL, 0x6790fef1UL, 0xf2340bedUL, 0xedaef5feUL, 0xd161d32bUL, 0xb7a9884aUL, 0xb8b9f837UL, 0xe5444ac2UL, 0x5f82e2a2UL, 0x83f03578UL, 0x4f13afc6UL, 0xbdc45eacUL, 0x22c3f518UL, 0x58995073UL, 0xdaff8be6UL, 0x69e1d78fUL, 0x121634fUL, 0x4edbb7f3UL, 0x7f9e6710UL, 0x854cac55UL, 0x55040daUL, 0x71aa78beUL, 0x6cffe3deUL, 0xd16b343aUL, 0xfa2bda5cUL, 0x65752974UL, 0x7f47415bUL, 0x577e0a08UL, 0x2b75d112UL, 0x913ceb39UL, 0x8e0b08d9UL, 0xdc378efUL, 0xa9ae0c27UL, 0x9d2328c2UL, 0x2c575392UL},
    {0x88d5a21dUL, 0xcc81bda0UL, 0x4ac9bfddUL, 0xf4ae6fe7UL, 0x15e842f4UL, 0xb0b19f7eUL, 0x10cf9c8aUL, 0x104fad7dUL, 0x47bcc5acUL, 0x66f821f4UL, 0xeae1b28cUL, 0x274ac25UL, 0xd5a783ddUL, 0x725263d6UL, 0x924d88e1UL, 0x89d242caUL, 0x8a70f22cUL, 0xb7edacdaUL, 0x41aa8138UL, 0x25de4683UL, 0x27243c06UL, 0x539635e9UL, 0x8897693eUL, 0xf1258f14UL, 0x6bf0a38bUL, 0x9ad47ff9UL, 0x51745fd6UL, 0x7f87b827UL, 0xf83599a6UL, 0x892c6968UL, 0xf3ddbf75UL, 0xa574ff95UL, 0x6d82f84dUL, 0x845c36a1UL, 0x6914518dUL, 0xd78ce446UL, 0x54aa34c8UL, 0x8970d0dbUL, 0xf98d1d6fUL, 0x336c2dc7UL, 0x723e5d6bUL, 0x19cf91a5UL, 0x71db1a32UL, 0xc455e19fUL, 0x9c80ad8dUL, 0xbfdca863UL, 0xd05c0b7bUL, 0x5c120089UL},
    {0x5822d492UL, 0xf3e3e672UL, 0x51aea568UL, 0xc34635eUL, 0xc713317UL, 0x681eb232UL, 0x220818f3UL, 0x2ba264eeUL, 0x97245286UL, 0x9d5471a6UL, 0xaf29eb11UL, 0x4806bb18UL, 0xabbdb6ceUL, 0x4c16836dUL, 0xf9dce629UL, 0x7f5d89b6UL, 0x1a1db298UL, 0xcc3851b9UL, 0xcd698de7UL, 0xbc7e7731UL, 0x28f5bf3fUL, 0xb027a12UL, 0x3a049e89UL, 0x8ed55a1cUL, 0x3041fbe4UL, 0xbeed1eecUL, 0xae4ee842UL, 0xda74ad45UL, 0xa726f9UL, 0xe9883f80UL, 0xc44eb3abUL, 0xb02fb6b0UL, 0xb731b79fUL, 0xbb2ce7f1UL, 0x9a7ad8f6UL, 0xb4dcc16cUL, 0xe7519658UL, 0x4d19a282UL, 0xb1b3a1d6UL, 0x15383e4aUL, 0xf7ded5c8UL, 0x3170396eUL, 0xa604f3fUL, 0xb1420344UL, 0xf5a3a04cUL, 0xd9d9dbc6UL, 0x696ac34fUL, 0x26841bffUL},
    {0x1cccc10aUL, 0x9036dc50UL, 0x73a3aae1UL, 0x74e2fcafUL, 0x5a894255UL, 0xff4e4a24UL, 0x6b504dcdUL, 0xb2dbd750UL, 0x4af90777UL, 0x1b492f4eUL, 0x8e80d1efUL, 0x35a09070UL, 0x999844ddUL, 0xcee6fde6UL, 0x1ebee595UL, 0x6b2b99e5UL, 0x20c58637UL, 0x303b6802UL, 0xf2105441UL, 0x59f0bccUL, 0x9cc7a82dUL, 0x3b554defUL, 0x11fb1ac6UL, 0xae62e431UL, 0xab526082UL, 0x8b7b236bUL, 0x58a51473UL, 0xbfe8bcbaUL, 0xf50aabc1UL, 0xc479dcbbUL, 0x9e4c46a4UL, 0x5585139UL, 0x6c686976UL, 0x6e00943eUL, 0x77a632e3UL, 0x683f0cb1UL, 0x7d2e39bcUL, 0xf972e46fUL, 0x1b34c3b9UL, 0x89f7acf3UL, 0xaf661b9aUL, 0x4dae0741UL, 0x7461b5edUL, 0xad953dfbUL, 0xfaa1ba65UL, 0x8bc47753UL, 0xdb9116baUL, 0x2e980569UL},
};

static unsigned long f0(unsigned long a0, unsigned char a1, unsigned char a2);
static unsigned long f1(signed char a0, long a1, short a2);
static unsigned char f2(long a0, unsigned char a1, unsigned long a2);
static unsigned long f3(unsigned long a0, signed char a1, unsigned short a2);
static unsigned char f4(short a0, signed char a1, short a2);
static long f5(long a0, short a1, unsigned short a2);
static long f6(unsigned char a0, unsigned short a1, unsigned long a2);

static unsigned long f0(unsigned long a0, unsigned char a1, unsigned char a2)
{
    long v0 = (long)0x10000UL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
        t_u8[((unsigned short)((*p_u32)) >> ((4660) & 15)) & 3] = (unsigned char)(a0);
        for (i2 = 0; i2 < 2; i2++) {
        }
        t_s16[0 & 3] = (short)0;
    }
    return (unsigned long)0;
}

static unsigned long f1(signed char a0, long a1, short a2)
{
    long v0 = (long)2;
    short v1 = (short)0x7fffffffUL;
    long v2 = (long)255;
    unsigned char i1, i2, i3, i4;
    return (unsigned long)0;
}

static unsigned char f2(long a0, unsigned char a1, unsigned long a2)
{
    unsigned char v0 = (unsigned char)128;
    short v1 = (short)0x80000000UL;
    unsigned long v2 = (unsigned long)2;
    unsigned short v3 = (unsigned short)127;
    unsigned char i1, i2, i3, i4;
    return (unsigned char)1;
}

static unsigned long f3(unsigned long a0, signed char a1, unsigned short a2)
{
    unsigned long v0 = (unsigned long)0x8000U;
    long v1 = (long)0xdeadbeefUL;
    signed char v2 = (signed char)0x8000U;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 2; i1++) {
    }
    for (i1 = 0; i1 < 3; i1++) {
        if (((unsigned char)(g_u16[3]) / ((unsigned char)(a2) | 1)) ? (f2((*p_u8), v2, g_s16[0])) : (((signed char)(a0)))) {
            g_u8[1] = (unsigned char)(g_s8[2]);
            a2 = (unsigned short)0;
        } else {
            (*p_u16) = (unsigned short)(((unsigned long)(a1) - (unsigned long)((unsigned char)(a2) % ((unsigned char)(v0) | 1))) ? ((unsigned char)(f2((*p_u16), (*p_u8), g_u16[1])) - (unsigned char)0) : (0x80000000UL));
        }
        if ((signed char)0 >> ((((0x10000UL) || (v0))) & 7)) {
            g_s8[1] = (signed char)((unsigned char)0 - (unsigned char)((signed char)((unsigned char)(g_s32[1]) << ((v2) & 7)) >> ((t_u16[(((long)(v0) <= (unsigned short)((*p_u16)))) & 3]) & 7)));
            t_u16[0 & 3] = (unsigned short)(t_u16[(((long)(v1) >= (long)(0xdeadbeefUL))) & 3]);
        } else {
        }
    }
    return (unsigned long)0;
}

static unsigned char f4(short a0, signed char a1, short a2)
{
    short v0 = (short)0x8000U;
    unsigned long v1 = (unsigned long)255;
    short v2 = (short)3;
    unsigned char i1, i2, i3, i4;
    if ((short)((((*p_u32)) && (g_u32[3])))) {
        (void)f0(t_u32[(0) & 3], 0, 0);
    } else {
    }
    for (i1 = 0; i1 < 3; i1++) {
        g_s8[1] = (signed char)(f3((*p_u8), a0, g_u8[1]));
        if (t_s16[0 & 3]) {
            (*p_u8) = (unsigned char)1;
        } else {
        }
    }
    return (unsigned char)(v1);
}

static long f5(long a0, short a1, unsigned short a2)
{
    signed char v0 = (signed char)2;
    unsigned long v1 = (unsigned long)5;
    unsigned short v2 = (unsigned short)32767;
    unsigned char i1, i2, i3, i4;
    if ((unsigned long)(v0) + (unsigned long)(0xffffffffUL)) {
        if (f4(v2, v2, g_s16[1])) {
        } else {
        }
        for (i2 = 0; i2 < 2; i2++) {
            (*p_u8) = (unsigned char)(32767);
        }
    } else {
    }
    (void)f3(g_u32[2], 0, t_u32[(g_s16[2]) & 3]);
    return (long)0;
}

static long f6(unsigned char a0, unsigned short a1, unsigned long a2)
{
    unsigned long v0 = (unsigned long)128;
    unsigned char i1, i2, i3, i4;
    if ((unsigned long)(127) & (unsigned long)((*p_u8))) {
        if (((unsigned long)(a2) << ((a0) & 31))) {
        } else {
            t_s16[(32767) & 3] = (short)0;
        }
        for (i2 = 0; i2 < 1; i2++) {
            (*p_u8) = (unsigned char)0;
        }
    } else {
        if (0) {
        } else {
        }
    }
    if (((*p_u16)) & 31) {
        if ((unsigned long)0 >> ((((unsigned long)(0xffffffffUL) >> ((0xdeadbeefUL) & 31))) & 31)) {
        } else {
            g_s32[2] = (long)(((f4(0x7fffffffUL, (*p_u32), g_s32[2])) & 7));
        }
    } else {
        for (i2 = 0; i2 < 5; i2++) {
        }
    }
    if ((0) & 7) {
        g_u32[3] = (unsigned long)0;
    } else {
        if ((*p_u16)) {
        } else {
        }
    }
    if ((g_u16[3]) & 7) {
    } else {
        if (0) {
        } else {
        }
    }
    for (i1 = 0; i1 < 5; i1++) {
    }
    g_u8[0] = (unsigned char)0;
    return (long)0;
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
        fz_res[j * 8 + 0] = (unsigned long)f0((unsigned long)fz_in[j][0], (unsigned char)fz_in[j][1], (unsigned char)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((signed char)fz_in[j][3], (long)fz_in[j][4], (short)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
        fz_res[j * 8 + 2] = (unsigned long)f2((long)fz_in[j][6], (unsigned char)fz_in[j][7], (unsigned long)fz_in[j][8]);
        fz_emp[j * 8 + 2] = fz_empreinte();
        fz_res[j * 8 + 3] = (unsigned long)f3((unsigned long)fz_in[j][9], (signed char)fz_in[j][10], (unsigned short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
        fz_res[j * 8 + 4] = (unsigned long)f4((short)fz_in[j][12], (signed char)fz_in[j][13], (short)fz_in[j][14]);
        fz_emp[j * 8 + 4] = fz_empreinte();
        fz_res[j * 8 + 5] = (unsigned long)f5((long)fz_in[j][15], (short)fz_in[j][16], (unsigned short)fz_in[j][17]);
        fz_emp[j * 8 + 5] = fz_empreinte();
        fz_res[j * 8 + 6] = (unsigned long)f6((unsigned char)fz_in[j][18], (unsigned short)fz_in[j][19], (unsigned long)fz_in[j][20]);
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

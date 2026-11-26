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
    {0x9b4UL, 0x8672UL, 0xc099UL, 0xffffef90UL, 0x25a6UL, 0x87e3UL, 0x870fUL, 0x7fffcf04UL, 0x80003f9bUL, 0xd8cbUL, 0x3e90UL, 0x9431UL, 0x7fffeb2bUL, 0xdeade118UL, 0x92a7UL, 0x54bUL, 0x8d7eUL, 0xb555UL, 0x48d9UL, 0x37b2UL, 0x2781UL, 0x634aUL, 0x3697UL, 0x4cdaUL},
    {0x992UL, 0xe4b9UL, 0xf110UL, 0x772cUL, 0x80001060UL, 0x7fff81bdUL, 0x5e0aUL, 0xffff0a6eUL, 0xc679UL, 0x80000f4dUL, 0x10cc8UL, 0x256dUL, 0x1f948UL, 0xffff12b2UL, 0xffe0UL, 0xb630UL, 0xfce5UL, 0x2c73UL, 0x4170UL, 0xdeadda6bUL, 0xfbc9UL, 0xd984UL, 0xec96UL, 0x16daUL},
    {0xee7dUL, 0x3dd3UL, 0x14615UL, 0xdeadbb25UL, 0x85a9UL, 0xf8cbUL, 0x1bf4aUL, 0xd74UL, 0xed29UL, 0x9321UL, 0x6174UL, 0x7fffc3f8UL, 0x4573UL, 0x1eeeUL, 0xffff2892UL, 0xab04UL, 0xcb3eUL, 0x7162UL, 0x307dUL, 0x7fffe5b9UL, 0x3bfUL, 0x57b6UL, 0x30a5UL, 0x1c2d1UL},
    {0xe4ddUL, 0x644UL, 0x11818UL, 0xb775UL, 0xf865UL, 0xbfcUL, 0x716UL, 0x10906UL, 0xffff1fb4UL, 0xa601UL, 0x7fff03b5UL, 0xdead5930UL, 0xfb2UL, 0xcaa8UL, 0x62dfUL, 0xa4dfUL, 0x4e1UL, 0x1378bUL, 0x5faUL, 0x5393UL, 0x7fffc314UL, 0xffff8f72UL, 0x4c91UL, 0x7abeUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x7fe5680cUL, 0xcc95add4UL, 0x655d69d5UL, 0xf313038cUL, 0x962243c8UL, 0x71bad193UL, 0xe86fef40UL, 0x46dc5c0cUL, 0x5a1c5065UL, 0x6bae12b7UL, 0x6e91dac1UL, 0xfd2823a5UL, 0xbb27f316UL, 0x18e1f679UL, 0x3f68b643UL, 0xe4615957UL, 0xa743d6e5UL, 0x1b3537f4UL, 0xf134066aUL, 0x5e4b9f16UL, 0x6941f17cUL, 0x9bb3be92UL, 0xcf68aec7UL, 0xab8a97a9UL, 0x4ffae197UL, 0x877c81eeUL, 0x9f2cd0eaUL, 0x642d999aUL, 0x929f8c31UL, 0xc7f49243UL, 0xf9ad465eUL, 0xb682af69UL, 0x4c644a64UL, 0xd2820809UL, 0x35a6235eUL, 0x1ba402c7UL, 0x9555e8a9UL, 0x4cdbf1adUL, 0x6a044d16UL, 0x691564f0UL, 0x8f916dcaUL, 0x898c992cUL, 0x918b1adUL, 0x38c8405fUL, 0xc62e6e6fUL, 0xfd64d508UL, 0x453c202fUL, 0x50c63ea4UL},
    {0x3dd8036dUL, 0xfd0170dcUL, 0x8766084UL, 0xb3e6c0c4UL, 0xdfd36512UL, 0xfcc4c932UL, 0x82672b15UL, 0x8275e93bUL, 0xee453fceUL, 0xecb96c69UL, 0x6020f6abUL, 0xea7f41b3UL, 0xf156427eUL, 0x66fe3652UL, 0xdb85d1fdUL, 0x1f0e8128UL, 0x598928daUL, 0x36a7eb22UL, 0x5f2b014UL, 0x53ffc769UL, 0x37cfc893UL, 0x162a61d6UL, 0xf0a5432cUL, 0x94ba8014UL, 0xb01d7a55UL, 0x16f35596UL, 0x9cc3fbd0UL, 0x54ca4bb0UL, 0x873b5a0UL, 0x85093460UL, 0xbcb92cf7UL, 0x33e3447aUL, 0x77440b59UL, 0x2856e8dfUL, 0xcba5a8ddUL, 0xe687c8c1UL, 0xe757bba8UL, 0xc4e8d13aUL, 0x82d6f758UL, 0xe3547659UL, 0x268c7374UL, 0x963097e3UL, 0x903b9b7dUL, 0x45d6ea4fUL, 0x392e4265UL, 0xf394a88aUL, 0x1e378cb5UL, 0xbdc90202UL},
    {0xae9c0632UL, 0x76aab381UL, 0xaffe6a73UL, 0xe38fb60dUL, 0x897486e7UL, 0x5f2a6d27UL, 0x2ef2cb6UL, 0xc8a0e522UL, 0xaffe2a76UL, 0x1ea9dd37UL, 0xf6282481UL, 0x23037769UL, 0xa58079a9UL, 0xa6a8e650UL, 0x12514b2UL, 0x5e6b5021UL, 0x53c4b2f4UL, 0xa08c4acaUL, 0x7ded5508UL, 0xe84c6d06UL, 0xaa26ebdbUL, 0xfdab589cUL, 0x55600c13UL, 0xbfc00cb3UL, 0xd2d1b777UL, 0xe0e3a797UL, 0x2cc3dd6fUL, 0xe55f9a21UL, 0x34bf301UL, 0x53cad7a0UL, 0xdbab5531UL, 0x96a73293UL, 0x150fd21dUL, 0x37dbb70aUL, 0x5f858fa4UL, 0x46851578UL, 0xca37e015UL, 0x6a2f7be8UL, 0xab891420UL, 0x4d1c77b3UL, 0xb8943b41UL, 0x95daca19UL, 0x7c5c567aUL, 0xdd701e7dUL, 0x7d0a7f56UL, 0xd2de6e42UL, 0xbce268acUL, 0x24035628UL},
    {0xeeb34fd6UL, 0x834b2498UL, 0xd365a989UL, 0x924e66dfUL, 0x54c7db4bUL, 0x7a6e0dd2UL, 0xef26ed1bUL, 0x72c99502UL, 0xaad4af79UL, 0x430c488eUL, 0x89d22260UL, 0x8b1ea9bUL, 0x65ceaf72UL, 0xb758d8f7UL, 0x8decd4a3UL, 0x1ffdb75aUL, 0x531643e3UL, 0xe022aa4UL, 0xc0bf0e9cUL, 0x9015f0c1UL, 0xfb5a546bUL, 0x497d895aUL, 0xdd750e4aUL, 0x462f3717UL, 0xa04bff9eUL, 0xa4a4d6efUL, 0xa3f21e85UL, 0xdb37fd27UL, 0x2353e791UL, 0xb9f5789aUL, 0x5934f27bUL, 0xd3c5c6b3UL, 0xb48355f3UL, 0xec2159caUL, 0xe33a7911UL, 0xa52a8471UL, 0x76fb900aUL, 0x1d174a2bUL, 0x19d7c72bUL, 0xa8b34f16UL, 0x5b600330UL, 0x74051c4cUL, 0x4a69b89dUL, 0xbf0659b1UL, 0xdb34653dUL, 0xacf89beUL, 0x4357942aUL, 0x350c49abUL},
};

static short f2(unsigned char a0, unsigned short a1, unsigned long a2);

static short f2(unsigned char a0, unsigned short a1, unsigned long a2)
{
    unsigned short v0 = (unsigned short)0xffffU;
    unsigned char i1, i2, i3, i4;
    v0 = (unsigned short)((unsigned char)((unsigned char)(*p_u8) % ((unsigned char)(t_u16[(a2) & 3]) | 1)) * (unsigned char)(a0));
    if (t_u8[0 & 3], g_u32[2], g_u16[2]) {
    } else {
        for (i2 = 0; i2 < 1; i2++) {
            t_u32[(a1) & 3] = (unsigned long)(((short)(*p_u8) > (long)(*p_u8)) ? 0 : 0);
        }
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
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned char)fz_in[j][6], (unsigned short)fz_in[j][7], (unsigned long)fz_in[j][8]);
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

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
    {0xdeadd190UL, 0xffff37deUL, 0x16879UL, 0x7fff8683UL, 0xb6d6UL, 0x9dfaUL, 0xf523UL, 0x7ffff613UL, 0xdc6fUL, 0x80UL, 0xdeadbcaeUL, 0x89ccUL, 0xdeadfdc2UL, 0xd0c4UL, 0x7fff48aeUL, 0xdead0a16UL, 0x4255UL, 0x5a82UL, 0x4082UL, 0xdead5dc4UL, 0xa8d7UL, 0x5d0eUL, 0x5139UL, 0x12b6UL},
    {0xdf9aUL, 0x44c8UL, 0x85e3UL, 0x1aa9fUL, 0xb48fUL, 0x10ef0UL, 0x1a040UL, 0xec44UL, 0xabe4UL, 0x10b5UL, 0x2c25UL, 0xdeadec95UL, 0x5976UL, 0x3b6eUL, 0xe48fUL, 0x1a18UL, 0x21a1UL, 0xd45cUL, 0xa258UL, 0xffffa3d2UL, 0x1211dUL, 0xa288UL, 0x5e4fUL, 0x868dUL},
    {0x5d36UL, 0x8a95UL, 0xed4fUL, 0xe752UL, 0x7fff1a9eUL, 0x80001222UL, 0x99acUL, 0x8932UL, 0xbc79UL, 0x8bfdUL, 0xffff7b70UL, 0x9f97UL, 0xffffb2fcUL, 0x16761UL, 0xdfcfUL, 0x7fff0230UL, 0x12841UL, 0x64bUL, 0x8a64UL, 0x3f3fUL, 0x3b69UL, 0x93b4UL, 0xa8f9UL, 0x4aa2UL},
    {0x7372UL, 0x2d17UL, 0x6816UL, 0xf37aUL, 0x7f7UL, 0x721eUL, 0x16bf7UL, 0x395bUL, 0xc6eeUL, 0xfaedUL, 0x14018UL, 0x14ea3UL, 0x1e18UL, 0x2312UL, 0x9e56UL, 0x6d51UL, 0x1e1d6UL, 0xbf12UL, 0x67c4UL, 0x19268UL, 0x147b5UL, 0x1a540UL, 0x5725UL, 0x3531UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x8dc1f164UL, 0x875a2d2cUL, 0x148c81c5UL, 0xceb44d50UL, 0xafd3c48bUL, 0xf97ff973UL, 0x440e3895UL, 0x41b6cf2eUL, 0xd1518511UL, 0x8f829f1fUL, 0xdb2f3aa2UL, 0xfe96f24eUL, 0x1a66f2e8UL, 0xa2b275daUL, 0x1a45e01cUL, 0x54b70262UL, 0x676bb167UL, 0xe9529b40UL, 0x580602e8UL, 0xc46755a2UL, 0x79925f7fUL, 0x126dfa35UL, 0xa5187170UL, 0x2b892da5UL, 0x78dda809UL, 0x8a99b394UL, 0xf48f4dcbUL, 0x998b84ccUL, 0xda314f85UL, 0xcb9d3eb4UL, 0xc74f974cUL, 0xd0f3ffbeUL, 0xd063ba5aUL, 0xe589e09dUL, 0x90b3d704UL, 0xa90842deUL, 0x7977e510UL, 0x43c475f7UL, 0x871ed54fUL, 0x41974b67UL, 0xeb88987bUL, 0x430577aaUL, 0x476066d2UL, 0x3bb5e7UL, 0xe8263bd0UL, 0x8272f00UL, 0x743330d1UL, 0x74fc959UL},
    {0x300ad626UL, 0x4b027d7cUL, 0x3edb1559UL, 0xd5a06cf7UL, 0x4e597bb8UL, 0x63d69de2UL, 0x4976c4dUL, 0xc9009448UL, 0xf2a6d50aUL, 0xd5319ed3UL, 0x89bcbe30UL, 0x3de7eb00UL, 0x2cadaf78UL, 0x8de2ffeeUL, 0xef745b11UL, 0x8f430ae3UL, 0x190fa171UL, 0x938d88d6UL, 0x68ab3dfaUL, 0x8002e11UL, 0xa02a5235UL, 0xcb28c415UL, 0xff4ff072UL, 0x31f0b0ebUL, 0x6118a3cUL, 0xed38ba28UL, 0xbc6fff45UL, 0x5ce7eb0cUL, 0x31bf0109UL, 0x4f83d4a5UL, 0xee75867aUL, 0x92fd3e8aUL, 0xd043f542UL, 0x3cef59e3UL, 0x8123fa02UL, 0x78ca0f8fUL, 0x4c7dc530UL, 0x211f1909UL, 0xa91722f6UL, 0x39ec7683UL, 0xb64869faUL, 0x3fe8f09dUL, 0x9326a215UL, 0xa86ad990UL, 0xd2287187UL, 0x59708eaUL, 0x720c93feUL, 0x42b31d0dUL},
    {0xc2a6cddeUL, 0xad0ad4b4UL, 0x6ad9dd9cUL, 0x9edf0af1UL, 0x55a80b9eUL, 0xf4734251UL, 0xd6ec9d03UL, 0x1cca36d8UL, 0x9818ba2fUL, 0x6cde0628UL, 0x45db49d3UL, 0x96568ea8UL, 0x15ffb415UL, 0x19751223UL, 0xeff14326UL, 0xfd940d0aUL, 0x270e3772UL, 0x68af6f9fUL, 0x86575cacUL, 0x1d46ae8cUL, 0x1d892e06UL, 0xea8b4711UL, 0xeead010bUL, 0x4f8f5db5UL, 0xcfbb5abfUL, 0x2191fde2UL, 0x1c8e5f63UL, 0x12350c92UL, 0xd8bbec7UL, 0x40880532UL, 0x7d54bb41UL, 0xa46cf733UL, 0x91d9aedbUL, 0xc318daf9UL, 0xe7ad931cUL, 0x9ca62b08UL, 0x3d5ae749UL, 0x589e9743UL, 0xfc29f1d3UL, 0x38ddd297UL, 0x67eeb4feUL, 0x71dc2525UL, 0xfff93ca6UL, 0x5c5a4e3UL, 0x9c8117d5UL, 0xe7689c08UL, 0xa1b6251bUL, 0x402dca65UL},
    {0x3f842812UL, 0x4e0ea2b0UL, 0x45bd5b63UL, 0x5ff660aaUL, 0x1c9df50eUL, 0xb3b8c035UL, 0xd08f0077UL, 0x1ef42abUL, 0x6e66d40UL, 0xd3641b72UL, 0xe899582UL, 0x6411a60aUL, 0x541d0f9aUL, 0x53e5c6f0UL, 0x12ebea8bUL, 0x2f9300a9UL, 0xba34b98aUL, 0x695fd5deUL, 0x1987d6edUL, 0xc73f7630UL, 0x8aae3a7fUL, 0x106a698dUL, 0x4604b651UL, 0x49b2ba14UL, 0x389d3886UL, 0x8d645079UL, 0xa915ac6fUL, 0x26712f35UL, 0x59793842UL, 0xa93387UL, 0x9e08a1b6UL, 0xeda55db2UL, 0x27493352UL, 0x21266b89UL, 0x2a1a5299UL, 0x31185a57UL, 0x3f87dbe3UL, 0xe38c8d28UL, 0x2dd4a5c8UL, 0xe7f2de53UL, 0x9cb758aaUL, 0x671b7541UL, 0x9f5b14a9UL, 0xe9b43ddcUL, 0x810a2c64UL, 0x4cc5e37dUL, 0x5a4d9dc0UL, 0x942f3ebcUL},
};

static short f2(unsigned long a0, unsigned long a1, unsigned long a2);

static short f2(unsigned long a0, unsigned long a1, unsigned long a2)
{
    unsigned long v0 = 0127;
    unsigned char i1, i2, i3, i4;
    a0 = 00;
    t_s32[((unsigned short)(*p_u16) % ((unsigned short)(g_u16[3]) | 1)) & 3] = (long)((unsigned char)((unsigned long)(g_s8[0]) >= (unsigned short)(g_s8[3])) * (unsigned char)(a0));
    return (short)(v0);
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
        fz_res[j * 8 + 2] = (unsigned long)f2((unsigned long)fz_in[j][6], (unsigned long)fz_in[j][7], (unsigned long)fz_in[j][8]);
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

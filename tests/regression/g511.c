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
    {0x3213UL, 0x800008b1UL, 0x2badUL, 0x682dUL, 0x80005dc0UL, 0xca89UL, 0xa459UL, 0xbdd4UL, 0x2754UL, 0xdead5411UL, 0xffff03d9UL, 0xfffff71dUL, 0x3518UL, 0x48e1UL, 0x18c5eUL, 0xb6b6UL, 0xad9cUL, 0xa01eUL, 0x8000b8ecUL, 0xe2b0UL, 0xbe7fUL, 0xdd31UL, 0x1ab37UL, 0xdeadbd70UL},
    {0x11842UL, 0x4ca1UL, 0x7fff7e6bUL, 0x4bbUL, 0xe5e0UL, 0x1962UL, 0x4ca5UL, 0x6a35UL, 0x47aUL, 0x1a077UL, 0x9d97UL, 0xbaa1UL, 0x6145UL, 0xdfc2UL, 0x664aUL, 0xefc2UL, 0x1f054UL, 0xc0feUL, 0xe0f6UL, 0xef51UL, 0xab5eUL, 0x8621UL, 0xf444UL, 0x1c55UL},
    {0xdead2438UL, 0xd5a8UL, 0x1befdUL, 0xfa96UL, 0x7fffd191UL, 0x9b8fUL, 0x1cf4cUL, 0x52fUL, 0xb0d9UL, 0xffffa1d4UL, 0x780bUL, 0x5563UL, 0x15c27UL, 0x927fUL, 0xdd53UL, 0xdead665eUL, 0x80006717UL, 0xb0bUL, 0x593UL, 0xa72fUL, 0x55d4UL, 0x1c1b5UL, 0xa65eUL, 0x829UL},
    {0x6422UL, 0x1534UL, 0xdeadcd51UL, 0x14128UL, 0xa03UL, 0xbb8UL, 0x2638UL, 0x22e9UL, 0x2614UL, 0x1b1c7UL, 0x800058faUL, 0xedc9UL, 0x74e9UL, 0xdead99c6UL, 0x2bbfUL, 0xb2ccUL, 0xffff74aeUL, 0x518dUL, 0x1149UL, 0x45e0UL, 0x7fffec54UL, 0x7ffffd80UL, 0x1bbcbUL, 0x1e3bUL},
};
static const unsigned long fz_gl[4][48] = {
    {0x36b1cec1UL, 0xb9df4b7cUL, 0x436aca98UL, 0xbb78d08bUL, 0x828bb264UL, 0x32bd4938UL, 0x865c90c1UL, 0x131dcc96UL, 0x38f97d2bUL, 0xe38042d1UL, 0xf36782b7UL, 0x51d66a7fUL, 0x5fcbce40UL, 0xa0aad781UL, 0x509cd7faUL, 0x7abf21e3UL, 0x6cfb758fUL, 0xa9f7a099UL, 0x93bec8c9UL, 0x4f8bceb5UL, 0xe53eb280UL, 0xd638d1f6UL, 0x8ec0099UL, 0xaab53f07UL, 0x23952e81UL, 0x2e12d000UL, 0xefa6b92dUL, 0x2c92b49cUL, 0x338895b9UL, 0x97abd6d1UL, 0xe31560a1UL, 0x8b4fcf62UL, 0x9b8decc4UL, 0x70502c6eUL, 0xe6bef6fcUL, 0xb59d2b9UL, 0xe11b400dUL, 0x2eb3f2bUL, 0x63b89c3cUL, 0x73d8b182UL, 0xe71c6540UL, 0x5d1e70d9UL, 0x2cb644f5UL, 0xe7053b46UL, 0x26b66396UL, 0x7b36979dUL, 0x905b5392UL, 0x9ee49468UL},
    {0x538e714cUL, 0xeeb3f486UL, 0xa1aba6f7UL, 0x5e622643UL, 0xb1af485dUL, 0x2e9bd1bUL, 0xc7b8502aUL, 0x138299e8UL, 0xeba1eebUL, 0xd4ed282bUL, 0xbc6605a6UL, 0x59151959UL, 0x98144734UL, 0x6300f247UL, 0x5167fbceUL, 0xe82bcceUL, 0xcaeb27f1UL, 0xac5390e4UL, 0x9c61c1a8UL, 0xa1eddbbaUL, 0x407e606bUL, 0x17f6ba69UL, 0x29a23a3UL, 0x54794fcbUL, 0x9becf26dUL, 0x4fd35e86UL, 0x38485dfdUL, 0xa164f466UL, 0x3c113556UL, 0x9c6bdd73UL, 0x643b29f8UL, 0xd27d9395UL, 0xd0eafcc2UL, 0x75caf04UL, 0xd5d0872fUL, 0x725ec9fdUL, 0x342102f6UL, 0x68839503UL, 0xa9855111UL, 0x3c4c771dUL, 0x93a28921UL, 0xa992f299UL, 0x74943b48UL, 0x5d78b8f9UL, 0x2155b2deUL, 0x53abde17UL, 0x9336c2f1UL, 0x67f8223cUL},
    {0x54005c47UL, 0xd6e5289dUL, 0x6316760bUL, 0xfafd2ce4UL, 0x4190f552UL, 0x39ca79c4UL, 0xffe4d981UL, 0xa08fd9dUL, 0x92edb64eUL, 0xcbdbfc6fUL, 0xb35b9d7dUL, 0x7d6673e4UL, 0xbbb8f67bUL, 0x4d8a3e8eUL, 0xa65220a7UL, 0x5e70f729UL, 0xb42f5157UL, 0xe6c7004aUL, 0xa0c41772UL, 0xc3ad6443UL, 0xe0c63dcaUL, 0xcd6323cUL, 0x1f17037cUL, 0x5cbd7748UL, 0x4ad9388eUL, 0x92de01c3UL, 0xad92ab29UL, 0xba675d0UL, 0xbbfee6ffUL, 0xb21ef82aUL, 0x827425d1UL, 0xb2c5e262UL, 0x50117e78UL, 0x6bfccd18UL, 0xe0d52ad3UL, 0xfe9ce95bUL, 0x5a77b02fUL, 0x44869945UL, 0xedb63352UL, 0x6469111UL, 0x292c64d9UL, 0xff1bc7c8UL, 0x9b27b206UL, 0x37b90e3fUL, 0x64f2585cUL, 0xfdd472acUL, 0xabf37c21UL, 0xcceda7c5UL},
    {0x4f262077UL, 0x50ad2bdUL, 0x8a03a11bUL, 0x22738625UL, 0xf31494beUL, 0x411c97a5UL, 0x6d5e2395UL, 0x6d5f0a73UL, 0xb4bdd98bUL, 0x417a16ceUL, 0x30f958caUL, 0x31fc0dbUL, 0x250fc794UL, 0xe07e8fd9UL, 0x137eabe1UL, 0x8303676dUL, 0xd7871a6fUL, 0xf41b76e6UL, 0xfe42f79eUL, 0x547e4163UL, 0xdc85bdeeUL, 0x99cdda8eUL, 0x90d444c7UL, 0xc2b67f80UL, 0x6714f497UL, 0x70e7bd26UL, 0x874c70e0UL, 0x48071bdbUL, 0xdb6c9cd9UL, 0x4c6f4cf7UL, 0x96c2a75UL, 0xf3a2473cUL, 0x5c8ee97cUL, 0xe3716440UL, 0x1caf5d44UL, 0x23e6b237UL, 0xfc092b81UL, 0x3f488cc4UL, 0xce992db2UL, 0x1654063bUL, 0xa42a5f4dUL, 0x3c45b080UL, 0xa8f40801UL, 0x78a1f9b0UL, 0x27a411f1UL, 0x3e23f6fUL, 0xaf8b9eb2UL, 0x362f5ce0UL},
};

static unsigned long f6(long a0, long a1, unsigned short a2);

static unsigned long f6(long a0, long a1, unsigned short a2)
{
    unsigned short v0 = (unsigned short)0x7fffffffUL;
    unsigned char v1 = (unsigned char)0xffffU;
    unsigned long v2 = 02;
    unsigned char i1, i2, i3, i4;
    g_s32[2] = (long)((unsigned short)(a1) * (unsigned short)(v2));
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
        fz_res[j * 8 + 6] = (unsigned long)f6((long)fz_in[j][18], (long)fz_in[j][19], (unsigned short)fz_in[j][20]);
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

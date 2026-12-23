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
    {0x4204UL, 0x7fffbc58UL, 0xc68bUL, 0x2e7UL, 0x8328UL, 0x7fff631eUL, 0x7d83UL, 0x7390UL, 0xa1c3UL, 0xe671UL, 0x1e84dUL, 0xe21dUL, 0x10feUL, 0x57d2UL, 0x95e5UL, 0x1d57eUL, 0x770fUL, 0xf50eUL, 0x403cUL, 0x8c5aUL, 0x2c4dUL, 0x450UL, 0x8000dcf5UL, 0xd6f9UL},
    {0xffff8c09UL, 0x9603UL, 0x7fffef26UL, 0x308UL, 0xdeadd73fUL, 0x8d44UL, 0x3d45UL, 0xfcafUL, 0x7498UL, 0x8000c1c6UL, 0x7445UL, 0x820aUL, 0x317dUL, 0xc78bUL, 0x8cd3UL, 0x8000d1e5UL, 0x6c62UL, 0xa88aUL, 0xb0ccUL, 0x8000838fUL, 0x38bcUL, 0xcde8UL, 0x19d5UL, 0xa9ebUL},
    {0xdef6UL, 0x7562UL, 0x1fa9UL, 0xd7a8UL, 0x1069bUL, 0xdda0UL, 0x4166UL, 0xcf0bUL, 0x8000d8b3UL, 0xdead85e0UL, 0x1a0aUL, 0x235fUL, 0x801bUL, 0x4618UL, 0x2182UL, 0x307aUL, 0xc6c7UL, 0xdacdUL, 0x7fff6a8aUL, 0x379fUL, 0xb8d3UL, 0x3765UL, 0xe953UL, 0x7fff1c96UL},
    {0x980aUL, 0x16b2dUL, 0x13051UL, 0x5ff7UL, 0xf97UL, 0x4741UL, 0x7322UL, 0xdead776cUL, 0xffff8023UL, 0x382eUL, 0x7505UL, 0x1419cUL, 0x7fff0449UL, 0xdead512cUL, 0xb81fUL, 0xbf36UL, 0x80c4UL, 0x13d5UL, 0x9fb9UL, 0xffff5923UL, 0x768fUL, 0xac5dUL, 0x9a45UL, 0x3d46UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x9d461591UL, 0x17837b0cUL, 0x8fef1294UL, 0xdd851627UL, 0x46d5c9ccUL, 0x38db1cc1UL, 0x839dd21bUL, 0x5d4ec98dUL, 0xde182b46UL, 0x24f7c043UL, 0x8cae30efUL, 0xc4a45bbfUL, 0x9b62cb35UL, 0xfaf12b96UL, 0xf0b998f1UL, 0xa507f71cUL, 0x3137d5fUL, 0xd90ed83aUL, 0x7ba3c437UL, 0x5fdca0feUL, 0x248b9662UL, 0x80185b05UL, 0x51fa9fcaUL, 0x6dc73878UL, 0x66ba7758UL, 0xd04ac0c1UL, 0x798aad77UL, 0x7356e573UL, 0xc617e889UL, 0xb1240012UL, 0x721ffd11UL, 3200372674UL, 0xd5fa9ca7UL, 0x629dc301UL, 0x43ebbc27UL, 0x6616c9e2UL, 0xadb18dafUL, 0xdfd4b48bUL, 0x9a8e8aa7UL, 0xaa3b3a77UL, 0x81f7db00UL, 0xa0eae54UL, 0x9abaa749UL, 0x83966ccdUL, 0xbba82a14UL, 0x2d26f2ecUL, 0x5377fae7UL, 0xd5e043ebUL},
    {0x9f99ae8bUL, 0x5e76f49dUL, 0xed98a007UL, 0xd50c0be6UL, 0xa85e09eeUL, 0xa0e47eeeUL, 0xe59300fUL, 0xbc248737UL, 0x748c6583UL, 0x51036826UL, 0x46b61910UL, 0xc9348804UL, 0xf7d034eaUL, 0x6f5665d5UL, 0xf7fec803UL, 0xa9e06db6UL, 0x5f60e8cUL, 0xf3b8d169UL, 0x54390cceUL, 0x17f2f3c3UL, 0x4eb382caUL, 0xf1b323d7UL, 0x1b1b70adUL, 0x14476a16UL, 0xa831d4cfUL, 0x53e53d74UL, 0x93208449UL, 0xa7e3d80UL, 0xfff5ddccUL, 0x3e7ac47UL, 0xe11d9718UL, 0x8ad42328UL, 0x8a0f5042UL, 0xfc9839d5UL, 0xc1ab5UL, 0x17580329UL, 0xac8d9c5UL, 0x7b4742afUL, 0x3ef9efe5UL, 0xc5a3ff03UL, 0x656b2dfUL, 0x63e567f5UL, 0x5173e627UL, 0x268f4672UL, 0x70e96e36UL, 0xf4de47e4UL, 0x81d6eed7UL, 0x1c2cd269UL},
    {0x727241e3UL, 0xc4bcf89eUL, 0x7e78acb0UL, 0x5ad07775UL, 0x7b7d74f7UL, 0x178116ddUL, 0x3c904f1cUL, 0x5b770f38UL, 0xfccc3482UL, 0x13e5a78bUL, 0x6d787cecUL, 0x1b0f0d4dUL, 0x731b9d7fUL, 0x4083f68eUL, 0x3ec6b95aUL, 0xec43f625UL, 0x8f141240UL, 0x34151e38UL, 0x3e29d88bUL, 0xf4353cf5UL, 0x1caf0c0aUL, 0x22b876e1UL, 0xf5a2715cUL, 0x910235c2UL, 0xa9d21e2bUL, 0xcf1257e5UL, 0x171c1beaUL, 0xc4b1aca7UL, 0x69f85724UL, 0xe2a85339UL, 0x522552bdUL, 0xf19d2767UL, 0x253186cUL, 0x7ffa4feUL, 0x39af50e1UL, 0xddbb5dUL, 0xdd9e9fcbUL, 0x4120ed55UL, 0x3bdab36eUL, 0xbace0941UL, 0xee17e390UL, 0x89f75ebaUL, 0xc10daaceUL, 0x5d2fc852UL, 0x14c03000UL, 0x76d12ce2UL, 0xb55e8e81UL, 0x1cbd92f7UL},
    {0x7e4511f0UL, 0x3171a056UL, 0x9a11a097UL, 0x31810ef5UL, 0x1fce5d89UL, 0x6fbb749aUL, 0x10aea587UL, 0xfebda14cUL, 0xaee74095UL, 0xa11e849dUL, 0x7f2f6bcaUL, 0xe4b710dcUL, 0xe47685c1UL, 0xe7563732UL, 0x80d4631aUL, 0xed12ca33UL, 0x540c48dUL, 0x9f65ce42UL, 0xdd94f239UL, 0xcb942719UL, 0x1e54f413UL, 0xb466546bUL, 0x3e3a529eUL, 0x12f6053UL, 0x69d9656dUL, 0x9bc4a36aUL, 0x5a88013fUL, 0xa888506aUL, 0x47712660UL, 0x18132cecUL, 0xade6b08eUL, 0xfcff79ddUL, 0x88ba52a3UL, 0x217c0543UL, 0xd885918eUL, 0x3e146808UL, 0xef22d5cUL, 0x1813bb0fUL, 0x1c5130e1UL, 0x780c7fbdUL, 0xa5d2493UL, 0xa77b8267UL, 0x7d97960aUL, 0x579fcdb8UL, 0xa46d2b8fUL, 0x760f650fUL, 0x23ba4451UL, 0xa90d823eUL},
};

static signed char f0(long a0, unsigned long a1, long a2);
static unsigned long f1(unsigned char a0, long a1, unsigned char a2);

static signed char f0(long a0, unsigned long a1, long a2)
{
    unsigned char i1, i2, i3, i4;
    return 00;
}

static unsigned long f1(unsigned char a0, long a1, unsigned char a2)
{
    unsigned short v0 = (unsigned short)0x10000UL;
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
        a1 = 00;
    }
    v0 = (unsigned short)((unsigned short)(f0(4660, a0, g_u8[1])) >> ((a1) & 15));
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
        fz_res[j * 8 + 0] = (unsigned long)f0((long)fz_in[j][0], (unsigned long)fz_in[j][1], (long)fz_in[j][2]);
        fz_emp[j * 8 + 0] = fz_empreinte();
        fz_res[j * 8 + 1] = (unsigned long)f1((unsigned char)fz_in[j][3], (long)fz_in[j][4], (unsigned char)fz_in[j][5]);
        fz_emp[j * 8 + 1] = fz_empreinte();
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

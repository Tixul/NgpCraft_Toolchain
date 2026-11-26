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
    {0xf01bUL, 0x977eUL, 0xc6efUL, 0x57fdUL, 0x7fffbdb3UL, 0x7fffd3b7UL, 0x800054eaUL, 0x1d7aUL, 0x6c89UL, 0x126b6UL, 0xa3f8UL, 0xffffe4cdUL, 0x8000b2ddUL, 0x4c1UL, 0x3d86UL, 0xf25cUL, 0x8490UL, 0x878UL, 0xcdefUL, 0x16312UL, 0xffff52f9UL, 0x1857UL, 0x7fffd949UL, 0x2d23UL},
    {0xf450UL, 0x738cUL, 0xfc0cUL, 0xd4c1UL, 0x4021UL, 0x4061UL, 0x50e8UL, 0xb8aaUL, 0x8c9fUL, 0x42fUL, 0xc2c5UL, 0x8000bbb3UL, 0x3b7cUL, 0xabdaUL, 0x271eUL, 0xd982UL, 0xb935UL, 0x7fff9addUL, 0x9c02UL, 0x1b8aUL, 0x52eUL, 0x6dbaUL, 0x8000ded9UL, 0x6775UL},
    {0x71e1UL, 0x14cd6UL, 0x7a92UL, 0x8259UL, 0x6304UL, 0xb059UL, 0x3b26UL, 0x4c1eUL, 0xfad6UL, 0xffff14abUL, 0x915bUL, 0x766bUL, 0xdead502eUL, 0x8000bcb4UL, 0x28e7UL, 0xd8b9UL, 0x569cUL, 0x3194UL, 0x18e5UL, 0xa181UL, 0xd87aUL, 0x903fUL, 0x738cUL, 0x9dbdUL},
    {0xffff44e6UL, 0x3fb1UL, 0xf60bUL, 0xd4e0UL, 0x6b9cUL, 0xb4b8UL, 0xb1feUL, 0x1cd7UL, 0x9291UL, 0x78ecUL, 0x45e7UL, 0x859cUL, 0x13dbUL, 0x4c7aUL, 0x1a918UL, 0x6a4bUL, 0xffffdcfeUL, 0x8337UL, 0x56c3UL, 0xccefUL, 0x13eaaUL, 0xffff0fe2UL, 0x5beeUL, 0x87d6UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x6f9eb153UL, 0xa6d0e88dUL, 0x67769a3eUL, 0x481111e0UL, 0x950e8c13UL, 0x91c7918bUL, 0x4ff89702UL, 0x39e7520dUL, 0xefae5168UL, 0xa3a0da73UL, 0x2656bf4UL, 0xf8fab2e1UL, 0x3297acf3UL, 0x14d45f7UL, 0xde3c5b21UL, 0xca90c74dUL, 0x8c4149bbUL, 0x6413a1c8UL, 0xbbf4f111UL, 0x722555deUL, 0x7b29c343UL, 0x33adad8cUL, 0x9f1a9a0eUL, 0x1485dea2UL, 0x447ff49fUL, 0xdc9affd6UL, 0xf4f6556fUL, 0xe592c74bUL, 0x278cc4d7UL, 0xdbf98384UL, 0x7cfd03fdUL, 0x639d3b4fUL, 0xab00a056UL, 0xf36c174bUL, 0xfe492509UL, 0xa6f7a232UL, 0x5bde2ec9UL, 0x7390e8a5UL, 0xcebeb74fUL, 0x5f06bdb8UL, 0x3967dcffUL, 0x5366b9afUL, 0xe58c6df5UL, 0x443d5d2aUL, 0xd1bd7a2bUL, 0x2d5e74fdUL, 0x1f8b72f2UL, 0x78e31db0UL},
    {0x10c02160UL, 0x36404204UL, 0x7f46cbb0UL, 0x3ee47b54UL, 0xac786854UL, 0x7a3e0777UL, 0x31f5845fUL, 0xc4b4493UL, 0x3dce8a42UL, 0xec534ea6UL, 0xe9522764UL, 0x2e4f1467UL, 0x3e90a4faUL, 0xa9eb4b79UL, 0xa62e1b26UL, 0xfb6a31d5UL, 0xd3723a31UL, 0x4fa4eb9dUL, 0x4cd5d2e5UL, 0xa6b830f2UL, 0xb833bdf5UL, 0x6198ef12UL, 0x8bc97933UL, 0x70b50bedUL, 0x91a43c50UL, 0xe9ea35eeUL, 0x7f3e087cUL, 0xf6a9f9feUL, 0xefdf24b7UL, 0xdcac38e7UL, 0x17087d7UL, 0x1853d207UL, 0x3ccb9623UL, 0x8e1a4fa7UL, 0xcb6fe571UL, 0x3160bfddUL, 0xbe1ab37cUL, 0xcf98b9ecUL, 0x4c8661cbUL, 0xe4a3671aUL, 0x30fd3474UL, 0xb5221963UL, 0x16d961bfUL, 0xa029ee2aUL, 0x2c383052UL, 0xd547fcfdUL, 0xf90ceb4dUL, 0x54403bc1UL},
    {0xa9587f38UL, 0x13fae75aUL, 0x8de5d32dUL, 0x826cbe29UL, 0x5e2bbcedUL, 0x7fef37a5UL, 0xff496cc7UL, 0xb6fd33a5UL, 0x2fc9adf3UL, 0xa0131252UL, 0xc3d5e49dUL, 0x4b534698UL, 0xbdafda8dUL, 0x250d95f8UL, 0xd673374bUL, 0xa1cfb1a2UL, 0xd643b311UL, 0x3816abfaUL, 0xd158f458UL, 0xd10c7d6aUL, 0x336d1593UL, 0x40d67528UL, 0x29cde84dUL, 0x91a7148cUL, 0xe58f76ddUL, 0x8cbfce02UL, 0x8565e2f7UL, 0x25e205b6UL, 0x59237555UL, 0x9a69b70aUL, 0xf7c1c1bfUL, 0x1871d3b1UL, 0x44934963UL, 0x7c96fb5UL, 0x4dd66363UL, 0x8d439f55UL, 0xe82d118bUL, 0xd527c25UL, 0xffaeedf5UL, 0x5c7a72UL, 0x1a4389afUL, 0x1f5c705cUL, 0x3a16c451UL, 0x60801e87UL, 0xa9755e14UL, 0x8081bcfeUL, 0x829895acUL, 0x8b3604d9UL},
    {0x63af3d64UL, 0xc1a70b22UL, 0x526162a2UL, 0xa1b33bc8UL, 0xc5bd79d9UL, 0x3a19eda8UL, 0xd758563aUL, 0x24b3350fUL, 0xc2e6edb1UL, 0xee2402fUL, 0x763a8b34UL, 0x333b819cUL, 0xe3c6f3fbUL, 0xdbe9dd04UL, 0xbbada499UL, 0xf600eb38UL, 0xa8c09288UL, 0x97590579UL, 0xe359e3d0UL, 0x325fbf13UL, 0xa98996aaUL, 0xa519230aUL, 0x86cb2f2cUL, 0x9878706eUL, 0x18730b73UL, 0x1c3c99b5UL, 0xbd042fd5UL, 0x2a1d141bUL, 0x38833b4bUL, 0xe5ec750dUL, 0x968dcef0UL, 0xdfb93df8UL, 0x1cec413bUL, 0xac09284fUL, 0x49ba0fe1UL, 0x8426636bUL, 0xfdc2de33UL, 0x1d9d690fUL, 0xaec97ffaUL, 0xff9987eeUL, 0xc8448af4UL, 0xb068ec33UL, 0xefb7fdcfUL, 0x2bcb3005UL, 0x2d3ae7c3UL, 0x6d1190a6UL, 0xe1ce9e8eUL, 0xd74b142dUL},
};

static unsigned short f3(signed char a0, short a1, unsigned short a2);

static unsigned short f3(signed char a0, short a1, unsigned short a2)
{
    unsigned char v0 = (unsigned char)0x7fffffffUL;
    long v1 = (long)0xffffU;
    unsigned char i1, i2, i3, i4;
    if (01 * 01) {
        if (00 | 1) {
            g_u16[2] = (unsigned short)(0 ? (0 || 0) : ((unsigned char)(g_s32[2]) * (unsigned char)(255)));
        } else {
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
        fz_res[j * 8 + 3] = (unsigned long)f3((signed char)fz_in[j][9], (short)fz_in[j][10], (unsigned short)fz_in[j][11]);
        fz_emp[j * 8 + 3] = fz_empreinte();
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

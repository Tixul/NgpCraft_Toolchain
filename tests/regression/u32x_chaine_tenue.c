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
    {0x1d2ecUL, 0xfeefUL, 0x648eUL, 0x217eUL, 0xdead64deUL, 0xdeadf45bUL, 0x80f1UL, 0x7fff90e5UL, 0x80007ff5UL, 0xe1eeUL, 0x177dUL, 0xaf59UL, 0x94efUL, 0x8f9fUL, 0x5abeUL, 0x87d8UL, 0x31daUL, 0xf1fbUL, 0xc47UL, 0xb4b3UL, 0x4972UL, 0x7ffffe7aUL, 0x5adUL, 0x75a8UL},
    {0x1e56eUL, 0x185ccUL, 0xd25fUL, 0xd220UL, 0xc6acUL, 0x6ca1UL, 0x1b1aUL, 0xd05fUL, 0x1505UL, 0xd850UL, 0x7fffc0bfUL, 0xdead1c95UL, 0x3daaUL, 0xdead7683UL, 0x52fdUL, 0xc22cUL, 0x356fUL, 0x4cb1UL, 0x9970UL, 0x3e49UL, 0x89c6UL, 0x8000c8feUL, 0x3b7bUL, 0xdead43b4UL},
    {0xffff12feUL, 0x7fff7ebdUL, 0x10d42UL, 0x8000790aUL, 0x8525UL, 0xe98bUL, 0x1881aUL, 0x7fff49f8UL, 0xffff6505UL, 0x74bdUL, 0x65ccUL, 0xe51fUL, 0x101f8UL, 0x6c9bUL, 0x7fff0bfbUL, 0xb6f8UL, 0xb2aeUL, 0xc8cdUL, 0x41b6UL, 0xffff5befUL, 0xa3bbUL, 0xb8ceUL, 0x344UL, 0x1f92fUL},
    {0x8222UL, 0x17f57UL, 0x10583UL, 0x80002997UL, 0x4fb4UL, 0x2e87UL, 0xd57UL, 0x31b9UL, 0x92e9UL, 0x6835UL, 0xa2d4UL, 0xa63eUL, 0xe0c9UL, 0xffff6a85UL, 0xffffecf4UL, 0x3752UL, 0x15d96UL, 0x39d9UL, 0x18e4UL, 0xffffdeedUL, 0xffffcef4UL, 0x53b3UL, 0xd5e1UL, 0xbf5cUL},
};
static const unsigned long fz_gl[4][48] = {
    {0xe90af9f0UL, 0x59966322UL, 0x3bc06f3aUL, 0xdbf5638aUL, 0x5e6914f5UL, 0x3d63f0fbUL, 0x801455f8UL, 0x57378f39UL, 0xcdf36e59UL, 0xdf5de6c8UL, 0x7d8d0b8fUL, 0x8b97b4a1UL, 0xd3dd6f28UL, 0xeb1fdb4cUL, 0x70b47d4bUL, 0x290f1de4UL, 0xf389486dUL, 0xad171b43UL, 0xa7573317UL, 0x4418967bUL, 0x50ab9917UL, 0xe6616e30UL, 0x436803cdUL, 0xebb65fd9UL, 0xf22d5cdcUL, 0x9036576dUL, 0x5df6f4bfUL, 0x989a6f8eUL, 0x1a823140UL, 0x66b9a656UL, 0x95688feeUL, 0xbfc4c388UL, 0x3ce570a5UL, 0xb253efbaUL, 0x4edf2cf3UL, 0x1fb6d020UL, 0x63c8dfc8UL, 0xed231a9UL, 0x16e81146UL, 0x8d81da1dUL, 0xfdd9bda6UL, 0x6ed9bfc6UL, 0x6d1cba9fUL, 0xd2815e5aUL, 0xff3730d8UL, 0x2c9ac280UL, 0xcb5da3a1UL, 0xb1581919UL},
    {0x70d654dfUL, 0x3a02e544UL, 0x97cc1cb7UL, 0x3a4f2459UL, 0xda5a95f1UL, 0x4426ca27UL, 0xfd7c8fe0UL, 0xdba37379UL, 0x16998356UL, 0xb14fa903UL, 0x52206823UL, 0x18297e1cUL, 0x8d5bc303UL, 0xa86ee95dUL, 0x7bc8c61fUL, 0xa6534b2fUL, 0xfc4c1673UL, 0xa19cbc60UL, 0xa8e2d9c8UL, 0x7d7f75f4UL, 0x5d7a9680UL, 0x8f3a047bUL, 0xfa64fe80UL, 0x8d15344fUL, 0xdaccf935UL, 0x1585db56UL, 0x9bf87244UL, 0x54fbce2eUL, 0xf05c7767UL, 0x6ea6c076UL, 0xb90def5cUL, 0x9f85034UL, 0xbbb494d0UL, 0x43a4d415UL, 0xdf932f89UL, 0x3fee5bc5UL, 0x8f4749d1UL, 0x5cbf2719UL, 0xac3f500bUL, 0xfed2b0c2UL, 0x32005f0fUL, 0x5b1a431aUL, 0x896242d9UL, 0xfba29c73UL, 0x93332de8UL, 0x1e2fd8bdUL, 0x1dc331e4UL, 0x39f27463UL},
    {0x390184c4UL, 0xdd7a0267UL, 0xb21ae92fUL, 0x59d98ba4UL, 0xcda3cd20UL, 0xa2bb9844UL, 0x8a5598aUL, 0xc9e977ccUL, 0xf8f63b94UL, 0x2042af70UL, 0x8725a590UL, 0x91d6b990UL, 0x9f957bf8UL, 0xa89c38bdUL, 0x49731dd7UL, 0x4b4b88a6UL, 0xb2f85564UL, 0x3cd3bd14UL, 0x69b125a9UL, 0xc5b79bcfUL, 0xd1c58e1bUL, 0xf2b62498UL, 0x1d363650UL, 0x5431b16bUL, 0xf8e83cc4UL, 0x8ef8099fUL, 0x572cd18fUL, 0x7653efdcUL, 0xd763a27dUL, 0x9977e666UL, 0x489047fUL, 0xfda69f70UL, 0x403c3c2cUL, 0x41d7045eUL, 0xe59ffd64UL, 0x778a0daaUL, 0xafc8956dUL, 0x421b21daUL, 0xef3a7ab8UL, 0xd7169997UL, 0x2520d262UL, 0x184274d6UL, 0x9ee3758fUL, 0xd8b4e6d4UL, 0x2572be05UL, 0x58d89dafUL, 0x9e2e3922UL, 0x8a93bc39UL},
    {0xbfd8168cUL, 0x4de91e4dUL, 0xe3507eefUL, 0x7641701aUL, 0xb21dca2fUL, 0x69e4f1fdUL, 0x4c8263f6UL, 0x885ad426UL, 0xac742c98UL, 0xf8f43bd4UL, 0x5763c0afUL, 0xe9436594UL, 0x399230ddUL, 0xd5d1e71cUL, 0x264c359UL, 0xb329cd69UL, 0xd35e64baUL, 0x932ebf02UL, 0xd53dd94aUL, 0xebd91ef5UL, 0x1e25ed60UL, 0xef61100eUL, 0xdc7fdda4UL, 0xfcadb660UL, 0x5f8c95efUL, 0x978daa4dUL, 0xd84ca557UL, 0x974da9faUL, 0xbb4f00edUL, 0x1e9bd7efUL, 0x48254756UL, 0xfe2e8beaUL, 0xc21494a1UL, 0xbd0efbc7UL, 0x348444b5UL, 0xe897a98cUL, 0x771d45daUL, 0x7fd2ca2bUL, 0x70b0df28UL, 0xd4f8c4c5UL, 0x642db1d6UL, 0xf4c401a0UL, 0xc6226706UL, 0xfa6ebd63UL, 0x5bb8a72dUL, 0x97537704UL, 0xca45a298UL, 0x85995dd4UL},
};

static signed char f7(unsigned long a0, unsigned char a1, signed char a2);

static signed char f7(unsigned long a0, unsigned char a1, signed char a2)
{
    long v0 = (long)0xdeadbeefUL;
    unsigned char v1 = (unsigned char)0x80000000UL;
    long v3 = 05;
    unsigned char i1, i2, i3, i4;
    t_u16[(01 ^ (unsigned char)(g_u8[0])) & 3] = (unsigned short)((t_s16[(v0) & 3]) ? (a0) : (t_s8[(*p_u8) & 3]));
    (*p_u16) = (unsigned short)((unsigned char)((v0) & 7) ^ (unsigned char)(v3));
    return (signed char)(t_s16[((long)(v1) >> ((g_s8[1]) & 31)) & 3]);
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
        fz_res[j * 8 + 7] = (unsigned long)f7((unsigned long)fz_in[j][21], (unsigned char)fz_in[j][22], (signed char)fz_in[j][23]);
        fz_emp[j * 8 + 7] = fz_empreinte();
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

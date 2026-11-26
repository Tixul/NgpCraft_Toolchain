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
    {0xdead798cUL, 0x373cUL, 0x5ef0UL, 0xcff2UL, 0x80001667UL, 0x6475UL, 0x391UL, 0x18c06UL, 0x413aUL, 0xdead3139UL, 0xb7b2UL, 0xc3f1UL, 0xc602UL, 0xe473UL, 0x6decUL, 0xac4cUL, 0xffff3c17UL, 0x7fffabadUL, 0x10ee8UL, 0xf8bcUL, 0xffff2494UL, 0xb4afUL, 0xfffff9deUL, 0x1af9UL},
    {0x54d2UL, 0xe12dUL, 0x84b8UL, 0x3d77UL, 0x928UL, 0xca8eUL, 0x7fffee3fUL, 0x71edUL, 0xffffd6fcUL, 0xba82UL, 0x6f8bUL, 0x7fff5b3dUL, 0x76a4UL, 0xe5fcUL, 0x55acUL, 0x3365UL, 0xec8fUL, 0xccedUL, 0x7d9UL, 0x3da6UL, 0x55b2UL, 0xab94UL, 0xb78bUL, 0x7fff8ec5UL},
    {0xbabeUL, 0xffff7f66UL, 0x4e3fUL, 0xacbfUL, 0x8000a8f8UL, 0x389dUL, 0xd2baUL, 0xd18UL, 0x8c10UL, 0xb9f9UL, 0x6628UL, 0xffff9571UL, 0xffff79acUL, 0xe01fUL, 0x5f2dUL, 0xffff1dfdUL, 0xb9bfUL, 0x76f5UL, 0xa561UL, 0x7fff3347UL, 0x1c377UL, 0x17954UL, 0xf734UL, 0x88UL},
    {0x4615UL, 0xeadeUL, 0x4f66UL, 0xb3e9UL, 0xecebUL, 0x2d75UL, 0xc8b5UL, 0x144fUL, 0x18a9UL, 0x4538UL, 0xa4f4UL, 0x18d8UL, 0x4d15UL, 0x96f5UL, 0x3066UL, 0xfc1bUL, 0xe79eUL, 0xffff56e8UL, 0xffa0UL, 0xede4UL, 0xffff6414UL, 0x48c1UL, 0x60dcUL, 0x1b0UL},
};
static const unsigned long fz_gl[4][48] = {
    {0x8db96014UL, 0xdabe3043UL, 0x941da64fUL, 0x11ac1f66UL, 0x5c9e4f85UL, 0x1dd4a182UL, 0xdae6ba65UL, 0x24b99716UL, 0x7a8c1278UL, 0x264a1fd9UL, 0xfcfa9ee1UL, 0x5fa78fdbUL, 0x3a083204UL, 0x91018467UL, 0x196cc721UL, 0xeaf44abcUL, 0xf7887733UL, 0x16fdf1a9UL, 0xbd5981d7UL, 0x176d045dUL, 0x304f50ddUL, 0x80c231ccUL, 0x410f1670UL, 0x1bdf4d77UL, 0xafdcd02cUL, 0xe1d673fUL, 0xea12a35fUL, 0x64b357e8UL, 0x771e882eUL, 0x57499cc3UL, 0x716bc744UL, 0x9165df41UL, 0xe6b6599dUL, 0x86c6355bUL, 0xe9350a3eUL, 0x42b951a9UL, 0x73230baeUL, 0xdba63321UL, 0x60399a43UL, 0xebfa8cf5UL, 0xc8c6e7baUL, 0xb944b04dUL, 0xf803d021UL, 0x5380ffc6UL, 0x17d3c2f8UL, 0xc754ada6UL, 0x32398401UL, 0x9bca97c1UL},
    {0xda8ca0cbUL, 0xc10be2e1UL, 0x45ed8236UL, 0x181055f9UL, 0x834c177aUL, 0xf933ccb9UL, 0x10a66388UL, 0x6ebc8b2fUL, 0x1c0a1f29UL, 0x39aa0c9UL, 0x5a3e6c3UL, 0x9c41a932UL, 0x5a3364cbUL, 0x76483907UL, 0x17bc417eUL, 0xcf02f7d6UL, 0xcdbc64e4UL, 0xf357f10aUL, 0xd79d2145UL, 0x4b5c1927UL, 0xc6bb0231UL, 0x85735fc8UL, 0xba9b3836UL, 0xf6790bb6UL, 0xc96334c9UL, 0x70050c95UL, 0xd669e81eUL, 0x16520da9UL, 0xa4120798UL, 0x79b29a4bUL, 0x8c5aef80UL, 0xece08dabUL, 0x3afbe8efUL, 0x6d2530b7UL, 0xd50fcc27UL, 0x279b80fbUL, 0x3e6b44d0UL, 0xca10865dUL, 0xa77d26aaUL, 0xec86772cUL, 0x23f0dc2UL, 0x5feb09ddUL, 0x760510c5UL, 0x4c5860b1UL, 0xaf613864UL, 0x13976f7UL, 0xfa684d38UL, 0xff543761UL},
    {0x8acabc71UL, 0xd790840fUL, 0x6277e21cUL, 0x635fcc93UL, 0x48638b50UL, 0xa16e8785UL, 0xcdc0e13eUL, 0x37d42079UL, 0x4b0d70b4UL, 0x91905c05UL, 0xbb03249dUL, 0xcd3eb637UL, 0x4588ee10UL, 0xb6f37d6aUL, 0xe4cf1942UL, 0x7ebf0244UL, 0xb2edd579UL, 0x80c78513UL, 0x5e665da0UL, 0x1e1e1fc2UL, 0xad83e0cbUL, 0xbcab458bUL, 0x4c0a1b8fUL, 0x1801a93bUL, 0xc06e930bUL, 0x95515f83UL, 0x45c26528UL, 0x3d3068f9UL, 0x94dfca8UL, 0xa0df1dbdUL, 0x3ae5e5dbUL, 0x3f3d900dUL, 0x577dc892UL, 0x6277b66bUL, 0x9be1d63aUL, 0x3a5127abUL, 0xb9d7dd54UL, 0xa417b594UL, 0x27ef843cUL, 0x19cf09d2UL, 0x46eb13f4UL, 0xdbd449dfUL, 0xf74e7c5bUL, 0xd410c014UL, 0xdbfa2f80UL, 0x312b4c52UL, 0x4b9238bfUL, 0x4b2f894aUL},
    {0x5732fef9UL, 0x113240a7UL, 0x75b538bfUL, 0x7813fcb8UL, 0x74f6c95eUL, 0xe582a357UL, 0xc8ed8333UL, 0x43b9738eUL, 0x56bba878UL, 0xcec556e0UL, 0x39adab41UL, 0xb8d021c5UL, 0x9f466b03UL, 0x82db3b35UL, 0x20fd7466UL, 0xf409702fUL, 0x259b3034UL, 0x3ceeb12eUL, 0x8819ff05UL, 0x56f7817UL, 0x9fd36b85UL, 0xcb687ebaUL, 0x7e8f6f4dUL, 0x46ff984bUL, 0xbf094524UL, 0x6e670fc7UL, 0xe1bfa19aUL, 0x210b28c5UL, 0x5fb900cbUL, 0x65f1203bUL, 0xcaf37f3bUL, 0x668a754fUL, 0x6488a4d1UL, 0x57e68d98UL, 0x59c54c3fUL, 0x7e11df45UL, 0xd442ed5dUL, 0xeb7b0538UL, 0xc1bfeb27UL, 0xf01ed0beUL, 0x836e4f04UL, 0x245129edUL, 0x4ea1fda5UL, 0xe09d1e4bUL, 0x30d52249UL, 0x52aefb96UL, 0xca4aef7dUL, 0xdebfd766UL},
};

static signed char f6(long a0, short a1, unsigned char a2);

static signed char f6(long a0, short a1, unsigned char a2)
{
    unsigned char i1, i2, i3, i4;
    for (i1 = 0; i1 < 4; i1++) {
        for (i2 = 0; i2 < 4; i2++) {
            t_u8[(0) & 3] = (unsigned char)((short)(0x7fffffffUL) >= (short)((unsigned char)(a0) >> ((t_s8[0 & 3]) & 7)));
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
        fz_res[j * 8 + 6] = (unsigned long)f6((long)fz_in[j][18], (short)fz_in[j][19], (unsigned char)fz_in[j][20]);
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

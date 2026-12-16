/* REGRESSION 253 (juste sous 252), reduit automatique de v3_3_05 (outils/reduire_thor3.py), copie _v2_226 du 01/12 23:16.
   Boucle : 5 appels put par tour ; le 1er recoit (u16)(lane[c] - pos[i] + un((u8)(c ^ pal[i]))).
   asm 253 : push XBC ; lda XBC,_lane ; ... ; ld BC,(XBC+WA) ; pop XBC ; sub BC,IX
   => l'abri push/pop XBC restaure XBC APRES que lane[c] a ete lu DANS BC : la valeur est ecrasee. */
#include "game.h"
unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned long u32;
#define ADD(a,b,m) (((a)+(b))%(m))
static u32 k_out;
static void put(u8 n, u16 t, u8 x, u8 y, u8 p, u8 prio)
{
    k_out = k_out * 31UL + ((u32)t << 16) + ((u32)p << 8) + (u32)(u8)(n + x + y + prio);
}
static u8 un(u8 v) { return (u8)(v + 1); }
static const u8 ordre[8] = {3,1,7,0,2,6,4,5};
static const u8 pos[8] = {10,20,30,40,50,60,70,80};
static const u16 lane[8] = {100,200,300,400,500,600,700,800};
static const s8 dx[8] = {-1,0,1,1,1,0,-1,-1};
static const s8 dy[8] = {-1,-1,-1,0,1,1,1,0};
static const u8 pal[8] = {3,9,1,7,5,2,8,4};
typedef struct { u16 w; u16 h; const u8* pi; } IMG;
static const IMG im[2] = {{3,1,pal},{5,2,pos}};
static u8 grid[10][10];
static u16 gw, gh;
static u8 g_j, cur, pe;

static u32 f0(u8 j)
{
    u8 i, c = (u8)(j * 2 + 1); u32 s = 0; s16 x = 5, y = 4;
    for (i = 0; i < 8; i++) {
        c &= 7;
        put((u8)(i + 0), (u16)(lane[c] - pos[i] + un((u8)(c ^ pal[i]))), (u8)0, (u8)0, (u8)0, (u8)0x00);
        put((u8)(i + 1), 0, (u8)0, (u8)0, (u8)0, (u8)0x10);
        put((u8)(i + 2), 0, (u8)0, (u8)0, (u8)0, (u8)0x10);
        put((u8)(i + 3), 0, (u8)0, (u8)0, (u8)0, (u8)0x10);
        put((u8)(i + 4), 0, (u8)0, (u8)0, (u8)0, (u8)0x18);
        x = (s16)(4 + (i & 3)); y = (s16)(3 + ((i + j) & 3));
    }
    return s;
}

static void fz_run(void)
{
    unsigned char j, a, b;
    for (a = 0; a < 10; a++) for (b = 0; b < 10; b++) grid[a][b] = (u8)(a * 10 + b);
    for (j = 0; j < 4; j++) {
        k_out = 7; g_j = j; cur = (u8)(j & 1); pe = (u8)(j * 3); gw = 40 + j; gh = 30 + j;
        fz_res[j * 2 + 0] = f0(j);
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 1] = k_out;
        fz_emp[j * 2 + 1] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

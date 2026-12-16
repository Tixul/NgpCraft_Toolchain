/* JUSTESSE (audit 01/12, style des projets de Thor, _v2_252_fige) : index signé : dx[] dy[] const s8, nx = x + dx[(d+j)&7]*2, grid[ny][nx] + grid[y+dy[d]][x+dx[d]] en s16
   reduire.resultat_execution => ÉCART ; valeur exacte calculée selon le C (int 16 bits) :
   exact = thc2 = 304c00d60b2c2b6c3017960b0bec3e493059f55a0b4e1a083082b5600b4e221e
   nous         = a4560f6e0b2c2b6ca421a5a30bec3e49a46304f30b4e1a08a48cc4f80b4e221e (s faux, k_out juste)
*/
#include "game.h"
unsigned long fz_res[8];
unsigned long fz_emp[8];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
static unsigned long k_out;
static void put(u8 n, u16 t, u8 x, u8 y, u8 p, u8 prio)
{
    k_out = k_out * 31UL + ((unsigned long)t << 16) + ((unsigned long)p << 8) + (unsigned long)(u8)(n + x + y + prio);
}
static u8 un(u8 v) { return (u8)(v + 1); }

static const s8 dx[8] = {-1,0,1,1,1,0,-1,-1};
static const s8 dy[8] = {-1,-1,-1,0,1,1,1,0};
static u8 grid[10][10];
static u8 g_j;
static unsigned long f0(u8 j)
{
    u8 i, d; unsigned long s = 0; s16 x = 5, y = 5;
    for (i = 0; i < 10; i++) { u8 k; for (k = 0; k < 10; k++) grid[i][k] = (u8)(i * 10 + k); }
    for (d = 0; d < 8; d++) {
        s16 nx = x + dx[(u8)(d + j) & 7] * 2, ny = y + dy[(u8)(d + j) & 7] * 2;
        s = s * 17 + grid[ny][nx] + grid[y + dy[d]][x + dx[d]];
        put(d, grid[ny][nx], (u8)nx, (u8)ny, (u8)(dx[d] + 1), (u8)(dy[d] + 1));
    }
    return s;
}

static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        k_out = 7;
        g_j = j;
        fz_res[j * 2 + 0] = f0(j);
        fz_emp[j * 2 + 0] = 0;
        fz_res[j * 2 + 1] = k_out;
        fz_emp[j * 2 + 1] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

/* Packet 278: compound shift by a VARIABLE count (`g16 <<= n`, `t16[i] >>= n` in a loop, `p->c >>= n`,
   32-bit, 8-bit, local, parameter). Before 278 the compiler refused the function ("quad op non géré: <<=").
   Expected for j=0..3 (n = j + 1):
   [0] g16 = -1000 ; g16 >>= n          [1] g32 = 0x12345678 ; g32 <<= n (unsigned long)
   [2] t16[k] = 0x4000 + k*0x111 ; loop t16[k] >>= n ; sum of t16[0..3]
   [3] g8 = 0x81 ; g8 <<= n (u8) ; + s.c = 0xF000 ; p->c >>= n ; + local t = -300 ; t <<= n ; + param x <<= n */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
static s16 g16; static unsigned long g32; static u8 g8; static s16 t16[4];
static struct { u8 a; u16 c; } s; static u8 nn;
static u16 fz_param(u16 x, u8 n) { x <<= n; return x; }
static void fz_run(void)
{
    unsigned char j, k;
    for (j = 0; j < 4; j++) {
        nn = (u8)(j + 1);
        g16 = -1000; g16 >>= nn;               fz_res[j * 4 + 0] = (unsigned long)(long)g16;   fz_emp[j * 4 + 0] = 0;
        g32 = 0x12345678UL; g32 <<= nn;        fz_res[j * 4 + 1] = g32;                         fz_emp[j * 4 + 1] = 0;
        for (k = 0; k < 4; k++) t16[k] = (s16)(0x4000 + k * 0x111);
        for (k = 0; k < 4; k++) t16[k] >>= nn;
        fz_res[j * 4 + 2] = (unsigned long)(long)(s16)(t16[0] + t16[1] + t16[2] + t16[3]); fz_emp[j * 4 + 2] = 0;
        {
            s16 t = -300; u16 *p = &s.c;
            g8 = 0x81; g8 <<= nn;
            s.c = 0xF000; *p >>= nn;
            t <<= nn;
            fz_res[j * 4 + 3] = (unsigned long)(u16)(g8 + s.c + (u16)t + fz_param(0x0123, nn));
        }
        fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

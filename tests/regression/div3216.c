#include "game.h"
unsigned long fz_res[32];
unsigned long fz_emp[32];
unsigned char fz_fait;
typedef unsigned long u32; typedef unsigned short u16; typedef unsigned char u8;
static u16 ratio, reste;
static u32 product;
static volatile u16 r[4];
static u16 quotient(u32 p, u16 d) { return (u16)(p / (u32)d); }
static u16 modulo(u32 p, u16 d) { return (u16)(p % d); }
static void fz_run(void)
{
    u8 j, k;
    u16 b;
    for (j = 0; j < 4; j++) {
        product = 0x00123456ul + ((u32)j << 12);
        r[2] = (u16)(37 + j * 1000);
        b = (u16)(37 + j * 50);
        ratio = 0;
        if (r[2]) ratio = (u16)(product / (u32)r[2]);
        reste = (u16)(product % r[2]);
        fz_res[j * 8 + 0] = ratio | ((u32)reste << 16);
        fz_res[j * 8 + 1] = quotient(0x0003FFFFul - j, (u16)(7 + j));
        fz_res[j * 8 + 2] = modulo(0x00ABCDEFul + j, (u16)(0x1234 + j));
        fz_res[j * 8 + 3] = (u16)(product / b);
        fz_res[j * 8 + 4] = (u16)(product % b);
        for (k = 5; k < 8; k++) fz_res[j * 8 + k] = 0;
        for (k = 0; k < 8; k++) fz_emp[j * 8 + k] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

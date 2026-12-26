#include "game.h"
unsigned long fz_res[60];
unsigned long fz_emp[60];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16;
static u16 vu;
static u16 vp(volatile u16 *b, u8 n, u16 c1) { __asm("nop"); vu += n; return (u16)((u16)(unsigned long)b + c1 + n); }
static u16 v1(volatile u16 *b) { __asm("nop"); return (u16)(unsigned long)b; }
static u16 f1(u8 i) { volatile u16 *p1 = (volatile u16 *)0x8280; volatile u16 *sp = (volatile u16 *)0x8200; __asm("nop"); return vp(sp, 6, p1[i]); }
static u16 f2(u8 i) { volatile u16 *sp = (volatile u16 *)0x8200; __asm("nop"); return vp(sp, 6, i); }
static u16 f3(void) { volatile u16 *sp = (volatile u16 *)0x8200; __asm("nop"); return v1(sp); }
static u16 f4(u8 i) { volatile u16 *p1 = (volatile u16 *)0x8280; volatile u16 *sp = (volatile u16 *)0x8200; __asm("nop"); sp[i] = i; return vp(sp, 6, p1[i]); }
static u16 f5(u8 i) { volatile u16 *sp = (volatile u16 *)0x8200; __asm("nop"); return vp(sp, 6, sp[i]); }
void ngc_game_init(void)
{
    u8 j;
    fz_fait = 0; vu = 0;
    for (j = 0; j < 12; j++) { ((volatile u16 *)0x8280)[j] = (u16)((u16)j * 277 + 5); ((volatile u16 *)0x8200)[j] = (u16)((u16)j * 331 + 9); }
    for (j = 0; j < 12; j++) {
        fz_res[j * 5 + 0] = f1(j);
        fz_res[j * 5 + 1] = f2(j);
        fz_res[j * 5 + 2] = f3();
        fz_res[j * 5 + 3] = f4(j);
        fz_res[j * 5 + 4] = f5(j);
        fz_emp[j * 5 + 0] = vu; fz_emp[j * 5 + 1] = vu; fz_emp[j * 5 + 2] = vu; fz_emp[j * 5 + 3] = vu; fz_emp[j * 5 + 4] = vu;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}

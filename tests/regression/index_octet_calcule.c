#include "game.h"
unsigned long fz_res[96];
unsigned long fz_emp[96];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16;
static const u8 tb[12] = { 3, 14, 15, 92, 65, 35, 89, 79, 32, 38, 46, 26 };
static const u16 tw[12] = { 1003, 1014, 1015, 1092, 1065, 1035, 1089, 1079, 1032, 1038, 1046, 1026 };
static const u8 * const tab[12] = { tb, tb + 1, tb + 2, tb + 3, tb + 4, tb + 5, tb + 6, tb + 7, tb + 8, tb + 9, tb + 10, tb + 11 };
static u8 g, sortie;
static const u8 *f0(u8 k) { __asm("nop"); return tab[(u8)((k << 1) | (g & 1u))]; }
static u16 f1(u8 k) { __asm("nop"); return tw[(u8)((k << 1) | (g & 1u))]; }
static u8 f2(u8 k) { __asm("nop"); return tb[(u8)((k << 1) | (g & 1u))]; }
static const u8 *f3(void) { __asm("nop"); return tab[(u8)((sortie << 1) | (g & 1u))]; }
static u8 f4(u8 k) { __asm("nop"); return tb[(u8)((k << 1) ^ (g & 1u))]; }
static u8 f5(u8 k) { __asm("nop"); return tb[(u8)(k << (g & 1u))]; }
static u16 f6(u8 k) { __asm("nop"); return tw[(u8)((k & 7) - (g & 1u) + 1)]; }
static u16 f7(u8 k) { __asm("nop"); return tw[(u8)((k << 1) | (g >> 1 & 1u))]; }
void ngc_game_init(void)
{
    u8 j;
    fz_fait = 0;
    for (j = 0; j < 12; j++) {
        g = (u8)(j + 4); sortie = (u8)(j % 6);
        fz_res[j * 8 + 0] = *f0((u8)(j % 6));
        fz_res[j * 8 + 1] = f1((u8)(j % 6));
        fz_res[j * 8 + 2] = f2((u8)(j % 6));
        fz_res[j * 8 + 3] = *f3();
        fz_res[j * 8 + 4] = f4((u8)(j % 6));
        fz_res[j * 8 + 5] = f5((u8)(j % 6));
        fz_res[j * 8 + 6] = f6((u8)(j % 6));
        fz_res[j * 8 + 7] = f7((u8)(j % 6));
        fz_emp[j * 8 + 5] = 0; fz_emp[j * 8 + 6] = 0; fz_emp[j * 8 + 7] = 0;
        fz_emp[j * 8 + 0] = 0; fz_emp[j * 8 + 1] = 0; fz_emp[j * 8 + 2] = 0; fz_emp[j * 8 + 3] = 0; fz_emp[j * 8 + 4] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}

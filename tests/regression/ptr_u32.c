/* Pointer converted to a 32-bit integer and stored: the upper 16 bits (cartridge bank) must be kept. */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
static const u8 rom_tab[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
static const u8 *cp;
static u8 ram_buf[8];
static u8 *pp;
static u32 pu_R[4];
static void pu_f1(void) { pu_R[0] = (u32)cp; }
static void pu_f2(void) { pu_R[1] = (u32)(cp + 1); }
static void pu_f3(const u8 *p) { pu_R[2] = (u32)p; }
static void pu_f4(void) { pu_R[3] = (u32)pp; }
static void fz_run(void)
{
    static u8 j;
    for (j = 0; j < 4; j++) {
        cp = rom_tab + j;
        pp = ram_buf + j;
        pu_f1(); pu_f2(); pu_f3(cp); pu_f4();
        fz_res[j * 4 + 0] = (pu_R[0] >> 16) | ((pu_R[0] - (u32)rom_tab) << 8); fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = (pu_R[1] >> 16) | ((pu_R[1] - (u32)rom_tab) << 8); fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = (pu_R[2] >> 16) | ((pu_R[2] - (u32)rom_tab) << 8); fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = (pu_R[3] >> 16) | ((pu_R[3] - (u32)ram_buf) << 8); fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

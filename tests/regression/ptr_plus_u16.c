/* Byte pointer advanced by an unsigned 16-bit value (q += w, q += w + v) inside a loop: base kept, index unsigned. */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned short u16; typedef unsigned char u8;
static u8 buf[4];
static u8 *gp;
static u16 w, v;
static void fz_run(void)
{
    unsigned char j;
    gp = buf; v = 1;
    for (j = 0; j < 4; j++) {
        unsigned long d; u8 *q;
        w = (u16)(0x7FFEu + j);
        q = gp; q += w;
        d = (unsigned long)q - (unsigned long)gp;
        fz_res[j * 4 + 0] = (u16)d;              fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = (d >> 16) & 0xFFu;  fz_emp[j * 4 + 1] = 0;
        q = gp; q += w + v;
        d = (unsigned long)q - (unsigned long)gp;
        fz_res[j * 4 + 2] = (u16)d;              fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = (d >> 16) & 0xFFu;  fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

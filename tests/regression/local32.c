/* JUSTESSE (F34) : variable locale long/u32 initialisee depuis une variable s8/s16/u16 => chez nous (237..275)
   `ld XHL,(_v16)` : lecture 32 bits a l'adresse d'une variable de 1/2 octets (voisins = octets hauts), sans
   extension. thc : `ld WA,(_v16) ; exts XWA`. Les voisins sont remplis de 0x5A pour rendre l'ecart visible.
   Attendu pour j=0..3 (v16 = -5 - j, w16 = 0xFFF0 + j, v8 = -1 - j) :
   [0] t = v16 ; t + 1  => -4 - j (0xFFFFFFFC - j)     [1] u32 t = w16 ; t += 5 => 0xFFF5 + j
   [2] t = v8 ; t + 1   => -j                           [3] t = v16 ; t * 3 => 3 * (-5 - j) */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef signed char s8; typedef short s16; typedef unsigned short u16;
static s16 v16; static s16 pad1;
static u16 w16; static u16 pad2;
static s8 v8; static s8 pad3; static s16 pad4;
static void fz_run(void)
{
    unsigned char j;
    pad1 = 0x5A5A; pad2 = 0x5A5A; pad3 = 0x5A; pad4 = 0x5A5A;
    for (j = 0; j < 4; j++) {
        v16 = (s16)(-5 - (s16)j); w16 = (u16)(0xFFF0u + j); v8 = (s8)(-1 - (s16)j);
        { long t = v16; fz_res[j * 4 + 0] = (unsigned long)(t + 1); }             fz_emp[j * 4 + 0] = 0;
        { unsigned long t = w16; t += 5; fz_res[j * 4 + 1] = t; }                 fz_emp[j * 4 + 1] = 0;
        { long t = v8; fz_res[j * 4 + 2] = (unsigned long)(t + 1); }              fz_emp[j * 4 + 2] = 0;
        { long t = v16; fz_res[j * 4 + 3] = (unsigned long)(t * 3); }             fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

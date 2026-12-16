/* REFUS (253b, 01/12) : multiplication d'un u8 par la constante 1 => isel.SelectError
   « opérande None (RA incomplète): ld A,None ». u16*1 et u32*1 passent. 3 programmes sur 30 de la vague
   gen_octets graine 1 (oct_1_04/19/23) tombent sur ce seul motif (`sb * 1`, `1 * b`). */
#include "game.h"
unsigned long fz_res[2]; unsigned long fz_emp[2]; unsigned char fz_fait;
static unsigned char b, r;
static void fz_run(void) { b = 7; r = b * 1; fz_res[0] = r; fz_emp[0] = 0; fz_fait = 0x5A; }
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

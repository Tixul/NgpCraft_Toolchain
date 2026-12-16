/* Packet 278 b: the F34 lever (32-bit integer destination given as its X form) also caught a POINTER copy from a
   ternary join (beatmaker `u8 *steps = (track == 0) ? steps_tone[bank] : steps_noise[bank];`): `exts XDE` instead
   of `ld XDE,XBC`, the pointer was not copied. Integers only now. Expected: same as the vendor compiler. */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8;
static u8 track, bank, edit_step;
static void fz_run(void)
{
    u8 j, k;
    u8 steps_tone[4][16], steps_noise[4][16];
    for (k = 0; k < 16; k++) {
        steps_tone[0][k] = steps_tone[1][k] = steps_tone[2][k] = steps_tone[3][k] = (u8)(k & 1);
        steps_noise[0][k] = steps_noise[1][k] = steps_noise[2][k] = steps_noise[3][k] = (u8)((k >> 1) & 1);
    }
    for (j = 0; j < 4; j++) {
        track = (u8)(j & 1); bank = j; edit_step = (u8)(j * 3);
        {
            u8 *steps = (track == 0) ? steps_tone[bank] : steps_noise[bank];
            u8 *acc = (track == 0) ? steps_noise[bank] : steps_tone[bank];
            steps[edit_step] ^= 1;
            if (!steps[edit_step]) acc[edit_step] = 7;
        }
        fz_res[j * 4 + 0] = steps_tone[bank][edit_step];  fz_emp[j * 4 + 0] = 0;
        fz_res[j * 4 + 1] = steps_noise[bank][edit_step]; fz_emp[j * 4 + 1] = 0;
        fz_res[j * 4 + 2] = steps_tone[bank][(u8)(edit_step + 1)]; fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = steps_noise[bank][(u8)(edit_step + 1)]; fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

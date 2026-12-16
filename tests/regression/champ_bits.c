#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned short u16;
typedef unsigned char u8; typedef short s16; typedef long s32; typedef unsigned long u32;
typedef struct { u8 a; s16 b; u32 c; } ST; static ST g1; static u8 g8; static s16 g16; static s32 g32; static u32 w32;
typedef struct { u8 x : 3; u8 y : 5; } BF; static BF gbf;
static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 4; j++) {
        gbf.x = 0; gbf.y = (u8)(17 + j); gbf.x = (u8)(5 + j); g8 = gbf.x + gbf.y; fz_res[j * 4 + 0] = (unsigned long)((u32)g8 * 256 + gbf.y); fz_emp[j * 4 + 0] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

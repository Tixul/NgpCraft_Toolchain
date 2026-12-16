/* Packet 279: bit-fields laid out and accessed like thc1/thc2 (before 279 our frontend gave each bit-field a
   whole byte or word). Signed fields, 16-bit containers right after a byte (not aligned), the BIOS date
   struct (`LeapYear:4; Weekday:4`), sizeof, array of structs, access through a pointer, compound ops. */
#include "game.h"
unsigned long fz_res[16];
unsigned long fz_emp[16];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16;
typedef struct { s8 a : 3; s8 b : 3; s8 c : 2; s16 d : 5; s16 e : 7; } SB;
typedef struct { u8 yr; u8 LeapYear : 4; u8 Weekday : 4; u8 hr; } RTC;
typedef struct { u8 a; u16 p : 4; u16 q : 12; u8 z; } S2;
static SB sb; static RTC rtc[2]; static S2 s2; static u8 pad;
static void fz_run(void)
{
    unsigned char j;
    pad = 0x5A;
    for (j = 0; j < 4; j++) {
        SB *p = &sb;
        RTC *r = &rtc[j & 1];
        sb.a = (s8)(j - 2); sb.b = (s8)(3 - j * 2); sb.c = (s8)j; p->d = (s16)(j * 5 - 9); p->e = (s16)(60 - j * 40);
        fz_res[j * 4 + 0] = (unsigned long)(u16)(sb.a + sb.b * 8 + sb.c * 64 + p->d * 512)
                            + ((unsigned long)(u16)p->e << 16);
        fz_emp[j * 4 + 0] = 0;
        r->yr = 0x55; r->LeapYear = (u8)(j + 9); r->Weekday = (u8)(j * 5); r->hr = 0xAA;
        r->Weekday += 3; r->LeapYear++;
        fz_res[j * 4 + 1] = (unsigned long)r->LeapYear + ((unsigned long)r->Weekday << 8)
                            + ((unsigned long)((u8 *)r)[1] << 16) + ((unsigned long)r->hr << 24);
        fz_emp[j * 4 + 1] = 0;
        s2.a = 0x11; s2.p = (u16)(j + 13); s2.q = (u16)(0x123 * (j + 1)); s2.z = 0x77;
        s2.q |= 0x800; s2.p -= 1;
        fz_res[j * 4 + 2] = (unsigned long)s2.p + ((unsigned long)s2.q << 4) + ((unsigned long)s2.z << 16)
                            + ((unsigned long)((u8 *)&s2)[1] << 24);
        fz_emp[j * 4 + 2] = 0;
        fz_res[j * 4 + 3] = (unsigned long)(sizeof(SB) + sizeof(RTC) * 16 + sizeof(S2) * 256) + pad;
        fz_emp[j * 4 + 3] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

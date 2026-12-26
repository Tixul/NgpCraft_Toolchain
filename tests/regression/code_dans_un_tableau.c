unsigned long fz_res[56];
unsigned long fz_emp[56];
unsigned char fz_fait;
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
/* code machine range dans une table : +0 ret ; +3 ld HL,0x002A ; ret ; +7 ld HL,(XSP+4) ; ret ; +11 ld HL,0x0305 ; ret */
static const u8 code[] = { 0x0E, 0x0E, 0x0E, 0x33, 0x2A, 0x00, 0x0E, 0x9F, 0x04, 0x23, 0x0E, 0x33, 0x05, 0x03, 0x0E };
static u8 h; typedef u16 (*F0)(void); typedef u16 (*F1)(u16);
#define PEINDRE() ((void (*)(void))(&code[3]))()
static u32 f0(u8 j) { h = j; return ((u16 (*)(void))(&code[3]))() + (u32)h; }
static u32 f1(u8 j) { return ((u16 (*)(u16))(&code[7]))((u16)(j * 300u)); }
static u32 f2(u8 j) { u16 a = ((F0)(code + 11))(); return a * 3ul + ((F1)(code + 7))(j); }
static u32 f3(u8 j) { u8 i; u32 r = 0; for (i = 0; i <= j; i++) r = r * 3 + ((F1)(code + 7))(i) + ((F0)(code + 3))(); return r; }
static void peindre(u8 j) { h = (u8)(j + 1); PEINDRE(); }
static u32 f4(u8 j) { peindre(j); return h; }
static u32 f5(u8 j) { h = j; ((void (*)(void))code)(); return (u32)h + ((F0)(code + (j & 1 ? 3 : 11)))(); }
static u32 f6(u8 j) { u16 k[4]; k[j & 3] = (u16)(j * 7); h = 9; k[(j + 1) & 3] = ((F1)(code + 7))(k[j & 3]); return k[(j + 1) & 3] + (u32)h; }
/*BANC*/
void ngc_game_init(void)
{
    unsigned int j;
    fz_fait = 0;
    for (j = 0; j < 8; j++) {
        fz_res[j * 7 + 0] = f0((u8)j);
        fz_emp[j * 7 + 0] = 0;
        fz_res[j * 7 + 1] = f1((u8)j);
        fz_emp[j * 7 + 1] = 0;
        fz_res[j * 7 + 2] = f2((u8)j);
        fz_emp[j * 7 + 2] = 0;
        fz_res[j * 7 + 3] = f3((u8)j);
        fz_emp[j * 7 + 3] = 0;
        fz_res[j * 7 + 4] = f4((u8)j);
        fz_emp[j * 7 + 4] = 0;
        fz_res[j * 7 + 5] = f5((u8)j);
        fz_emp[j * 7 + 5] = 0;
        fz_res[j * 7 + 6] = f6((u8)j);
        fz_emp[j * 7 + 6] = 0;
    }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}

typedef unsigned char u8; typedef unsigned short u16; typedef unsigned long u32;
unsigned long fz_res[36];
unsigned long fz_emp[36];
unsigned char fz_fait;
static u16 gm[3][4]; static u16 (*gpl)[4];
#define FX (*(u8 (*)[4])0x5F00)
#define FW (*(u16 (*)[4])0x5F10)
static u32 lis(u8 *p) { return p[0] * 7ul + p[3]; }
static u32 f0(u8 k) { return lis((u8 *)&FX) + FX[k]; }
static u32 f1(u8 k) { u16 (*pl)[4] = gm + 1; return lis((u8 *)&*pl) + (*pl)[k]; }
static u32 f2(u8 k) { return lis((u8 *)&*gpl) + **gpl; }
static u32 f3(u8 k) { FW[k] = k * 300; return FW[k] + *(FW + 1) + sizeof(FW); }
static u32 f4(u8 k) { return (u32)(&*(gm + 1) == gpl) + *(*(gm + 1) + k); }
static u32 f5(u8 k) { u8 *p = FX; return p[k] + *FX + *(FX + k); }
static void fz_run(void)
{
    unsigned char j, k;
    gpl = gm + 1;
    for (k = 0; k < 4; k++) { FX[k] = (u8)(k * 31 + 9); FW[k] = k * 511; for (j = 0; j < 3; j++) gm[j][k] = j * 1000 + k * 77; }
    for (j = 0; j < 6; j++) {
        fz_res[j * 6 + 0] = f0((u8)(j & 3));
        fz_res[j * 6 + 1] = f1((u8)(j & 3));
        fz_res[j * 6 + 2] = f2((u8)(j & 3));
        fz_res[j * 6 + 3] = f3((u8)(j & 3));
        fz_res[j * 6 + 4] = f4((u8)(j & 3));
        fz_res[j * 6 + 5] = f5((u8)(j & 3));
    }
    fz_fait = 0x5A;
}
void ngc_game_init(void)
{
    fz_fait = 0;
    fz_run();
}
void ngc_game_tick(void)
{
}

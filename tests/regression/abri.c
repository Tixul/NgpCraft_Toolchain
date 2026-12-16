#include "game.h"
unsigned long fz_res[24];
unsigned long fz_emp[24];
unsigned char fz_fait;
typedef unsigned char u8;
typedef unsigned short u16;
typedef u16 (*Kernel)(void);
#define R16(a) (*(volatile u16 *)(a))
#define DATA ((volatile u16 *)0x5600)
#define HEADER ((volatile u16 *)0x5400)
#define ROW(n) ((volatile u16 *)(0x5420 + (u16)(n) * 32))
static u16 k0(void) { return 0; }
static u16 k1(void) { return 512; }
static u16 k2(void) { return 2464; }
static u16 k3(void) { return 32; }
static Kernel rom_fn[4];
static u16 sizes[4];
#define R8(a) (*(volatile u8 *)(a))
static u16 measure(Kernel fn, volatile u16 *result)
{
    *result = fn();
    return (u16)(*result / 8 + 40 + HEADER[2]);
}
static void pass(void)
{
    u16 n,i,which,cycles,result,expected;
    volatile u16 *row;
    Kernel fn;
    for(n=0;n<4;++n) {
        row=ROW(n);
        for(which=0;which<2;++which) {
            R16(0x55FE)=0xA55A; R16(0x5680)=0x5AA5;
            for(i=0;i<64;++i) DATA[i]=i;
            /* Reverse order on alternate passes; same code and call envelope. */
            i=(u16)(which^(HEADER[2]&1));
            fn=i ? (Kernel)(0x5800+n*256) : rom_fn[n];
            cycles=measure(fn,&result);
            row[1+i]=cycles; row[3+i]=result;
            if(cycles<row[5+i*2]) row[5+i*2]=cycles;
            if(cycles>row[6+i*2]) row[6+i*2]=cycles;
            expected=0;
            if(n==1) expected=512;
            if(n==2) expected=2464;
            if(n==3) expected=32;
            if(result!=expected) HEADER[3] |= 4;
            if(R16(0x55FE)!=0xA55A || R16(0x5680)!=0x5AA5) HEADER[3] |= 16;
            for(i=0;i<64;++i) {
                expected=i; if(n==2) expected=(u16)(i+7);
                if(DATA[i]!=expected) HEADER[3] |= 8;
            }
        }
        /* Verify that data updates did not overwrite the relocated code. */
        for(i=0;i<sizes[n];++i) {
            if(R8(0x5800+n*256+i)!=((const u8 __far *)rom_fn[n])[i]) HEADER[3] |= 32;
        }
    }
    ++HEADER[2];
}
static void fz_run(void)
{
    u16 n, k, j;
    for (k = 0; k < 128; ++k) R16(0x5400 + k * 2) = 0;
    for (n = 0; n < 4; ++n) sizes[n] = 0;
    /* copie RAM des noyaux (0x5800 + n*256) : `ld HL,v ; ret` (cc900 rend un u16 dans HL) */
    for (n = 0; n < 4; ++n) {
        k = n == 1 ? 512 : n == 2 ? 2464 : n == 3 ? 32 : 0;
        R8(0x5800 + n * 256) = 0x33; R8(0x5801 + n * 256) = (u8)k;
        R8(0x5802 + n * 256) = (u8)(k >> 8); R8(0x5803 + n * 256) = 0x0E;
    }
    rom_fn[0] = k0; rom_fn[1] = k1; rom_fn[2] = k2; rom_fn[3] = k3;
    for (n = 0; n < 4; ++n) { ROW(n)[5] = 65535; ROW(n)[7] = 65535; }
    pass(); pass(); pass();
    for (j = 0; j < 4; ++j) {
        fz_res[j * 6 + 0] = ROW(j)[1] | ((unsigned long)ROW(j)[2] << 16);
        fz_res[j * 6 + 1] = ROW(j)[3] | ((unsigned long)ROW(j)[4] << 16);
        fz_res[j * 6 + 2] = ROW(j)[5] | ((unsigned long)ROW(j)[6] << 16);
        fz_res[j * 6 + 3] = ROW(j)[7] | ((unsigned long)ROW(j)[8] << 16);
        fz_res[j * 6 + 4] = HEADER[2];
        fz_res[j * 6 + 5] = HEADER[3];
    }
    for (n = 0; n < 24; ++n) fz_emp[n] = 0;
    fz_fait = 0x5A;
}
void ngc_game_init(void) { fz_fait = 0; fz_run(); }
void ngc_game_tick(void) { }

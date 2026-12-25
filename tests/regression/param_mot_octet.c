#include "game.h"
unsigned long fz_res[108];
unsigned long fz_emp[108];
unsigned char fz_fait;
unsigned char g8[8];
unsigned short g16[8];
short gs;
static unsigned short aide(unsigned char a, unsigned short b) { gs = (short)(gs + a); return (unsigned short)(b ^ (a << 3)); }
static unsigned long f0(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned short u = (a + 3); unsigned short v = b; signed char w = 5; unsigned char i;
    for (i = 0; i < 2; i++) {
        switch (s) {
        }
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f1(unsigned char s, unsigned char a, signed char b)
{
    unsigned char u = (a + 3); short v = b; signed char w = 5; unsigned char i;
    for (i = 0; i < 1; i++) {
        switch ((unsigned char)(s + i)) {
        }
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f2(unsigned short s, unsigned char a, short b)
{
    unsigned short u = (a + 3); unsigned short v = b; unsigned char w = 5; unsigned char i;
    for (i = 0; i < 1; i++) {
        switch (s) {
        case 11: b = (u - (unsigned short)gs); b = (w & w);
        }
        v = aide((unsigned char)(a), u);
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f3(unsigned short s, unsigned char a, unsigned char b)
{
    unsigned short u = (a + 3); unsigned short v = b; unsigned char w = 5; unsigned char i;
    for (i = 0; i < 3; i++) {
        switch (s) {
        }
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f4(unsigned short s, unsigned char a, unsigned short b)
{
    unsigned short u = (a + 3); short v = b; signed char w = 5; unsigned char i;
    for (i = 0; i < 2; i++) {
        switch ((unsigned char)(s + i)) {
        }
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long f5(unsigned short s, unsigned char a, signed char b)
{
    unsigned char u = (a + 3); unsigned short v = b; short w = 5; unsigned char i;
    for (i = 0; i < 1; i++) {
        switch ((unsigned char)(s + i)) {
        }
    }
    return ((unsigned long)(unsigned short)u << 16) ^ ((unsigned long)(unsigned short)v << 4) ^ (unsigned short)w ^ (unsigned long)(unsigned short)b;
}
static unsigned long fz_empreinte(void)
{
    unsigned long h = (unsigned short)gs; unsigned char i;
    return h;
}
static void fz_run(void)
{
    unsigned char j;
    for (j = 0; j < 8; j++) { g8[j] = (unsigned char)(j * 37); g16[j] = (unsigned short)(j * 1111); }
    gs = 0;
    for (j = 0; j < 18; j++) {
        fz_res[j * 6 + 2] = f2(j, (unsigned char)(j * 29), (short)(j * 9927));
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
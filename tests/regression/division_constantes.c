#include "game.h"
unsigned long fz_res[224];
unsigned long fz_emp[224];

unsigned char fz_fait;
static signed char gs[56];
static short gw[56];
static unsigned char gb[56];
static unsigned long gl[56];
static void f0(void)
{
    gs[0] = (signed char)((1 - 255) / (3 - 7));
    gw[0] = (short)((1 - 255) / (3 - 7));
    gb[0] = (unsigned char)((1 - 255) / (3 - 7));
    gl[0] = (unsigned long)((1 - 255) / (3 - 7));
}
static void f1(void)
{
    gs[1] = (signed char)((1 - 255) % 64);
    gw[1] = (short)((1 - 255) % 64);
    gb[1] = (unsigned char)((1 - 255) % 64);
    gl[1] = (unsigned long)((1 - 255) % 64);
}
static void f2(void)
{
    gs[2] = (signed char)((1 - 255) % 9UL);
    gw[2] = (short)((1 - 255) % 9UL);
    gb[2] = (unsigned char)((1 - 255) % 9UL);
    gl[2] = (unsigned long)((1 - 255) % 9UL);
}
static void f3(void)
{
    gs[3] = (signed char)((unsigned char)(1 - 255) / (signed char)(-3));
    gw[3] = (short)((unsigned char)(1 - 255) / (signed char)(-3));
    gb[3] = (unsigned char)((unsigned char)(1 - 255) / (signed char)(-3));
    gl[3] = (unsigned long)((unsigned char)(1 - 255) / (signed char)(-3));
}
static void f4(void)
{
    gs[4] = (signed char)((unsigned char)(1 - 255) % (unsigned short)7);
    gw[4] = (short)((unsigned char)(1 - 255) % (unsigned short)7);
    gb[4] = (unsigned char)((unsigned char)(1 - 255) % (unsigned short)7);
    gl[4] = (unsigned long)((unsigned char)(1 - 255) % (unsigned short)7);
}
static void f5(void)
{
    gs[5] = (signed char)((100 + 200) / (3 - 7));
    gw[5] = (short)((100 + 200) / (3 - 7));
    gb[5] = (unsigned char)((100 + 200) / (3 - 7));
    gl[5] = (unsigned long)((100 + 200) / (3 - 7));
}
static void f6(void)
{
    gs[6] = (signed char)((100 + 200) % 64);
    gw[6] = (short)((100 + 200) % 64);
    gb[6] = (unsigned char)((100 + 200) % 64);
    gl[6] = (unsigned long)((100 + 200) % 64);
}
static void f7(void)
{
    gs[7] = (signed char)((100 + 200) % 9UL);
    gw[7] = (short)((100 + 200) % 9UL);
    gb[7] = (unsigned char)((100 + 200) % 9UL);
    gl[7] = (unsigned long)((100 + 200) % 9UL);
}
static void f8(void)
{
    gs[8] = (signed char)((0 - 200) / (signed char)(-3));
    gw[8] = (short)((0 - 200) / (signed char)(-3));
    gb[8] = (unsigned char)((0 - 200) / (signed char)(-3));
    gl[8] = (unsigned long)((0 - 200) / (signed char)(-3));
}
static void f9(void)
{
    gs[9] = (signed char)((0 - 200) % (unsigned short)7);
    gw[9] = (short)((0 - 200) % (unsigned short)7);
    gb[9] = (unsigned char)((0 - 200) % (unsigned short)7);
    gl[9] = (unsigned long)((0 - 200) % (unsigned short)7);
}
static void f10(void)
{
    gs[10] = (signed char)((100 * 3) / (3 - 7));
    gw[10] = (short)((100 * 3) / (3 - 7));
    gb[10] = (unsigned char)((100 * 3) / (3 - 7));
    gl[10] = (unsigned long)((100 * 3) / (3 - 7));
}
static void f11(void)
{
    gs[11] = (signed char)((100 * 3) % 64);
    gw[11] = (short)((100 * 3) % 64);
    gb[11] = (unsigned char)((100 * 3) % 64);
    gl[11] = (unsigned long)((100 * 3) % 64);
}
static void f12(void)
{
    gs[12] = (signed char)((100 * 3) % 9UL);
    gw[12] = (short)((100 * 3) % 9UL);
    gb[12] = (unsigned char)((100 * 3) % 9UL);
    gl[12] = (unsigned long)((100 * 3) % 9UL);
}
static void f13(void)
{
    gs[13] = (signed char)((3 - 7) / (signed char)(-3));
    gw[13] = (short)((3 - 7) / (signed char)(-3));
    gb[13] = (unsigned char)((3 - 7) / (signed char)(-3));
    gl[13] = (unsigned long)((3 - 7) / (signed char)(-3));
}
static void f14(void)
{
    gs[14] = (signed char)((3 - 7) % (unsigned short)7);
    gw[14] = (short)((3 - 7) % (unsigned short)7);
    gb[14] = (unsigned char)((3 - 7) % (unsigned short)7);
    gl[14] = (unsigned long)((3 - 7) % (unsigned short)7);
}
static void f15(void)
{
    gs[15] = (signed char)((signed char)(100 + 100) / (3 - 7));
    gw[15] = (short)((signed char)(100 + 100) / (3 - 7));
    gb[15] = (unsigned char)((signed char)(100 + 100) / (3 - 7));
    gl[15] = (unsigned long)((signed char)(100 + 100) / (3 - 7));
}
static void f16(void)
{
    gs[16] = (signed char)((signed char)(100 + 100) % 64);
    gw[16] = (short)((signed char)(100 + 100) % 64);
    gb[16] = (unsigned char)((signed char)(100 + 100) % 64);
    gl[16] = (unsigned long)((signed char)(100 + 100) % 64);
}
static void f17(void)
{
    gs[17] = (signed char)((signed char)(100 + 100) % 9UL);
    gw[17] = (short)((signed char)(100 + 100) % 9UL);
    gb[17] = (unsigned char)((signed char)(100 + 100) % 9UL);
    gl[17] = (unsigned long)((signed char)(100 + 100) % 9UL);
}
static void f18(void)
{
    gs[18] = (signed char)((200 - 7) / (signed char)(-3));
    gw[18] = (short)((200 - 7) / (signed char)(-3));
    gb[18] = (unsigned char)((200 - 7) / (signed char)(-3));
    gl[18] = (unsigned long)((200 - 7) / (signed char)(-3));
}
static void f19(void)
{
    gs[19] = (signed char)((200 - 7) % (unsigned short)7);
    gw[19] = (short)((200 - 7) % (unsigned short)7);
    gb[19] = (unsigned char)((200 - 7) % (unsigned short)7);
    gl[19] = (unsigned long)((200 - 7) % (unsigned short)7);
}
static void f20(void)
{
    gs[20] = (signed char)((short)(100 + 200) / (3 - 7));
    gw[20] = (short)((short)(100 + 200) / (3 - 7));
    gb[20] = (unsigned char)((short)(100 + 200) / (3 - 7));
    gl[20] = (unsigned long)((short)(100 + 200) / (3 - 7));
}
static void f21(void)
{
    gs[21] = (signed char)((short)(100 + 200) % 64);
    gw[21] = (short)((short)(100 + 200) % 64);
    gb[21] = (unsigned char)((short)(100 + 200) % 64);
    gl[21] = (unsigned long)((short)(100 + 200) % 64);
}
static void f22(void)
{
    gs[22] = (signed char)((short)(100 + 200) % 9UL);
    gw[22] = (short)((short)(100 + 200) % 9UL);
    gb[22] = (unsigned char)((short)(100 + 200) % 9UL);
    gl[22] = (unsigned long)((short)(100 + 200) % 9UL);
}
static void f23(void)
{
    gs[23] = (signed char)(-(254) / (signed char)(-3));
    gw[23] = (short)(-(254) / (signed char)(-3));
    gb[23] = (unsigned char)(-(254) / (signed char)(-3));
    gl[23] = (unsigned long)(-(254) / (signed char)(-3));
}
static void f24(void)
{
    gs[24] = (signed char)(-(254) % (unsigned short)7);
    gw[24] = (short)(-(254) % (unsigned short)7);
    gb[24] = (unsigned char)(-(254) % (unsigned short)7);
    gl[24] = (unsigned long)(-(254) % (unsigned short)7);
}
static void f25(void)
{
    gs[25] = (signed char)(-7 / (3 - 7));
    gw[25] = (short)(-7 / (3 - 7));
    gb[25] = (unsigned char)(-7 / (3 - 7));
    gl[25] = (unsigned long)(-7 / (3 - 7));
}
static void f26(void)
{
    gs[26] = (signed char)(-7 % 64);
    gw[26] = (short)(-7 % 64);
    gb[26] = (unsigned char)(-7 % 64);
    gl[26] = (unsigned long)(-7 % 64);
}
static void f27(void)
{
    gs[27] = (signed char)(-7 % 9UL);
    gw[27] = (short)(-7 % 9UL);
    gb[27] = (unsigned char)(-7 % 9UL);
    gl[27] = (unsigned long)(-7 % 9UL);
}
static void f28(void)
{
    gs[28] = (signed char)(-200 / (signed char)(-3));
    gw[28] = (short)(-200 / (signed char)(-3));
    gb[28] = (unsigned char)(-200 / (signed char)(-3));
    gl[28] = (unsigned long)(-200 / (signed char)(-3));
}
static void f29(void)
{
    gs[29] = (signed char)(-200 % (unsigned short)7);
    gw[29] = (short)(-200 % (unsigned short)7);
    gb[29] = (unsigned char)(-200 % (unsigned short)7);
    gl[29] = (unsigned long)(-200 % (unsigned short)7);
}
static void f30(void)
{
    gs[30] = (signed char)((unsigned short)(7 - 100) / (3 - 7));
    gw[30] = (short)((unsigned short)(7 - 100) / (3 - 7));
    gb[30] = (unsigned char)((unsigned short)(7 - 100) / (3 - 7));
    gl[30] = (unsigned long)((unsigned short)(7 - 100) / (3 - 7));
}
static void f31(void)
{
    gs[31] = (signed char)((unsigned short)(7 - 100) % 64);
    gw[31] = (short)((unsigned short)(7 - 100) % 64);
    gb[31] = (unsigned char)((unsigned short)(7 - 100) % 64);
    gl[31] = (unsigned long)((unsigned short)(7 - 100) % 64);
}
static void f32(void)
{
    gs[32] = (signed char)((unsigned short)(7 - 100) % 9UL);
    gw[32] = (short)((unsigned short)(7 - 100) % 9UL);
    gb[32] = (unsigned char)((unsigned short)(7 - 100) % 9UL);
    gl[32] = (unsigned long)((unsigned short)(7 - 100) % 9UL);
}
static void f33(void)
{
    gs[33] = (signed char)((signed char)(-7) / (signed char)(-3));
    gw[33] = (short)((signed char)(-7) / (signed char)(-3));
    gb[33] = (unsigned char)((signed char)(-7) / (signed char)(-3));
    gl[33] = (unsigned long)((signed char)(-7) / (signed char)(-3));
}
static void f34(void)
{
    gs[34] = (signed char)((signed char)(-7) % (unsigned short)7);
    gw[34] = (short)((signed char)(-7) % (unsigned short)7);
    gb[34] = (unsigned char)((signed char)(-7) % (unsigned short)7);
    gl[34] = (unsigned long)((signed char)(-7) % (unsigned short)7);
}
static void f35(void)
{
    gs[35] = (signed char)((unsigned char)250 / (3 - 7));
    gw[35] = (short)((unsigned char)250 / (3 - 7));
    gb[35] = (unsigned char)((unsigned char)250 / (3 - 7));
    gl[35] = (unsigned long)((unsigned char)250 / (3 - 7));
}
static void f36(void)
{
    gs[36] = (signed char)((unsigned char)250 % 64);
    gw[36] = (short)((unsigned char)250 % 64);
    gb[36] = (unsigned char)((unsigned char)250 % 64);
    gl[36] = (unsigned long)((unsigned char)250 % 64);
}
static void f37(void)
{
    gs[37] = (signed char)((unsigned char)250 % 9UL);
    gw[37] = (short)((unsigned char)250 % 9UL);
    gb[37] = (unsigned char)((unsigned char)250 % 9UL);
    gl[37] = (unsigned long)((unsigned char)250 % 9UL);
}
static void f38(void)
{
    gs[38] = (signed char)((short)(-254) / (signed char)(-3));
    gw[38] = (short)((short)(-254) / (signed char)(-3));
    gb[38] = (unsigned char)((short)(-254) / (signed char)(-3));
    gl[38] = (unsigned long)((short)(-254) / (signed char)(-3));
}
static void f39(void)
{
    gs[39] = (signed char)((short)(-254) % (unsigned short)7);
    gw[39] = (short)((short)(-254) % (unsigned short)7);
    gb[39] = (unsigned char)((short)(-254) % (unsigned short)7);
    gl[39] = (unsigned long)((short)(-254) % (unsigned short)7);
}
static void f40(void)
{
    gs[40] = (signed char)((long)(-254) / (3 - 7));
    gw[40] = (short)((long)(-254) / (3 - 7));
    gb[40] = (unsigned char)((long)(-254) / (3 - 7));
    gl[40] = (unsigned long)((long)(-254) / (3 - 7));
}
static void f41(void)
{
    gs[41] = (signed char)((long)(-254) % 64);
    gw[41] = (short)((long)(-254) % 64);
    gb[41] = (unsigned char)((long)(-254) % 64);
    gl[41] = (unsigned long)((long)(-254) % 64);
}
static void f42(void)
{
    gs[42] = (signed char)((long)(-254) % 9UL);
    gw[42] = (short)((long)(-254) % 9UL);
    gb[42] = (unsigned char)((long)(-254) % 9UL);
    gl[42] = (unsigned long)((long)(-254) % 9UL);
}
static void f43(void)
{
    gs[43] = (signed char)((long)(1 - 255) / (signed char)(-3));
    gw[43] = (short)((long)(1 - 255) / (signed char)(-3));
    gb[43] = (unsigned char)((long)(1 - 255) / (signed char)(-3));
    gl[43] = (unsigned long)((long)(1 - 255) / (signed char)(-3));
}
static void f44(void)
{
    gs[44] = (signed char)((long)(1 - 255) % (unsigned short)7);
    gw[44] = (short)((long)(1 - 255) % (unsigned short)7);
    gb[44] = (unsigned char)((long)(1 - 255) % (unsigned short)7);
    gl[44] = (unsigned long)((long)(1 - 255) % (unsigned short)7);
}
static void f45(void)
{
    gs[45] = (signed char)((unsigned long)(3 - 7) / (3 - 7));
    gw[45] = (short)((unsigned long)(3 - 7) / (3 - 7));
    gb[45] = (unsigned char)((unsigned long)(3 - 7) / (3 - 7));
    gl[45] = (unsigned long)((unsigned long)(3 - 7) / (3 - 7));
}
static void f46(void)
{
    gs[46] = (signed char)((unsigned long)(3 - 7) % 64);
    gw[46] = (short)((unsigned long)(3 - 7) % 64);
    gb[46] = (unsigned char)((unsigned long)(3 - 7) % 64);
    gl[46] = (unsigned long)((unsigned long)(3 - 7) % 64);
}
static void f47(void)
{
    gs[47] = (signed char)((unsigned long)(3 - 7) % 9UL);
    gw[47] = (short)((unsigned long)(3 - 7) % 9UL);
    gb[47] = (unsigned char)((unsigned long)(3 - 7) % 9UL);
    gl[47] = (unsigned long)((unsigned long)(3 - 7) % 9UL);
}
static void f48(void)
{
    gs[48] = (signed char)((~5) / (signed char)(-3));
    gw[48] = (short)((~5) / (signed char)(-3));
    gb[48] = (unsigned char)((~5) / (signed char)(-3));
    gl[48] = (unsigned long)((~5) / (signed char)(-3));
}
static void f49(void)
{
    gs[49] = (signed char)((~5) % (unsigned short)7);
    gw[49] = (short)((~5) % (unsigned short)7);
    gb[49] = (unsigned char)((~5) % (unsigned short)7);
    gl[49] = (unsigned long)((~5) % (unsigned short)7);
}
static void f50(void)
{
    gs[50] = (signed char)((1 - 300) / (3 - 7));
    gw[50] = (short)((1 - 300) / (3 - 7));
    gb[50] = (unsigned char)((1 - 300) / (3 - 7));
    gl[50] = (unsigned long)((1 - 300) / (3 - 7));
}
static void f51(void)
{
    gs[51] = (signed char)((1 - 300) % 64);
    gw[51] = (short)((1 - 300) % 64);
    gb[51] = (unsigned char)((1 - 300) % 64);
    gl[51] = (unsigned long)((1 - 300) % 64);
}
static void f52(void)
{
    gs[52] = (signed char)((1 - 300) % 9UL);
    gw[52] = (short)((1 - 300) % 9UL);
    gb[52] = (unsigned char)((1 - 300) % 9UL);
    gl[52] = (unsigned long)((1 - 300) % 9UL);
}
static void f53(void)
{
    gs[53] = (signed char)((200 * 200) / 7);
    gw[53] = (short)((200 * 200) / 7);
    gb[53] = (unsigned char)((200 * 200) / 7);
    gl[53] = (unsigned long)((200 * 200) / 7);
}
static void f54(void)
{
    gs[54] = (signed char)(-32768 / 3);
    gw[54] = (short)(-32768 / 3);
    gb[54] = (unsigned char)(-32768 / 3);
    gl[54] = (unsigned long)(-32768 / 3);
}
static void f55(void)
{
    gs[55] = (signed char)((2 - 9) / 2 << 3);
    gw[55] = (short)((2 - 9) / 2 << 3);
    gb[55] = (unsigned char)((2 - 9) / 2 << 3);
    gl[55] = (unsigned long)((2 - 9) / 2 << 3);
}
void ngc_game_init(void)
{
    unsigned short j;
    fz_fait = 0;
    f0();
    f1();
    f2();
    f3();
    f4();
    f5();
    f6();
    f7();
    f8();
    f9();
    f10();
    f11();
    f12();
    f13();
    f14();
    f15();
    f16();
    f17();
    f18();
    f19();
    f20();
    f21();
    f22();
    f23();
    f24();
    f25();
    f26();
    f27();
    f28();
    f29();
    f30();
    f31();
    f32();
    f33();
    f34();
    f35();
    f36();
    f37();
    f38();
    f39();
    f40();
    f41();
    f42();
    f43();
    f44();
    f45();
    f46();
    f47();
    f48();
    f49();
    f50();
    f51();
    f52();
    f53();
    f54();
    f55();
    for (j = 0; j < 56; j++) { fz_res[j * 4 + 0] = (unsigned long)(long)gs[j]; fz_res[j * 4 + 1] = (unsigned long)(long)gw[j]; fz_res[j * 4 + 2] = gb[j]; fz_res[j * 4 + 3] = gl[j]; }
    fz_fait = 0x5A;
}
void ngc_game_tick(void)
{
}

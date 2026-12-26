unsigned long fz_res[180];
unsigned long fz_emp[180];
unsigned char fz_fait;
unsigned char Gu8[4];
unsigned char Eu8[4];
struct Zu8 { unsigned char o; unsigned char m; };
signed char Gs8[4];
signed char Es8[4];
struct Zs8 { unsigned char o; signed char m; };
unsigned short Gu16[4];
unsigned short Eu16[4];
struct Zu16 { unsigned char o; unsigned short m; };
short Gs16[4];
short Es16[4];
struct Zs16 { unsigned char o; short m; };
unsigned long Gu32[4];
unsigned long Eu32[4];
struct Zu32 { unsigned char o; unsigned long m; };
long Gs32[4];
long Es32[4];
struct Zs32 { unsigned char o; long m; };
/* scalaire u8 = globale u8 */
static unsigned long f0(unsigned char s, unsigned char a, unsigned short b)
{
    unsigned char k; unsigned char v; unsigned char *q = &v; 
    v = (unsigned char)1515870810UL;
    v = Eu8[0];
    k = s;
    return (unsigned long)(*q) ^ ((unsigned long)k << 24);
}
static unsigned long fz_empreinte(void)
{
    unsigned long h = 0; unsigned char i;
    for (i = 0; i < 4; i++) h = (h << 3) + (h >> 27) + (unsigned long)Gu8[i];
    return h;
}
static void fz_run(void)
{
    unsigned char j; unsigned char i; unsigned long g;
    for (j = 0; j < 5; j++) {
        for (i = 0; i < 4; i++) {
            g = 0x81C3A57EUL * (unsigned long)(j + 1) + 0x2B8D41F3UL * (unsigned long)i;
            Gu8[i] = (unsigned char)1515870810UL; Eu8[i] = (unsigned char)g;
            Gs8[i] = (signed char)1515870810UL; Es8[i] = (signed char)g;
            Gu16[i] = (unsigned short)1515870810UL; Eu16[i] = (unsigned short)g;
            Gs16[i] = (short)1515870810UL; Es16[i] = (short)g;
            Gu32[i] = (unsigned long)1515870810UL; Eu32[i] = (unsigned long)g;
            Gs32[i] = (long)1515870810UL; Es32[i] = (long)g;
        }
        fz_res[j * 36 + 0] = f0(j, (unsigned char)(j * 53 + 0), (unsigned short)(j * 24943 + 0));
        fz_emp[j * 36 + 0] = fz_empreinte();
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

#include "game.h"
unsigned long fz_res[24];
unsigned long fz_emp[24];
unsigned char fz_fait;
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned long u32; typedef long s32;
static void sale(void)
{
    __asm(" ld XWA,0xA5C3B7F1");
    __asm(" ld XBC,0x5AF19DE3");
    __asm(" ld XDE,0xC37BA5D7");
    __asm(" ld XHL,0x96E7FBAD");
}
u16 g16[4];
static u32 h; 
static void SetPixel(u16 *b, u8 x, u8 y, u8 c)
{
    h = ((h << 5) ^ (h >> 27)) + x + ((u16)y << 8) + c; b[x & 3] ^= y;
}
static void DrawLine(u16 * BitmapAddress, u8 x1, u8 y1, u8 x2, u8 y2, u8 Colour) {
	
	u8 xinc1;
	u8 xinc2;
	u8 yinc1;
	u8 yinc2;
	u8 den;
	u8 num;
	u8 numadd;
	u8 numpixels;
	u8 curpixel;
	u8 deltax;
	u8 deltay;
	u8 x;
	u8 y;

	
	sale();
	if (x2>x1)
		deltax = x2 - x1;        
	else
		deltax = x1 - x2;
	if (y2>y1)
		deltay = y2 - y1;        
	else
		deltay = y1 - y2;

	x = x1;                       
	y = y1;                       

	if (x2 >= x1)                 
	{
		xinc1 = 1;
		xinc2 = 1;
	}
	else                          
	{
		xinc1 = -1;
		xinc2 = -1;
	}

	if (y2 >= y1)                 
	{
		yinc1 = 1;
		yinc2 = 1;
	}
	else                          
	{
		yinc1 = -1;
		yinc2 = -1;
	}

	if (deltax >= deltay)         
	{
		xinc1 = 0;                  
		yinc2 = 0;                  
		den = deltax;
		num = deltax / 2;
		numadd = deltay;
		numpixels = deltax;         
	}
	else                          
	{
		xinc2 = 0;                  
		yinc1 = 0;                  
		den = deltay;
		num = deltay / 2;
		numadd = deltax;
		numpixels = deltay;         
	}

	for (curpixel = 0; curpixel <= numpixels; curpixel++)
	{
		SetPixel((u16 *)BitmapAddress, x, y, Colour);             
		num += numadd;              
		if (num >= den)             
		{
			num -= den;               
			x += xinc1;               
			y += yinc1;               
		}
		x += xinc2;                 
		y += yinc2;                 
	}
}
static void fz_run(void)
{
    u8 j;
    for (j = 0; j < 4; j++) g16[j] = 0;
    for (j = 0; j < 24; j++) {
        h = 0;
        DrawLine(g16, (u8)(j * 5), (u8)(j * 7 + 1), (u8)(90 - j * 2), (u8)(j * 11), 3);
        fz_res[j * 1 + 0] = h; fz_emp[j * 1 + 0] = g16[j & 3];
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

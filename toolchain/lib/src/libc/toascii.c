/* toascii() - NgpCraft C library, written from scratch (C89). */
#include <ctype.h>
int toascii(int c);

int toascii(int c)
{
    return c & 0x7F;
}

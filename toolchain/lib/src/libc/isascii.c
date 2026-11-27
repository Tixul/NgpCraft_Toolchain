/* isascii() - NgpCraft C library, written from scratch (C89). */
#include <ctype.h>
int isascii(int c);

int isascii(int c)
{
    return (unsigned)c < 128u;
}

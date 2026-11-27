/* _toupper() - NgpCraft C library, written from scratch (C89). */
#include <ctype.h>
int _toupper(int c);

int _toupper(int c)
{
    return c - 32;
}

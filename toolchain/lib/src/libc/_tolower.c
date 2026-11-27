/* _tolower() - NgpCraft C library, written from scratch (C89). */
#include <ctype.h>
int _tolower(int c);

int _tolower(int c)
{
    return c + 32;
}

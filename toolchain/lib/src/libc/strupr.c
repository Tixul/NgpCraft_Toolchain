/* strupr() - NgpCraft C library, written from scratch (C89). */
#include <string.h>

char *strupr(char *s)
{
    char *p;
    for (p = s; *p; p++)
        if ((unsigned)(*p - 'a') < 26u)
            *p -= 32;
    return s;
}

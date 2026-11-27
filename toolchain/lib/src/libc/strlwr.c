/* strlwr() - NgpCraft C library, written from scratch (C89). */
#include <string.h>

char *strlwr(char *s)
{
    char *p;
    for (p = s; *p; p++)
        if ((unsigned)(*p - 'A') < 26u)
            *p += 32;
    return s;
}

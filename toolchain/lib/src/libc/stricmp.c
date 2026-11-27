/* stricmp() - NgpCraft C library, written from scratch (C89). */
#include <string.h>

int stricmp(const char *a, const char *b)
{
    int x;
    int y;
    for (;;) {
        x = (unsigned char)*a;
        y = (unsigned char)*b;
        if ((unsigned)(x - 'a') < 26u)
            x -= 32;
        if ((unsigned)(y - 'a') < 26u)
            y -= 32;
        if (x != y || x == 0)
            return x - y;
        a++;
        b++;
    }
}

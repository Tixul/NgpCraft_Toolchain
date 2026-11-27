/* strnicmp() - NgpCraft C library, written from scratch (C89). */
#include <string.h>

int strnicmp(const char *a, const char *b, unsigned long n)
{
    int x;
    int y;
    while (n) {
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
        n--;
    }
    return 0;
}

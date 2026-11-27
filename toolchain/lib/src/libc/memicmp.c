/* memicmp() - NgpCraft C library, written from scratch (C89). */
#include <string.h>

int memicmp(const void *a, const void *b, unsigned long n)
{
    const unsigned char *p = (const unsigned char *)a;
    const unsigned char *q = (const unsigned char *)b;
    int x;
    int y;
    while (n) {
        x = *p;
        y = *q;
        if ((unsigned)(x - 'a') < 26u)
            x -= 32;
        if ((unsigned)(y - 'a') < 26u)
            y -= 32;
        if (x != y)
            return x - y;
        p++;
        q++;
        n--;
    }
    return 0;
}

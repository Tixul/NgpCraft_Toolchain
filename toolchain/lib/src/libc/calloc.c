/* calloc() - NgpCraft C library, written from scratch (C89). */
#include <stdlib.h>
#include <string.h>

void *calloc(unsigned long count, unsigned long n)
{
    unsigned long t = count * n;
    void *p;
    if (t > 0x7FF0UL)
        return NULL;
    p = malloc(t);
    if (p)
        memset(p, 0, (size_t)t);
    return p;
}

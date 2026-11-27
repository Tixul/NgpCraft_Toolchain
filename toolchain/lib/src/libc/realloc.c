/* realloc() - NgpCraft C library, written from scratch (C89). */
#include <stdlib.h>
#include <string.h>

void *realloc(void *p, unsigned long n)
{
    void *q;
    unsigned int ancien;
    if (p == NULL)
        return malloc(n);
    if (n == 0) {
        free(p);
        return NULL;
    }
    ancien = ((unsigned int *)p)[-2] - 4;
    if ((unsigned long)ancien >= n)
        return p;
    q = malloc(n);
    if (q) {
        memcpy(q, p, ancien);
        free(p);
    }
    return q;
}

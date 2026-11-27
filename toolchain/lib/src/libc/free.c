/* free() - NgpCraft C library, written from scratch (C89). */
#include <stdlib.h>

void free(void *p)
{
    if (p)
        ((unsigned int *)p)[-1] = 1;
}

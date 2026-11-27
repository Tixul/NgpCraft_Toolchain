/* srand() - NgpCraft C library, written from scratch (C89). */
#include <stdlib.h>

extern unsigned long __ngpcraft_rand_next;

void srand(unsigned int seed)
{
    __ngpcraft_rand_next = seed;
}

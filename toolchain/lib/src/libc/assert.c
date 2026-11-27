/* __assert() - NgpCraft C library, written from scratch (C89). */
#include <assert.h>

/* Failed assert(): stop here, interrupts off. A project can define its own __assert
 * to display the message instead. */
void __assert(const char *expr, const char *file, int line)
{
    (void)expr;
    (void)file;
    (void)line;
    __asm(" di");
    for (;;) {
        __asm(" ld a,0x4e");
        __asm(" ld (0x6f),a");
    }
}

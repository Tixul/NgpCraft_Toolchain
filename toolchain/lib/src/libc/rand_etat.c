/* State of rand() / srand() - NgpCraft C library, written from scratch (C89).
 * Kept in C so that it is initialised to 1 at start-up like any C global. */
unsigned long __ngpcraft_rand_next = 1;

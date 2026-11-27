/* Work buffers for big numbers (16-bit limbs), shared by printf_flottant.c and
 * lire_double.c (they never run at the same time) - NgpCraft C library, written from
 * scratch. 84 limbs = 1344 bits: 10^371 * 2^55 (the worst case of strtod) fits. */
unsigned short __ngpcraft_gn_a[84];
unsigned short __ngpcraft_gn_b[84];

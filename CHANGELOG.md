# Changelog

## Unreleased — 2026-11-28

Compiler fixes and one speed improvement. The assembler, the linker and the library are unchanged.
Every fix below comes with a small test program in `tests/regression/`; each one has its own
`V2_NO_...` switch (see *Debug switches* in the README).

### Wrong code fixed

Multiplication
- `(unsigned short)(u8 * u8)` stored through a pointer, an array element or a structure field
  (`tab[i] = i * k`) kept only the low byte of the product. The full 16-bit product is now stored,
  like a direct store to a global variable already did.
- A hardware multiply on two widened operands is now chosen from the signedness of the
  **operands**: both unsigned → `mul`, both signed → `muls`, mixed signs → a full-width multiply.
  The vendor compiler picks the instruction from the type of the operation and returns a wrong
  product for, e.g., `(short)u8 * (short)u8` with values ≥ 128, or `(u16)s8 * (u16)s8` with
  negative values. NgpCraft now returns the C result in these cases (it differs from the vendor
  compiler on purpose).

Byte arithmetic
- `(y + 1) * x` with `y` an `unsigned char` (and the same under `/` and `%`) is computed in a byte,
  then widened, like the vendor compiler in its default mode. Some forms also produced a 16-bit
  operation on a register whose high byte had never been set.
- Same fix for byte sub-expressions inside an outer cast, e.g. `(short)((k & 7) + i)`.

32-bit values
- `t32[j] = (unsigned short)s` (with `s` a `short`) is zero-extended instead of sign-extended.
- `-(unsigned long)x` passed as a 32-bit function argument was truncated to 16 bits.
- A parameter that was modified and then read as a 32-bit value was read from its stack slot
  (its value on entry) instead of its current register.
- Several cases where a 32-bit intermediate value was computed in one register and read from
  another (wrong result), in shifts, logical expressions and indexed stores.

Conditions and constants
- A constant condition is now evaluated at the width of its type: `if (1 + 0xffffffffUL)` and
  `(1 + 0xffffffffUL) ? a : b` are false (the sum wraps to 0 on 32 bits).
- `(short)(a != b) < -1` compared the comparison result as an unsigned value.
- In `a && b` / `a || b` used as a value, a constant right-hand side that is out of range for its
  operand (e.g. `(unsigned char)x < 0x12345UL`, always true) is no longer compared on a byte.
- `x -= 257` on a 16-bit array element or structure field was emitted as `decw 1` (only the low
  byte of the constant was used).

Evaluation order
- In `(u16)(a ^ f())` and similar forms under an outer cast, the function call is evaluated first,
  as the vendor compiler does (it matters when `f` writes `a`).

Registers and stack
- A function that wrote all 32 bits of `XIZ` saved only its low 16 bits: the caller's value was
  destroyed (in practice: an endless loop in the caller).
- When the result of a call was returned directly after another call whose argument cleanup had
  been deferred, those deferred bytes were never removed from the stack (crash on return).
- A product computed in `WA` could destroy a 32-bit value living in `XWA`.

### Faster code
- `(unsigned long)a * (unsigned long)b`, where `a` and `b` are 16-bit values read through a pointer
  (array element, structure field, `*p`), now uses one 16×16 → 32 `mul` instead of a call to the
  32-bit multiply routine (as the vendor compiler does).

### Known issues
- The order in which two function calls are evaluated inside one comparison does not always match
  the vendor compiler (it matters only when both calls have side effects on the same data).
- A few register conflicts are still detected only when a function can be compiled in more than
  one way; when only the last fallback succeeds, the conflict is not caught.

# Changelog

## Unreleased — 2026-11-30

Compiler and assembler fixes, and one speed improvement. The linker and the library are unchanged.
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
- `(unsigned char)(constant expression) << n` is shifted as a byte, like the vendor compiler in its
  default mode; only a plain literal (`(unsigned char)5 << n`) is shifted as an `int`.
- `(unsigned char)(255 * (unsigned char)k)` compared with an `unsigned long`: the folded constant
  (outside the byte range) is now widened like the vendor compiler in its default mode.
- The same folded byte constant used in a byte operation (`(u8)((u8)a + (u8)b) % x`) is no longer
  truncated, and `-(u8)(k ? c : d)` with a constant `k` stays in a byte, as in the vendor compiler.
- A `? :` whose branch is another `? :` of type `unsigned int` now has type `unsigned int`.
- `c ? x : k`, with `x` a `signed char` and `k` a constant computed from 16-bit operands (e.g.
  `(unsigned short)a & (unsigned short)b`), now has the 16-bit type of `k`, as in C and in the vendor
  compiler: `(long)(c ? x : k)` with `x = -117` is 65419, not -117.

32-bit values
- `t32[j] = (unsigned short)s` (with `s` a `short`) is zero-extended instead of sign-extended.
- `-(unsigned long)x` passed as a 32-bit function argument was truncated to 16 bits.
- A parameter that was modified and then read as a 32-bit value was read from its stack slot
  (its value on entry) instead of its current register.
- Several cases where a 32-bit intermediate value was computed in one register and read from
  another (wrong result), in shifts, logical expressions and indexed stores; also after a copy of a
  32-bit value (the reader took only its low 16 bits, or compared the value with itself after a
  `? :`).
- `*p + k` (32-bit) could overwrite a 32-bit value still in use when the result shared its register
  with the pointer.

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
- Same order for `(u8)f(a) ^ (u8)g(b)` used as a condition: the right-hand call is made first.
- In `t[f()] op= g()` (compound assignment), the address `t[f()]` is computed before `g()`, as the
  vendor compiler does.

Fixed addresses (`*(volatile u8 *)0x6F82`)
- Reading a byte at a fixed address into a 16-bit variable read two bytes (the high byte came from
  the next address, e.g. the joypad register's neighbour).
- Storing a byte value at a fixed 16-bit address wrote one byte only, or a 16-bit register whose
  high byte had never been set. The value is now widened first.
- `k | 0x5500` and `k & 0x5500`, with `k` an `unsigned char`, were computed on 8 bits (the high
  byte of the constant was lost). They are now computed as `int` whenever the constant does not fit
  in a byte, like the vendor compiler; the result still stays a byte when it is stored in a byte.
- Several cases where two address computations alive at the same time were given the same 32-bit
  register (3-D array copies and rotations such as `t[s][i][j] = u[k][j][15 - i]`), or where a sum of
  two index terms read one term from a register that had never been written (e.g. `d[y * w + x]`):
  the value was read from or written to the wrong place.
- A 32-bit local variable kept in `XWA` across a division (which uses `XWA`) was destroyed.
- A 32-bit shift whose result was already in its register was then overwritten by a copy from a
  register that had never been written.
- A masked index kept on the stack was never stored to its stack slot.

Registers and stack
- A function that wrote all 32 bits of `XIZ` saved only its low 16 bits: the caller's value was
  destroyed (in practice: an endless loop in the caller).
- When the result of a call was returned directly after another call whose argument cleanup had
  been deferred, those deferred bytes were never removed from the stack (crash on return).
- A product computed in `WA` could destroy a 32-bit value living in `XWA`.
- Passing a 16-bit value as a 32-bit argument could overwrite a variable kept in `HL`.
- A function could use `IZ` as a scratch register without saving `XIZ` (the caller's value was lost).
- `x - x` / `x ^ x` (32-bit, folded to 0) could overwrite `x` itself while it was still in use; two
  other cases where a short-lived value was moved into a register about to be reused.
- An operation on `*p` (32-bit) whose result is kept on the stack could use, as scratch, the register
  holding another pointer still in use (that pointer was then read as a wrong address).
- A 32-bit local variable could be given the register already holding a parameter (`a2` in `IX`,
  the local in `XIX`): the parameter was destroyed when the local was set.
- `(long)c`, with `c` an `unsigned char` local kept on the stack and loaded into `XIX`/`XIY`/`XIZ`,
  read 4 bytes: the neighbouring stack bytes ended up in the value.
- A 32-bit read through a pointer whose value is a known global address (`*(&g + k)`) could take
  the pointer from a stack slot that was never written (read from a wrong address).
- In a byte comparison, and after a division that had to save a register around itself, the
  scratch register could overwrite the address of a pending array store: the value was written to
  the wrong place (another global variable).
- `p += 2` on a 32-bit pointer kept on the stack only added to its low 16 bits (the carry into the
  high half was lost). The same compound assignments on a 32-bit local kept on the stack were refused
  or done on 16 bits; they are now done on 32 bits.
- A call to the 32-bit divide/multiply routines with the divisor already in `XWA` computed
  `x / x` instead of `x / y`.
- When every register was taken by long-lived 32-bit local variables, two locals could be given the
  same register; the extra one now stays on the stack.
- A function whose local variables took an odd number of bytes left the stack pointer odd: a one-byte
  write past the end of a local array then overwrote the return address. Stack frames are now
  rounded to an even size, like the vendor compiler.
- A local array or structure initialized with addresses (`const u8 *t[] = { a, b }`, or strings)
  was emitted as zeros; it now holds the addresses, like the vendor compiler. A local initializer
  that cannot be read is now refused instead of being silently zeroed.
- A pointer to a local array plus a variable index (`f(buf + j)`) was passed as the address of the
  array's first element.
- A parameter kept in a register could be loaded into one register at function entry and then read
  from another one after an internal register move (wrong value).
- In an array index made of several 16-bit terms (`map[(x + (sx >> 3)) + y * w]`), a term already in
  the low half of a 32-bit register was added without clearing the high half: the wrong element was
  read.
- `x >> 8` on a 32-bit value whose result was then widened again lost its high 16 bits in some
  register layouts (coordinates above 0xFFFF in fixed-point rendering code).
- A local variable kept in a 32-bit index register could be overwritten when a later address
  computation reused that register during the variable's lifetime; the variable now goes back to
  its stack slot in that case.

### Programs that were refused and now build
- 32-bit helper calls, shifts and address computations in functions where every 32-bit register is
  in use (the register allocator previously gave up).
- A global structure initialized with strings (`const T s = { "NAME", … }`): the strings were
  never emitted (link error).
- A local array of string pointers (`char *t[3] = { "A", "B", "C" }`), and pointer initializers
  written with a cast (`(void *)table`).
- `*(p + k) *= m` through a pointer.
- Assembler (`.asm` files and `__asm`): an `equ` used before its definition, constant expressions in
  operands (`ld xde,40960+40*16`), `ldl`/`ldw`/`ldb` with a register operand, `jp cc,label`, and
  indented labels. Output bytes checked against the vendor assembler.
- A file-scope variable declared twice in the same file (`u8 g;` then `static u8 g;`) was emitted
  twice (duplicate label refused by the assembler); it is now emitted once, like the vendor compiler.

### Faster code
- A comparison with zero right after `and`/`or`/`xor` on the same register is dropped when only the zero
  flag is tested.
- A stack slot written and read back right away becomes a register copy, and a stack store overwritten
  before any read is dropped — also in functions that push call arguments, and never when the address of a
  stack slot is taken.
  Together, these make a mode-7 renderer slightly faster than the vendor compiler's output.
- An array element whose index is a signed 16-bit value is read with register-indexed addressing
  (`ld A,(XBC+IX)`), like the vendor compiler, instead of a 32-bit address computation.
- In a function with many 32-bit local variables, the ones used inside loops get registers first
  (previously the first declared ones did), and a variable moved to the stack to make room for one
  of them gets its register back when that room turns out not to be needed. A mode-7 renderer runs
  about 1.75× faster.
- A value moved to the stack to free a spare register for an address computation gets its register
  back when that spare register ends up unused (e.g. `buf[n++] = …` copy loops no longer go through
  memory for the old value of `n`).
- The address of an element of a 2-D array of bytes or 16-bit values (`t[r][j]`), read several times,
  is computed once.
- A costly index expression used by several arrays (`tcos[(i + a - d) & 511]` and `tsin[(i + a - d) & 511]`)
  is computed once.
- In a function without loops, a small parameter read three times or more (and never written, with no
  call in between) is loaded into a register once instead of being re-read from the stack each time.
- A local pointer copy read only through `*` reuses the pointer's register (no extra register save).
- A 32-bit product by a constant of the form (2^p ± 1) · 2^k (e.g. `x * 255`, `x * 24`) is done with
  shifts and one add/subtract, like the vendor compiler, instead of a call to the multiply routine.
- `(unsigned long)a * (unsigned long)b`, where `a` and `b` are 16-bit values read through a pointer
  (array element, structure field, `*p`), now uses one 16×16 → 32 `mul` instead of a call to the
  32-bit multiply routine (as the vendor compiler does).

### Known issues
- An element of a 2-D array of pointers read through a third index (`t[p][l][i]`) can still produce an
  instruction the assembler refuses (`add XDE,BC`) in some functions with loops.
- The order in which two function calls are evaluated inside one comparison does not always match
  the vendor compiler (it matters only when both calls have side effects on the same data).
- A few register conflicts are still detected only when a function can be compiled in more than
  one way; when only the last fallback succeeds, the conflict is not caught.

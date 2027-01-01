# Changelog

## Unreleased — 2027-01-01

**Update: this version fixes silent errors in ordinary C**, mostly rows of two-dimensional arrays, addresses of local variables
and `!`, `&&`, `||` inside a calculation. Nearly all of them are in the 2026-12-26 version. The generated code is also faster.
Please read *Known, not fixed yet* below: some silent errors remain.

### Speed
- Two new sets of optimisations, on by default. Compared with the vendor compiler at `-O3`, in the emulator, per game turn:
  20 %, 21 % and 23 % fewer cycles on three games (16 %, 14 % and 16 % with the previous version, measured the same way), and
  about 10 % on a large platformer already tuned by hand (6 % before). Not timed on a console yet.
- On the generated assembly: loop invariants, constants kept in registers, loop counters, byte writes merged into words.
  On the program itself: large `static` functions called once are inlined, divisions by constants, pointers to objects.
- If an optimisation of the final assembly produces an instruction that does not exist, the original assembly is kept and a
  warning is printed (`V2_NO_FILET_CODAGE`).
- **Compiling takes about 1.9 times as long** when the cache is empty.

### Wrong code fixed: arrays and pointers
- **Rows of two-dimensional arrays**: `t[k] + 1`, `*(t + k)`, and `*p` with `p` a pointer to a row. The same for an array at
  a fixed address, `(*(u8 (*)[4])0x7F78)`, used without an index (`V2_NO_LIGNE_PLUS_INT`, `V2_NO_LIGNE_DEREF`).
- **The address of a local variable stored in memory** could be stored on 16 bits (`V2_NO_ADRESSE_CADRE_RANGEE`).
- `q = &t[i]; q += k; q->b` could still use the old `q` (`V2_NO_LOCALE_CHAINE_PERIME`).
- A pointer minus an index, and `c ? &a : &b` (`V2_NO_PTR_VAR_MOINS_INDEX`, `V2_NO_TERNAIRE_BRAS_ADRESSE`).
- Pointers and table entries that receive a value in both branches of a condition (`V2_NO_JONCTION_CADRE_CASE`,
  `V2_NO_JONCTION_LOCALE_LOGEE`), an address proved in one place and reused in another (`V2_NO_BASE_DIRECTE_PREUVE`,
  `V2_NO_PREUVE_PLUS_ZERO`, `V2_NO_COPIE_CHAINE_PLUS_ZERO`), and an indexed address saved on the stack
  (`V2_NO_SPILL_ADRESSE_INDEXEE`).

### Wrong code fixed: arithmetic
- **`!x`, `a && b` and `a || b` are signed `int` values inside a calculation**: `(b - !a) > 0`, `(b - !a) / 3`, `>> 1` and
  `(unsigned long)(!a - b)` were computed as unsigned bytes (`V2_NO_LOGIQUE_TYPE_INT`).
- `x * 1`, with `x` on the stack, produced no code at all (`V2_NO_MUL_UN_PILE`).
- `b | s` (also `+ - & ^`) in a function that uses all its registers could compute `s | s` (`V2_NO_A2_RESTE_DEST`).
- Two cases of 32-bit comparisons with a value read through a pointer (`V2_NO_CP32_A2_CHAINE_FRAICHE`, `V2_NO_CP32_A2_REPLIE`).

### Accepted now, refused before
- `-*p` on bytes and 32-bit values (`V2_NO_MOINS_DEREF`).
- A missing `#include` is reported by name, instead of `BrokenProcessPool`.

### Known, not fixed yet
Silent errors, found in two real projects. All are in the previous version too:
- **`--` and `++` on a constant address, when the result is used**: `if (--*(volatile u16 *)0x54B4 == 0)` compares a register
  that was never loaded. Write `x -= 1; if (x == 0)`.
- **A byte read from a constant address into a wider global variable**: `word = *(volatile u8 *)0x5C06;` reads two bytes. Write
  `word = (u16)*(volatile u8 *)0x5C06;`.
- **An `unsigned long` parameter converted to a pointer** can be copied on 16 bits: `p = (const u16 *)a;`. Declare the parameter
  as a pointer.
- `if (f(n) >= (u16 *)g(n) + 5)`, two calls in one comparison, can compare a value with itself in a function that uses all its
  registers. Store each result in a variable first.
- Assembler: `ld a,(NAME+2)`, with `NAME` an `equ`, loads the address instead of the memory it points to. Compute the address in another `equ`.
- Assembler: `jp cc,label` is turned into a relative jump, which is wrong in a routine copied to RAM.
- `!3 - x` and `(3 && 3) - x`, with literal constants, are computed on 8 bits.

Refused with an error, so no wrong code: `if (x) for (;;) ;`, `static const u8 *const t[2] = { (const u8 *)"AB", ... }`,
`char t[2][3] = { "ABC", ... }`, `djnz` on an extended register, `label - base + constant` in assembly, and a few very long
functions (`isel ...: filet`): split the statement.

## Unreleased — 2026-12-26, second update

**Update: this version fixes silent errors in ordinary C**, most of them in structures, unions and pointers. They were found by
running about 20,000 small functions (every operator, type and kind of variable, calls, pointers, loops, `switch`) and comparing
each result with the vendor compiler. The differences that remain are cases where the vendor compiler cuts a result or
contradicts itself (`r * 5 + (n - 7)`, with a byte `n`, is computed on 8 bits, except in some loops). The fixes have test
programs in `tests/regression/`.

### Wrong code fixed: structures and unions
- **A structure type declared inside a function** (`struct { u8 a; u16 b; } z;`) got no room on the stack: writing to it could
  overwrite the return address (`V2_NO_STRUCTURE_LOCALE`).
- **`(*p).field`** used the first bytes of the structure as an address. `p->field` was correct (`V2_NO_BASE_AGREGAT`).
- `f(x).field`, when `f` returns a structure of 4 bytes or less (`V2_NO_BASE_AGREGAT`); `z = c ? a : *p` on structures copied
  2 bytes only (`V2_NO_TERNAIRE_STRUCTURE`).
- `a.next->value`, with `a` a local structure, read through a register that was never loaded
  (`V2_NO_POINTEUR_DE_CADRE_CHAINE`).
- **Bit-fields of a local structure** were read and written as whole bytes (`V2_NO_CHAMP_DE_BITS_CADRE`).
- **Initialised unions and bit-fields** (`union U u = { 5 };`) were laid out wrongly in the data (`V2_NO_INIT_UNION`,
  `V2_NO_INIT_CHAMPS_DE_BITS`).

### Wrong code fixed: pointers and arrays
- **A pointer that moves between two accesses**: after `p[-1]`, then `--p` or `p = other`, the next access could still use the old
  address. Local and global pointers (`V2_NO_BASE_VALEUR_COMPOSEE`, `V2_NO_BASE_GLOBALE_REAFFECTEE`).
- Local arrays with two dimensions or more: `p = m[i]` forgot the index, and `s.m[a][b][c]` could forget the first one (`V2_NO_CADRE_INDEXE_VALEUR`).
- `p = c ? &local : &other` always gave the address of the local variable (`V2_NO_JONCTION_ADRESSE_CADRE`).
- `p - tab`, `p == tab`, `p < tab + 3`, with a local `tab`, compared with an unloaded register (`V2_NO_ADRESSE_CADRE_CHARGEE`).
- A constant offset could be added twice when an address was copied (`V2_NO_DECALAGE_DANS_REG`).

### Wrong code fixed: arithmetic and calls
- **`x /= 7` and `x %= 7`** on a local `unsigned char`, on a signed local or on a 32-bit local (`V2_NO_DIV_COMPOSEE_SIGNEE`).
- `byte /= long_value` cut the divisor to 8 bits first (`V2_NO_DIV_COMPOSEE_LARGE`).
- Two byte factors of a product could be given the same register, which computed `b * b`
  (`V2_NO_MUL_ELARGI_FACTEURS_MEME_REG`).
- **Machine code called at an offset**, `((void (*)(void))(&zone + 3))()`: the call went through a register that was never loaded
  (`V2_NO_APPEL_CIBLE_CONNUE`).
- **A local variable read after a large `switch`** could be destroyed by a function call made inside or before that `switch`, and
  its initialisation removed (`V2_NO_VIVACITE_SAUT_TABLE`).
- **`byte & -5L`, `byte | ~5L`, `byte | -5u`** were computed on 8 bits (`V2_NO_CST_SUFFIXE_LARGE`).
- **`r16 = obj->a * 5`** (a byte field, table entry or pointed byte times a constant, stored in a 16-bit variable, field or
  table): the product was cut to 8 bits. cc900 keeps 16 bits, and now so does this compiler (`V2_NO_PRODUIT_OCTET_DEREF_RANGE`,
  `V2_NO_PRODUIT_OCTETS_CADRE`). Same fault in `c ? word : byte * 5` (`V2_NO_TERNAIRE_TEMP_MOT`).
- **`(c ? a : b) + (u32)z.d`**: a signed 8/16-bit field of a local structure or table lost its sign once widened to 32 bits after a
  `? :`; an unsigned one gained a sign (`V2_NO_SIGNE_SOURCE_ETROITE`).
- **Nested `? :` with 32-bit values**: in `a ? (b ? 0 : 0xdeadbeefUL) : 5`, the `5` could be lost (`V2_NO_ABRI_ALLOC_UN_BRAS_MULTI`).
- **A `u8` parameter used in a loop** could be lost when the compiler kept it in register C and the loop needed that register
  (`V2_NO_HOIST_BOUCLE`).
- **`r * 2 + (word ^ byte)`** (also `&` and `|`): inside a larger expression, the byte was not widened, so its upper half was
  whatever the register held, and a `(signed char)` lost its sign (`V2_NO_PREALLOUE_LOGIQUE_OCTET`, `V2_NO_ALU_DEREF_A2_OCTET`,
  `V2_NO_ALU_MEM_OCTET_ADRESSE`).
- **`r * 9 + (value32 | word)`** (also `&` and `^`) could read four bytes of the 16-bit value
  (`V2_NO_PREALLOUE_LOGIQUE_MOT`).
- **`r * 9 + (word * 3 + value32)`**: the 16-bit product was added with a random upper half (`V2_NO_PREALLOUE_ENFANT_MOT`).
- **Crash**: `a[n] | b[n]` in a function that uses all its registers could leave the stack shifted (`V2_NO_DEUX_BASES_SAUVEES`).
- `r * 5 + (table32[n] - x)`, on 32 bits in a double loop, could add 16 bits only (`V2_NO_A2_U32_DEFINI_MAILLON`).
- **`word ^ table_of_bytes[i]`** (also `+ - & |`), with the 16-bit value on the left, could read two bytes of the table
  (`V2_NO_BINOP_DEREF_SOURCE_OCTET`). In `(u8)(j + i) ^ word_table[n]`, the upper half of the result could be left over from
  another value (`V2_NO_BINOP_DEREF_A1_OCTET`).
- **Inside loops with `? :` and 32-bit values**: a value could be moved in one branch only (`V2_NO_ABRI_XWA_JONCTION_MORTE`), or
  destroyed by the next comparison (`V2_NO_CP_ABRI_PILE`). `x & x` and `x | x` on 32 bits could leave their result in
  the wrong register (`V2_NO_PLI_ET_OU_DEST`).
- `get_function(i)(3)`: the arguments of the two calls were mixed up (`V2_NO_APPELE_APPEL_DABORD`, `V2_NO_APPEL_CIBLE_CONNUE`).

### Accepted now, refused before
- Functions with a local structure and several 32-bit products, or nested `? :` with 32-bit values, that stopped with a
  `filet` error (`V2_NO_FILET_SANS_AGREGAT`, `V2_NO_REPLI_BANC_INTERDIT`).
- `r ^= (c ? global : x)`, on 32 bits, inside a loop (`V2_NO_COMPOSE_CHAINE_32`).
- Function-local `static` structures, unions, pointers and tables of strings or function pointers, with their initialisers.
- `(u16)(1.5 * 256)` as a constant, `(c ? x : y).field`, `(*(p + i)).field`, and a function that returns a function pointer
  without a `typedef`.
- `ngpcraft build --lcf FILE` links with your own linker file, for projects that declare their own sections.

### Wrong code fixed: local variables of mixed widths
- **Local structures and arrays with 32-bit values.** With `s` or `x` declared inside the function, `R = s.byte + s.dword`,
  `x[1] + 3`, `x[1] ^ b` and `x[1] &= 3` could be computed on 16 bits (`V2_NO_CADRE_ALU32`), `x[1] << 7` read 16 bits of 32
  (`V2_NO_DECALAGE_CADRE_32`), a copy between two elements of different widths moved the wrong number of bytes
  (`V2_NO_CADRE_COPIE_LARGEUR`), and a byte stored into a 16- or 32-bit element left the rest of the element unset
  (`V2_NO_CADRE_OCTET_ELARGI`). Checked against the vendor compiler on 256 combinations of field widths and operators.
- `-x[1]` and `~x[1]` on a local array were refused with an error (`V2_NO_CADRE_UNAIRE`).
- **`signed char` and a constant from 128 to 255** that has a cast or comes from an `enum`: in `(short)152 + d`, `d` was read as
  unsigned and -1 became 255 (`V2_NO_CST_LARGE_S8`).
- `unsigned long v = a * b;`, with 16-bit `a` and `b` and a local `v`, lost the upper 16 bits of the product. The vendor compiler
  keeps them (`V2_NO_PRODUIT16_LOCALE`).
- A local variable whose address is taken could be kept in a register: `*q` then read a stack slot that was never written
  (`V2_NO_COLORIAGE_ADRESSE`).
- **Addresses reused inside a loop.** The address of `array[i]`, used for several members, could be read from a register that
  no longer held it (`V2_NO_COPIE_MUETTE_NOTEE`, `V2_NO_TEMP_DE_CHAINE_RELU`).
- **Subtracting a table entry.** In `t[(a - b[i]) & 3]`, the byte read from `b` and the copy of `a` could be given the same
  register, which computed `a - a` (`V2_NO_DETOUR_WA_HABITE`).
- `s[u & 7].n += w; s[u & 7].n = g[0];`, with a structure of 10 bytes, could write to another place in memory.
- In very long expressions, a value kept only in its own register could be overwritten by an address (`V2_NO_FILET_RENDUS`).

### Known, not fixed yet
- A few very long functions are refused with an error (`isel ...: filet`): split the statement. No wrong code is produced.

## 2026-12-26, first update

**Update if you use the 2026-12-25 version.** It can read the wrong entry of a table when the index is a byte
expression. Nine test programs were added to `tests/regression/`, one for each compiler fix below except the last one,
which was never reproduced from plain C. The linker fix needs two files and has no program there.

### Wrong code fixed
- **Table index computed on a byte.** `tab[(u8)((k << 1) | (g & 1u))]` could use only `g & 1u` as the index. Found in a real
  game, whose language screen was unreadable (`V2_NO_ELARGIE_DEST_SEULE`).
- **Constant local pointer passed to a function.** With `u8 *p = (u8 *)0x9800;` and then `f(p, ...)`, `p` could be passed
  without ever being loaded, and the stack stayed shifted after the call. A real game froze (`V2_NO_LOCALE_CONSTANTE_ARG`).
- **Linker: `static` names.** When one file had `static u8 list[]` and another a global `list`, references in the first file
  were linked to the global. A name defined in the file itself now comes first.
- **Division and remainder of negative constants.** `(short)(-254) / 60` was folded to -5 and `(short)(-254) % 64` to 2,
  instead of -4 and -62. Constant operands are now converted and truncated as the vendor compiler does, checked on 448
  expressions (`V2_NO_DIVISION_CST_TRONQUEE`).
- **Early return.** In `if (!f(v)) { if (3 >= 4) return x; } rest`, the function could return without running `rest`
  (`V2_NO_EXIT_BLOC_VIDE`).
- **End of function.** When the last block was empty, execution could fall into the next function (`V2_NO_CHUTE_ALIAS_VIDE`).
- `b & i`, with `i` a byte kept on the stack, read 16 bits (`V2_NO_ALU_CASE_OCTET`).
- A value was still taken from a pointer register after `*p++` had changed it (`V2_NO_CASE_POST_INC`).
- Memory-to-memory copy under register pressure: the source pointer was reloaded from the wrong stack offset
  (`V2_NO_COPIE_MEM_PUSH_COMPTE`).
- A value computed outside its usual register could be overwritten by an address (`V2_NO_X_VIE_DETOUR`).
- A branch could be laid out as a jump to the very next block (`V2_NO_SAUT_SUR_SA_CHUTE`).

## 2026-12-25, first update

Faster code by default, and compiler fixes found with random test programs and two new generators.
The assembler, the linker and the library are unchanged. Every fix comes with a small test program in
`tests/regression/` and has its own `V2_NO_...` switch (see *Debug switches* in the README).

### Speed passes (on by default)
- After instruction selection, every module now goes through six passes on the generated assembly: arguments that need no
  widening (`arg8`), arguments passed in registers to `static` functions (`regarg`), values already held in a register
  (`vn`), stack and return clean-up (`pp`), direct access to RAM tables (`idx16`) and a final peephole (`opt_asm`).
  Measured in the emulator on three games, per game turn and with the same input: 11 %, 10 % and 12 % fewer cycles than
  without the passes, and 11 %, 13 % and 20 % fewer than the same source built with the vendor compiler at `-O3`.
  Not timed on a console yet.
- `V2_NO_OPT_MODULE=1` turns all of them off; `V2_OPT_MODULE=arg8,vn,opt_asm` runs only the ones listed, in that order.
- Code size changes, so timing changes: a game that seeds its random numbers from the scanline will draw other numbers.

### Wrong code fixed
- **32-bit comparison.** `if (num >= den) num -= den;`, with `num` a `long` and `den` a byte, could overwrite `num` while
  widening `den` (`V2_NO_CP32_OPERANDE_SURVIT`).
- **`long` value kept across a call.** In `x ^ (f(...) + g(...))`, with `g` inlined, the value of `g` could stay in a
  register that the call to `f` is free to overwrite (`V2_NO_SUIVRE_TRAVERSE_APPEL`).
- **String literals inside functions.** A literal holding a control character, a quote or a backslash (`f("two\n")`)
  was emitted empty or garbled; strings of global variables were right (`V2_NO_CHAINE_LOCALE_MELEE`). A local
  `static const char s[9] = "abc";` was not padded with zeros (`V2_NO_CHAINE_LOCALE_COMPLETEE`).
- **`long` result of a call in an expression.** `f32(x) + g8(x)` dropped the upper 16 bits returned by `f32`
  (`V2_NO_A2_U32_RENDU`).
- A byte stored into a 16-bit parameter kept on the stack was not extended (`V2_NO_PARAM_ECRIT_OCTET_ETENDU`).
- Statements placed before the first `case` of a `switch` could be executed (`V2_NO_SWITCH_AVANT_CASE`).
- **Table lookups at a fixed address, with shifted indices.** `T[((x & 15) << 8) + (y >> 2)]`, where `T` is a constant
  address, could read the wrong entry when registers were scarce, above all when one lookup is the index of another:
  one half of the address was overwritten by the other, or read from a register that was never loaded
  (`V2_NO_SHIFT_CHAINE_...`, `V2_NO_COPIE_...`, `V2_NO_RESULTAT_AILLEURS`, `V2_NO_DESACCORD_MOT`,
  `V2_NO_DEMENAGE_LOCALE`, `V2_NO_PREUVE_APRES_APPEL`, `V2_NO_LIBRE_VOIT_DETOURNES`, `V2_NO_SCRATCH_CHAINE_PROUVEE`,
  `V2_NO_TENU_LECTURE_SEULE`, `V2_NO_MAILLON_CHEZ_VIVANT`).
- The product of two constants is computed on 16 bits, as in the vendor compiler (`V2_NO_PRODUIT16_REPLIE`).
- **Safety net.** After each operation the compiler now checks that no value still needed was overwritten. If one was,
  that register assignment is dropped and another one is tried, instead of producing wrong code (`V2_NO_FILET_TENUS`,
  `V2_NO_REFUS_SANS_ABRI`, `V2_NO_FILET_PROMUS`, `V2_NO_FILET_LOCALES`). It found old bugs in two real games: a local
  variable destroyed by the widening of a signed byte, and a channel number destroyed by an address in a music player.
  A very long expression for which no safe assignment exists is now an error (`isel ...`): split the statement.
- **`wide op= byte_variable`.** `y += w;` with `w` a `signed char` or `unsigned char` variable already in a register added
  16 bits, of which the upper 8 were never written. Line-drawing code of two games was affected
  (`V2_NO_COMPOSE_SOURCE_ETROITE`).
- A local pointer (`p = &g;`) kept in a register could be overwritten by the computation of another address: `*p += w`
  then wrote elsewhere (`V2_NO_FILET_LOCALES_CHAINE`).
- `global = value`, with the value on the stack and no free register, could read the neighbouring stack slot
  (`V2_NO_STORE_GLOBAL_PUSH_COMPTE`).
- **Unsigned byte divided by a power of two.** `half = d / 2;`, with `d` a byte variable of a `typedef` type and the
  result on the stack, shifted 16 bits of which the upper 8 were never written: the start value of a line-drawing
  routine was wrong (`V2_NO_DECALAGE_SPILL_OCTET`).
- A parameter changed by the function and kept in a register was compared through its original stack slot:
  `if (b > b)` could be true (`V2_NO_CP_PARAM_PROMU_MODIFIE`).
- An unsigned byte compared with a constant above 255 kept only the low byte of the constant
  (`V2_NO_CMP_OCTET_HORS_PLAGE`).
- A value saved on the stack in one arm of `? :` was restored after the join: crash (`V2_NO_PRECOPIE_PILE_MEME_BLOC`).
- **Byte argument cut from a 32-bit value.** `f((unsigned char)(unsigned long)x)` could push four bytes instead of
  two: the stack was off after the call and the program crashed (`V2_NO_CARG_TRONQUE`).
- **Narrow value returned by a wider function.** `long f(...) { unsigned char v; if (x) return v; ... }` could return
  without extending `v`: the upper bits were random (`V2_NO_RETOUR_LARGEUR`).
- A narrow integer compared with a `long` constant outside its range (`byte <= 0xffffffffUL`) was compared with the
  constant cut to 16 bits (`V2_NO_CMP_LONG_HORS_PLAGE`).
- **Comparison of two indexed pointer elements.** `a[i] < b[j]` (also `<=`, `>`, `>=`), where `a` and `b` are pointers
  and the indices are variables, was computed with its two sides swapped: a high-score table was sorted the wrong
  way (`V2_NO_CMP_INDEXES_ORDRE`).
- **Fields of an array element.** `b = &pool->items[i]; ... b->w` could read the field through a register that was
  never loaded. The template modules `ngpc_bullet` (`ngpc_bullet_hits`: random width and height) and
  `ngpc_metasprite` (`ngpc_mspr_draw`: random tile number) were affected (`V2_NO_MAISON_DE_CHAINE`).
- `return p->d + 1;` with `d` a `long` returned a wrong value (`V2_NO_CHAMP_PLUS_IMM_L`).
- `return (g >> 2) | x;` in a function returning `unsigned short`, with `g` a `short`, shifted `g` as unsigned
  (`V2_NO_BITPACK_DECALAGE_SIGNE`).
- `table[*(u16 *)0x550C]`: the index could be read from a register that was never loaded, in large functions
  (`V2_NO_ECHELLE_DEPUIS_CASE`, `V2_NO_CONST_ADR_CASE32`).
- `byte_var += wide_value` could change `IZ`, which belongs to the caller (`V2_NO_COMPOSE_SRC_WA_DIRECT`).
- `p + sizeof(T)` cut the pointer to 16 bits; `sizeof` is now a signed `int` constant, as in the vendor compiler
  (`V2_NO_SIZEOF_TYPE`, `V2_NO_PTR_SIZEOF_LITTERAL`).
- An `enum` constant is a signed `int`, as in the vendor compiler: `e < 0` and `e + p` (pointer plus enum) were
  computed as unsigned (`V2_NO_TYPE_ENUM`, `V2_NO_CMP_ENUM_INT`, `V2_NO_PTR_PLUS_ENUM`).
- Pointers could be cut to 16 bits in nested `? :`, in pointer chains, in `k[p]` (index first) and in pre-computed
  addresses (`V2_NO_TERNAIRE_PTR_IMBRIQUE`, `V2_NO_CHAINE_TYPE_PTR`, `V2_NO_INDICE_POINTEUR_INVERSE`,
  `V2_NO_PREALLOUE_PTR`).
- Mixed widths with a read through a pointer (`u32 = *p16 * x`, `long` field plus a byte, comparisons of
  values of different widths) could use the wrong half of a register (`V2_NO_PRODUIT32_DEREF`,
  `V2_NO_AIDE32_SIGNE_DEREF`, `V2_NO_COMPOSE_LARGEURS`, `V2_NO_OPERANDES_LARGEURS`, `V2_NO_COMPARE_LARGEURS`).
- A 32-bit `? :` whose value was dead in one arm could restore a saved register in only one arm
  (`V2_NO_ABRI_VALEUR_MORTE`).
- `q = gp; q += w + v;` could advance a register that still held another value (`V2_NO_AVANCE_BASE_ABRITEE`,
  `V2_NO_ABRI_ALLOC_UN_BRAS`).
- A value saved on the stack (`push`) before a comparison fused with its jump was popped in one branch only:
  the stack was off by four bytes and the program crashed (`V2_NO_PRECOPIE_CMP_FUSIONNEE`).
- A product of two bytes kept as a 16-bit value and spilled to the stack was stored as one byte and read back as
  a word (`V2_NO_PRODUIT_CASE_MOT_MEM`).
- A spilled 32-bit value could be read, after the label of a `||`, from a register whose content was no longer
  valid (`V2_NO_CASE_RANGEE_JONCTION`).
- The two arms of a `? :` could leave their result in two different registers (`V2_NO_JONCTION_DECISION_UNIQUE`).
- **Pointers and structures.** A register holding an address that is still needed (`r0->field = ...`, `*p`,
  `table[i]`, `q[...] &= ...`) could be overwritten by another computation of the same statement when registers were
  scarce: an index, a loaded table address, a byte value, a constant, a shift, a product or the result of a
  comparison. The value was then written to, or read from, the wrong place. Found with random programs using
  pointers and structures, in long expressions, loops and `? :`. Each case has its own switch
  (`V2_NO_ABRI_...`, `V2_NO_JONCTION_CHAINE_...`, `V2_NO_SCRATCH_...`, `V2_NO_CHAINE_...`).
- A hexadecimal constant above 32767 without suffix (`0x9802`) is an `unsigned int`, also after folding:
  `(k + 0x9802) >> 1`, `k / 0x9802`, `(u32)(0x9800 + 2)` were computed as signed (`V2_NO_LITTERAL_HEXA_UINT`,
  `V2_NO_PLIE_UINT_HEXA`).
- `u32 v = ~0x67ff;` and `u32 v = -2;` stored 0x000098xx / 0x0000fffe: the constant is now sign-extended to 32 bits
  (`V2_NO_PLIE_TILDE_SIGNE`, `V2_NO_IMM_NEGATIF_32`).
- Order of evaluation when an index or an operand contains a function call: same order as the vendor compiler
  (`V2_NO_LIGNE_APPEL_DABORD`, `V2_NO_VALEUR_DEUX_APPELS_DABORD`, `V2_NO_INDEX_APPEL_TYPE_COMMUN`,
  `V2_NO_DEUX_CASTS_POIDS_APPELS`).
- `(u16)(u32)symbol` compared or stored could use the wrong half of the address (`V2_NO_CMP_MOITIE_BASSE_CHAINE`,
  `V2_NO_TRONQUER_HORS_CHAINE`).
- A shifted 8-bit constant (`200 << n`, `(u8)0x45 << n`) used in an arm of `? :`, or combined with a byte
  (`w = (3 << (n & 7)) + b`, seven operators), was cut to 8 bits. It is now computed as an `int`; when the result
  goes to a byte, the whole computation stays in a byte (`V2_NO_TERNAIRE_DECALAGE_LITTERAL`,
  `V2_NO_ARBRE_LITTERAL_DECALE`).
- `(u32)((u16)K1 * (u16)k2) >> n` with two values known at build time shifted the 32 bits of the product instead
  of its 16 bits (`V2_NO_PRODUIT_CONSTANT_DECALE`).
- `(u16)a * (u16)((u8)b * (u8)c)`: a factor that is itself a product of two bytes was cut to its low byte. Its
  16 bits are now used (`V2_NO_MUL_OCTET_PRODUIT`).
- `r = ((u8)v >= 0x80000000UL) || f();`: a byte compared with a constant that does not fit in a byte could be
  compared with the low byte of the constant, so the test was always true. A constant left side of `&&` / `||` is
  now decided at build time (`V2_NO_LOGIQUE_GAUCHE_CONSTANTE`, `V2_NO_CMP_BRANCHE_OCTET_CASE`).
- A 32-bit comparison could take, as a work register, a register still holding the result of a shift
  (`V2_NO_LIBRE_ICI_DETOUR`).
- The address of an array shared by several accesses could be overwritten by the index of another array when
  registers were scarce (`V2_NO_ALU_IMM_X_RECOPIE_TRANSFORMEE`).
- In `t[f()] - g()` and similar arithmetic or shifts, `g()` is now called first when `t` has 16-bit
  elements (or 8-bit elements and `g()` is a direct call under arithmetic), as the vendor compiler does; with
  32-bit elements `f()` stays first (`V2_NO_INDEX_APPEL_ETROIT`).
- `(u16)(0 + *p32)`: a 32-bit value read through a pointer and kept in a register also had a stack slot
  that was never written; the next copy read the empty slot (`V2_NO_DEREF_ACC_CASE`).
- `(u32)x - (u32)x` with `x` on the stack put the 0 in `XHL` while the result lived in `XWA`
  (`V2_NO_PLI_XX_DEST_ALLOUEE`).
- `(u8)((long)K) << n` (a constant cast to a wide type, then to a byte, then shifted) is shifted as an `int`,
  like the vendor compiler; it was cut to 8 bits (`V2_NO_CAST_LARGE_LITTERAL`).
- `x32 | *p` / `x32 ^ *p` (a 32-bit value combined with memory) cleared the high half of `x32` when it was held
  in a 32-bit register allocated under its 16-bit name (`extz XHL`) (`V2_NO_ALU_MEM_SOURCE32`).
- `t[f0() & 3] = f1()` (a call on both sides of `=`): the destination's call now runs first, like the vendor
  compiler; NgpCraft called `f1` first, which changed the result when the two calls share state
  (`V2_NO_DEST_APPEL_DABORD_EGAL`).
- `(u8)a * (u8)(v ^ 128)` with `v` a local that holds a constant: the vendor compiler folds the factor and
  shifts in 8 bits (the product is truncated); NgpCraft now does the same instead of a 16-bit `mul`
  (`V2_NO_PRODUIT_P2_VIA_OPERATION`).
- `(u16)((c ? *p : 0) >> fa()) >> fb()`: when the left side's weight was unknown, `fa` was called first; the
  vendor compiler calls `fb` first, and NgpCraft now does too (`V2_NO_POIDS_INCONNU_APPEL`).
- A byte divisor moved out of the way of the dividend could land in a register that still held a live value
  (`x - (… / ((u8)*p | 1) ? … : …)` lost `x`); it now goes to IX/IY/IZ or the next allocation attempt
  (`V2_NO_DIVISEUR_SCRATCH_HABITE`).
- A module global in RAM accessed at a constant offset (`tab[1] = x` with `static T tab[8]`) was written as
  `(sym + k:16)`. The vendor assembler binds `:16` to the last term and the vendor linker then drops `k`, so a
  project assembled with the vendor tools wrote every element to `tab[0]`. NgpCraft now writes `((sym + k):16)`,
  which both assemblers read the same way (`V2_NO_ABS16_PARENTHESE`).
- A conditional whose arm is an unsuffixed constant from 32768 to 65535 (`c ? 0x8304 : 0x8800`, `c ? s16 : 40000`)
  had type `int`, so widening it to 32 bits sign-extended it (0xFFFF8800). In C a hexadecimal constant there is
  `unsigned int` and a decimal one `long`; NgpCraft now follows that, like the vendor compiler
  (`V2_NO_TERNAIRE_LITTERAL_HORS_INT`).
- An address computed with 16-bit integers and cast to a pointer (`*(u16 *)(0x9000 + c * 2)`) was computed on
  32 bits, without the wrap at 65536 that `unsigned int` arithmetic has. It is now computed on 16 bits and then
  extended, like the vendor compiler (`V2_NO_CAST_PTR_ARITH_16`).
- A 32-bit value kept on the stack and copied after a call (`f0(…, a || t[i]) >> (f2() & 31)`) was copied from
  the register it had been computed in, which the call had overwritten; it is now read back from its stack slot
  (`V2_NO_SPILL_COPIE4_PREUVE`).
- A 16-bit index computed in a register and added to an address (`t[(sc >> n) & 3] = ...`) was used with
  the stale high half of its 32-bit register, so the byte was written at a random address. The index is now
  extended before the 32-bit addition, like the vendor compiler (`V2_NO_INDEX16_X_ETENDU`).
- Assigning a 32-bit parameter inside a loop (`for (i = 0; i < 4; i++) a1 = 0;` with `a1` a `long`
  parameter) went through a register that held the loop counter: the loop never ended. A free register is now
  used (`V2_NO_PARAM_ECRIT32_SANS_WA`).
- `*p = c ? (u8)f() - 0 : 0x80000000UL` (a conditional whose result is kept on the stack, one arm widened from a
  byte) never stored the widened arm: the other arm's value was used. This worked in December and broke later
  (`V2_NO_ELARGI_CASE_JOINTURE`).
- **`IZ` not saved.** Some address computations used `XIZ` as a scratch register without saving it, so a caller
  that kept a value in `IZ` (a loop counter) lost it after the call. Found by a random program that read a
  table far out of bounds; present since at least 2026-12-17 (`V2_NO_SAUVE_IZ_ECRIT`).

### Programs that were refused and now build
- An address built with `&`, `|` or `^` from two 32-bit values (`*(u16 *)((aY & ~0x3FFUL) | (u16)x)`, the fast
  scanline of a mode 7 demo) was refused (`V2_NO_LOGIQUE_HORS_PTR`).
- A constant shift takes the type of its left operand, as in the vendor compiler: `(long)7 >> (0x80000000UL & 31)`
  was refused (`V2_NO_PLIE_DECALAGE_GAUCHE`).
- A long sum of constants no longer takes exponential time to compile (`V2_NO_MEMO_CONSTANTES`).

### Faster code
- **Small functions are inlined** when they are called from the same file and the result is estimated to be faster
  without growing much; calls inside loops come first (`V2_NO_INTEGRATION=1`, or a list of function names).
- Mode 7 inner loop: ideas taken from the LLVM backend for the NGPC by Thor (`sodthor/ngpcdev`). Once his fast
  mode 7 scanline builds (see above), its per-pixel cost went from 207 to 126.5 cycles (vendor compiler: 193):
  - `x >> 16` whose upper half is not read afterwards is one move from the upper half of a register
    (`ld HL,QDE`) instead of a 16-step shift (`V2_NO_HAUT16_PAR_Q`);
  - `and`/`or`/`xor` of a 32-bit register with a constant that leaves its upper word unchanged is done on 16 bits
    (`V2_NO_ALU32_MOT_BAS`); `x32 | (u16)y` is a 16-bit `or` without zero extension (`V2_NO_OR_EXTZ_16`);
  - the second byte of a value is read from the high half of its register (`ld A,H`) instead of shifting it down
    (`V2_NO_OCTET_HAUT_PAR_H`);
  - a 32-bit accumulator stays in a register inside tight loops instead of going to the stack at each step
    (`V2_NO_MORT_PAR_REDEF`, `V2_NO_SUIVRE_LOCALE_PROMUE`, `V2_NO_LOCALE_FROIDE_EN_PILE`);
  - `sll 1,R` is `add R,R` when the flags are not read (`V2_NO_DECALE1_PAR_ADD`);
  - a load followed by an operation on the loaded value is one instruction, `or HL,(XWA)`, `cp A,(XHL)`
    (`V2_NO_LECTURE_FUSIONNEE`);
  - a register copy used only to form an address is removed (`V2_NO_COPIE_AVANT_ADRESSE`);
  - a byte is stored straight from the register that holds it (`ld (XBC+1),L`) instead of going through `A`
    (`V2_NO_OCTET_RANGE_DIRECT`);
  - a stack slot read again while its value is still in a register becomes a register copy, or nothing
    (`V2_NO_CASE_DEJA_EN_REGISTRE`).
- `(s32)a * (s32)b` with two 16-bit values uses the CPU's 16 x 16 multiplication in place: no library call
  (`V2_NO_AIDE_MUL_16X16`, `V2_NO_MUL_16X16_SUR_PLACE`).
- An index used by several arrays in a row (`x[k]`, `y[k]`, `z[k]`) is scaled once (`V2_NO_INDICE_COMMUN`).
- A sign or zero extension whose high half is never read is removed (`V2_NO_EXT_HAUT_MORT`).
- The count of a shift by a byte variable (`w >> (n & 7)`, `1 << (7 - n)`) stays in a byte instead of being
  widened to an `int` first, like the vendor compiler (`V2_NO_COMPTE_OCTET_NATUREL`).
- A copy of an address into the register of an addressing chain (needed by some functions to compile at all)
  is only used when no other way works: the per-pixel loop of a mode 7 demo no longer stores and reloads a
  value on the stack at each pixel (`V2_NO_COPIE_CHAINE_EN_REPLI`).
- A value kept across inline assembly (`__asm("swi 1")`) can stay in the upper half of `XIZ` instead of the
  stack, as the vendor compiler does; the line must not name a 32-bit register, `IX`/`IY`/`IZ` or `SP`, jump, push
  or pop (`V2_NO_SLOTS_Q_ASM_OPAQUE`).
- `++R32(addr)` (32-bit at a constant address) is `ld XWA,1 ; add (addr),XWA` when `XWA` is free
  (`V2_NO_CONST_ADR_U32_XWA`).
- A byte copied into `IZ` from `IX`/`IY` no longer makes `XIX`/`XIY` live across a call when the upper byte of
  `IZ` is never read (`V2_NO_COPIE_OCTET_HAUT_MORT`).
- A jump to a label that holds only another jump goes straight to the final target (`V2_NO_SAUT_VERS_SAUT`).
- A value copied to another register, computed there and copied back (`ld HL,WA ; add HL,WA ; ld WA,HL`) is
  computed in place: `*(u16 *)(0x9000 + c * 2)` is now the vendor compiler's code (`V2_NO_ALLER_RETOUR_COPIE`).
- Superoptimizer (after Bansal & Aiken, *Automatic generation of peephole superoptimizers*, ASPLOS 2006): short
  instruction sequences were collected from the assembly of 862 game modules, shorter equivalents were searched
  and checked in the emulator's CPU core, then generalized to other registers. The 143 rules found are applied
  at compile time when the registers and flags they drop are not read afterwards, e.g. `ld A,(XSP+4) ; ld C,A`
  is `ld BC,(XSP+4)`, `ld C,(g) ; add C,L ; ld (g),C` is `add (g),L` (`V2_NO_REGLES_SUPEROPT`).
- A register load whose value is never read is removed (`V2_NO_ECRITURE_MORTE`).
  Together: 1.05 % less code over the 862 modules, no module larger.

### Known differences with the vendor compiler (NgpCraft gives the C result)
- `x = x | a; x = x;` on an array element: the vendor compiler removes both statements; NgpCraft keeps the `|`.
- `(u16)((u16)s8 * (u16)K)` with a constant `K` above 0xFFFF: the vendor compiler may fold the product without the
  casts and store a value wider than 16 bits; NgpCraft gives the 16-bit C product.
- `(u16)s8 * (u16)u8` (a signed and an unsigned byte, each widened): the vendor compiler multiplies the two
  bytes unsigned (`mul WA,r8`) without sign-extending the signed one; NgpCraft gives the C product. The same
  holds for `(u16)s8 * (u16)s8`.
- `256 & (1 ? (s8)-1 : u8v)` and `(1 ? (u8)255 + (u8)255 : s8v) << n`: when the condition is a constant, the
  vendor compiler keeps the chosen arm as an unsigned byte (255, 254); NgpCraft gives the C values (-1, 510).
- `(u32)(1 - x) <= 0u`: the vendor compiler tests the flags of the subtraction (that is, `1 <= x`); NgpCraft
  tests `1 - x == 0`, the C result.

## v0.2.2 — 2026-12-20

Compiler and assembler fixes, and one speed improvement. The linker and the library are unchanged.
Every fix below comes with a small test program in `tests/regression/`; each one has its own
`V2_NO_...` switch (see *Debug switches* in the README).

### Byte arithmetic follows the vendor compiler
NgpCraft now computes `char` expressions the way the vendor compiler does in its default mode: an operation
on two bytes is done on 8 bits, without the integer promotion of ANSI C (vendor manual § 3.12.1). Code
written and tested with the vendor toolchain behaves the same. Code that needs the ANSI result should cast
an operand (`(u16)a + b`); the new warning below points out the places where it matters.

- `signed char op unsigned char` (two byte variables of different signedness) is computed as an
  `unsigned char`, and so are `&` and `|` of a `signed char` with an `unsigned char`.
- A `signed char` combined with a literal between 128 and 255 (`sa + 200`, `sa & 255`) is computed as an
  `unsigned char`; an `unsigned char` combined with a negative literal stays a byte; a shifted constant
  (`b & (1 << 3)`) is an `int`.
- A shift of a `signed char` inside a mixed operation (`(sa << 6) % (b | 1)`) is done on the
  `signed char`, then converted.
- `s16 f(u8 x, s8 y) { return x + y; }` (a byte sum returned through a wider type) is computed on 8 bits,
  then widened.
- A byte compared with a constant: when the constant is a "byte constant" (0 to 255, -1 to -127, a character
  constant or a constant cast to a byte) outside the range of the byte's type, the comparison is done on
  `unsigned char` (`sa > 200` is true for `sa = -1`, `a == -1` is true for `a = 255`, `while (sa != 200) sa++`
  stops). Otherwise the comparison is decided from the 8-bit range, also for a byte computation: `a + b > 255`
  and `a - b < 0` (with `a`, `b` unsigned char) are never true. This holds in `if`, loops, `&&`/`||`/`!` and
  `? :`. NgpCraft used to decide such comparisons as in ANSI C (the `if` body was removed, or the loop never
  ended).
- A character constant from `'\x80'` to `'\xff'` is negative (`char` is signed): `'\xff'` is -1, so
  `r16 = '\xff'` stores 0xFFFF and `sa == '\xff'` is true for `sa = -1`.
- In a `switch` on a byte, each `case` value is converted to the byte's type (`case 256` on an
  `unsigned char` is `case 0`, `case 200` on a `signed char` is `case -56`). Two cases that become equal are
  refused, like the vendor compiler (`Duplicate case in switch`).

### New: warning on byte overflow
- The compiler prints a warning when an 8-bit `+`, `-`, `*` or `<<` of bytes is stored or used as a 16-bit
  value (`u16 y = x << 4;`, `r16 = a + b;`). The result is the vendor compiler's (computed on 8 bits); the
  warning only points out that the high byte is lost — cast an operand to keep it. `V2_AVERT_OCTETS=tout`
  also reports intermediate results; `V2_NO_AVERT_OCTETS=1` turns the warning off.

### Wrong code fixed
- A pointer converted to a 32-bit integer (`(unsigned long)p`, `(unsigned long)(p + 1)`, a pointer argument)
  kept only its low 16 bits: a pointer to cartridge ROM (0x2xxxxx) became wrong. All 32 bits are now copied
  (`V2_NO_PTR_U32_ENTIER`).
- A local byte pointer that advances by itself in a loop (`q = gp; q += w;`) was loaded into one register while
  its address chain advanced in another, never loaded (`V2_NO_LOCAL_PTR_CHAINE`); and an unsigned 16-bit step
  (`q += w`, `q[w]` with `w` ≥ 0x8000) was added with its sign, moving the pointer backwards. It is now
  zero-extended first (`V2_NO_AVANCE_U16_NON_SIGNE`).
- A 32-bit local initialised or assigned from a narrower named variable (`long t = v16;`, `t = x;` with a
  `signed char` parameter, a `static short`) was read as 32 bits at the address of the small variable: its
  neighbours became the high half. It is now loaded at its own width and extended (`V2_NO_PROMO_DR_X`, integers
  only); and `R = t + RS[0]` with `t` in a 32-bit register added a register that was never loaded
  (`V2_NO_DEREF_ACC_A2_CHARGE`).
- `g16 -= s8v`, `u16v += s8v` (named 8-bit variable: global, static or parameter) read 16 bits at the byte's
  address (`V2_NO_COMPOSE_SRC_OCTET`); an 8-bit parameter loaded into a 16-bit register (`g16 &= x`, `|=`, `^=`)
  did the same (`V2_NO_PARAM_OCTET_R16`). Both are now loaded as a byte and extended.
- A block copy that has to save `XIX`/`XIY`/`XBC` first (`u8 t[4] = {…}` in a loop, `cur = st->table[i]`) did
  not count those pushes in the address of the local: the copy overwrote the saved registers and the local was
  never initialised; `ngpc_seq_update` in the optional `ngpc_seq` module was affected
  (`V2_NO_BLOC_PUSH_DECALE`).

Programs that were refused (compound shifts)
- A compound shift by a variable count (`g16 <<= n`, `g32 >>= n`, `t16[i] >>= n`, `p->c >>= n`, a local, a
  parameter) was refused ("quad op non géré: <<="). It now compiles; through an indexed address that uses `WA`,
  the address is first folded into a free register because the count goes through `A`
  (`V2_NO_DECALAGE_COMPOSE_VARIABLE`).

Indexed addresses and register pressure
- An array base loaded for an indexed access (`(XBC+WA)`) could be overwritten by a value computed
  between the load and the access, or by the result of the access itself (`xor C,(XBC+WA)`), or be
  placed in a register still holding another live address. The base is now moved or saved around the
  access in these cases, and saving it no longer overwrites a result that lands in the saved register.
- The index register of such an access could overwrite a live 32-bit value or a live address held in
  the same register; it is now saved around the access, or the address is computed up front.
- A pointer moved out of `XWA` before a multiplication was moved only on one side of a `?:`; it is now
  moved where the pointer is defined, so every later path sees it.
- A 32-bit value stored into an indexed array element no longer uses `XDE` blindly as a scratch register
  (it could hold a loop counter); a 32-bit constant stored to a global no longer uses `XWA` blindly.
- A 32-bit sum assigned to a register by the allocator but computed in another one is copied back when
  that other register is reused before the sum is read.
- `(unsigned short)(u8 * k)` spilled to the stack kept one byte: the slot is now two bytes and the full
  product is stored.
- A byte value stored into a 16-bit global variable is now extended first (zero- or sign-extended from
  the type of the value); the high byte used to be left as it was.

Structures
- Copying a structure in a loop (`o[n] = init[n]`) could read the wrong source, and a copy followed by
  field writes could leave two unmatched `push` per iteration and crash. Both fixed.
- In a loop that fills an array of structures (`o[n].x = …; o[n].y = …`) with local counters, the address of
  `o[n]`, moved out of `XWA` around a multiplication, could be overwritten by the value of the next byte field:
  later fields were written to the wrong place.

Loops
- Loop rotation (new, see below) could place an empty block so that the last block of a function fell
  through into the next function. Fixed before release.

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
- A product of two bytes stored into a 16-bit value keeps its full 16 bits when the product and the
  destination have the same signedness, like the vendor compiler: `s16 r = sa * sb;` and `(s16)(vy * 6)`
  (with `signed char` operands) were cut to 8 bits (-100 * -7 gave 0xFFBC instead of 0x02BC). When the
  signedness differs (`u16 r = sa * sb;`, `s16 r = a * b;` with `unsigned char`), the product is cut to a byte
  and then extended, as the vendor compiler does.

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
- A 32-bit constant stored at a fixed address (`*(volatile u32 *)0x7F20 = 0x12345678`) wrote the low
  16 bits only.
- `|=`, `&=` and `^=` with a constant on a 16-bit or 32-bit value at a fixed address were done on one
  byte (`*(u16 *)R |= 0x0300` changed nothing); `+=` and `-=` on a 32-bit value at a fixed address were
  done on 16 bits (carry and high half lost). They now use the width of the pointed-to type.
- A 32-bit value read at a fixed address inside a computation (`x - L`, `L >> 4`, `0x10000 - L`, with
  `#define L (*(volatile u32 *)0x7F20)`) was read on 16 bits.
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
- Bit-fields (`struct { u8 x:3; u8 y:5; }`) were ignored by the front end: each field took a whole byte
  or word, with no masking (the BIOS date structure in `library.h` was shifted). They now follow the
  vendor layout (the container is the declared type, filled from the high bit, never padded); a signed
  field is sign-extended, compound assignments and `++`/`--` work on the field only.
- A 32-bit copy of an address already held in a register, into a variable kept on the stack, did not
  write the stack slot; a later subtraction read the stale slot (`(u32)&buf[w - 1] - (u32)buf`).
- A structure passed by value that is not a local variable (a global `f(g)`, `f(*p)`, or the result of a
  call `f(make(j))`) pushed 2 or 4 bytes, or the address of the buffer, while the caller then removed the whole
  structure size from the stack: the stack went out of step. It is now copied in full, like the vendor compiler.
- `ST s = make(j);` copied the address of a temporary buffer into `s`; the function now fills `s` directly.
- A 32-bit local whose address is taken (`f(&c)`) could be kept in a register and never written back; it now
  stays in its stack slot.
- Several 32-bit values were combined on 16 bits only: a 32-bit value read from the stack then added, a byte
  field of a local structure read on 4 bytes, and a sum followed by `+=` that read a stale register.
- `x & ~0x40` on a byte is computed on the byte, like the vendor compiler.
- `R += *q` with a 32-bit global `R` and a pointer to a byte or 16-bit value added only 16 bits (carry lost).
- A 32-bit sum or difference involving a 32-bit field of a local structure (`t = s.a + x`), with the result
  kept on the stack, was computed on 16 bits.
- In functions where every register bank was in use, a 32-bit accumulator or a 32-bit shift could reuse a
  register still holding another live value (a term of a sum, or a destination address).

- A 16-bit computation whose result is a pointer or a 32-bit value, kept on the stack because registers ran
  out (`*(u16 *)(0x9800 + (j * 32 + i) * 2) = …` in a busy loop), stored only the low 16 bits; the high half
  read back was garbage. The result is now extended to 32 bits before it is stored.
- A byte read from a table and stored as 16 bits at a fixed address (`*(u16 *)A = counts[m]`, `counts` an
  array of bytes) read 2 bytes instead of one.
- `*(u32 *)A = *p` with `p` a pointer to a byte cleared the register holding `p` before reading through it
  (the byte was read at address 0).
- `fn = c ? table[i] : (Kernel)addr` with function pointers gave the conditional the type `int`: the
  function pointer was cut to 16 bits.
- An address built from a constant base (`0x9000 + (plane << 11) + …`) could be computed in a register
  still holding another live value, which was lost.
- `x | ((u32)y << 8)` with a 16-bit `x` was computed on 16 bits: the high bits of the shifted value were
  lost. Same for `&` and `^`.

- Several sizes computed from pairs of addresses in a row (`sizes[n] = (u16)((u32)end - (u32)start)`) could
  all read the same address: the base address of the second one was not kept in a register (result 0).
- A base address kept in `XWA` while `XWA` was also needed for an index was saved, but the index was read
  from the saved base (`row[1 + i]` was written at the wrong place).
- A comparison of a 16-bit or 32-bit constant with a `signed char` expression
  (`(unsigned long)128 < (signed char)(g ? a : 0)`, `(unsigned short)255 < (signed char)(b1 + b2)`) was
  decided from the 8-bit range and folded to false; it is now computed on 16 or 32 bits.
- A multiplication reading its operand from memory could overwrite the address register before the read
  (`mul XWA,(XWA)` after `ld WA,DE`).
- `long v; v /= -7` divided by a wrong 16-bit value (the instruction was also refused by the assembler).
- A function whose last block jumped to a shared exit could lose that jump and run into the next function.
- A product with a 32-bit constant on the left (`0x12345678L * s`) used only the low 16 bits of the constant.

- An index of 4 bytes (`t[((u32)x >> 16) + k]`) was cut to 16 bits.
- `(u8 *)(p + y)` with `p` a pointer to a wider type (and `(u8 *)((u16 *)0xA000 + y)`) added `y` without
  multiplying it by the size of the element: the address was half (or a quarter) of the right one.
- `(unsigned char)(i + 64u)` used as an array index (`t[(u8)((u16)phase + 64u)]`) was not reduced to a byte when
  the sum was computed in the address register: the index could reach 319 and read outside the table. Same for
  any 16-bit value copied into a byte that feeds an address (`V2_NO_RETRECIT_16_VERS_8`).
- An integer constant greater than 0xFFFF written without `L` (`70000`, `65536u`) is now a `long` /
  `unsigned long`, like the vendor compiler. It was kept as a 16-bit `int`: `pad * 65536u` was 0, and a flash
  address such as `0x3FA000` built that way became `0xFFFFA000` (a save never found).
- `s8v op 5u` (a `signed char` with a `u`-suffixed constant that fits in a byte) is computed as an
  `unsigned char`, like the vendor compiler.
- The literal `-128` is an `int` in an expression (`-128 - j * 32`), like the vendor compiler; it was kept as a
  byte. Literals from -1 to -127 stay bytes.
- `c ? a[i] : b[i]` where `a` and `b` are arrays of pointers was given the type of the function's return value:
  a pointer to ROM could be cut to one byte.
- A pointer returned by a function and used in a cast expression (`(const u16 *)f(0) + t`) was copied on 16 bits.
- A function with a stack frame or saved registers that returns early from a condition whose two outcomes are
  both "return" (`if (x) return; else return;` after inlining) returned without restoring the stack (crash).
- `while (p->next) p = p->next;` could read the old `p` again (the register still believed to hold it was
  stale): the loop never advanced.
- `b = &pool->items[idx];` right after a function call wrote the following `b->field = …` into `pool` itself.
- `p->a[p->w]` (an element of a narrow array indexed by a field of the same structure, widened to 32 bits)
  overwrote the base address before the second read.
- `(u32)a << 8 | b` with `b` a byte local kept on the stack read 3 bytes after `b`; `r += v16` with a 32-bit
  `r` on the stack read 4 bytes of a 2-byte slot.
- `lo | (u16)hi << 8` with `lo` held in a 16-bit register kept a stale high byte.
- `lo = s[k * 2]; hi = s[k * 2 + 1];` in a loop: the pointer `s` was destroyed by the extension of the index.
- `t[e->obj >> 3]`: the shifted byte was widened from a register that had never been written.
- About fifteen other cases where a register still in use (an address being built, the result of a
  conditional, a comparison operand, a value returned by a call that has to survive the next call) was
  overwritten by the code of the next operation. They were found by comparing programs against the vendor
  compiler, most of them with random test programs.
- A chain of `if` blocks whose last block was empty could fall into the code of the next branch.
- The variables in RAM (`.bss`) are placed in the order of their first appearance in the file, like the
  vendor compiler: a program linked with the same map gets the same RAM addresses.

- A comparison with a byte computed from constants that overflows the byte (`x < (u8)((u8)0 - (u8)2)`)
  now uses the unoverflowed value, as the vendor compiler does (`(s8)0 < …` is false, `sv < …` compares
  `sv` with -2) (`V2_NO_CMP_OCTET_CALCULE_NON_TRONQUE`).
- A 32-bit shift by a constant whose result is kept on the stack, in a function where every register is in
  use, overwrote the register holding another live value (`(h << 5) ^ (h >> 27)` gave `0`). The register is
  now saved around the shift (`V2_NO_DECALAGE_U32_ABRI_CASE`). This mostly affected very large functions.
- A 32-bit copy in a branch of `? :` used a register that still held the address of the assignment
  (`t[i] = c ? a : t2[j]` stored at the wrong address) (`V2_NO_U32X_CHAINE_TENUE`).
- About twenty other cases, found with random test programs, where a register still in use (an address
  kept for a later store, a 32-bit operand, the base of a division moved to the stack) was overwritten or
  read before it was written.
- A byte compared with a `short` constant that is not a byte constant and lies outside the byte's range
  (`(short)0xffffffffUL > (u8)x`) is compared as an `int`, like the vendor compiler
  (`V2_NO_CMP_INT_HORS_DOMAINE_OCTET`).
- In `a OP b` where both sides call functions, a `? :` with calls in a branch is weighed by its heaviest
  branch, as the vendor compiler does, to decide which side is evaluated first: the calls now run in the
  same order (`V2_NO_POIDS_BRAS_APPEL_MAX`).
- `(u8)f() != (s8)g()` (a byte comparison or `+ & | ^ *` of an unsigned and a signed byte, both with calls):
  the calls now run in the vendor compiler's order (`g` first) (`V2_NO_MIXTE_ORDRE_ORIGINE`).
- A 32-bit local promoted to `XIX`/`XIY`/`XIZ` while another short-lived value used the low half of the same
  register was overwritten (`V2_NO_PROMO_HORS_INDEX_HABITE`).
- `p + i` (16-bit index) with the base already in `XWA` widened the index in `WA` and lost the base
  (`ld XWA,_tbl ; ld WA,IX ; exts XWA ; add XWA,XWA`) (`V2_NO_PTR_ADD_INDEX_BASE_XWA`).
- `(u8)(3 || g) * (u8)(a * b)` (a constant `||` or `&&` before a computed byte value) now gives the vendor
  compiler's result (`V2_NO_CONST_LOGIQUE_COMMUTE`).
- `(u32)t[k] - g32` with the result allocated to a 32-bit register subtracted the register from itself (always
  0) (`V2_NO_ALU_DEREF_32_EVITE_X`).
- A table address loaded into the register of a parameter that is still read later in the function
  (`if (c) t[i] = u[j]; … = a2;`) destroyed the parameter (`V2_NO_ADDR_PARAM_PROMU`).
- A byte division feeding an address, in a function where every register is in use, put the divisor in the
  register holding a pointer read just after (`*p % (t[k] / (b | 1) | 1)`); it now uses `IX`/`IY`/`IZ`
  (`V2_NO_DIVISEUR_SCRATCH_CHAINE`).
- Seven other cases, found with random test programs, where a register still in use (an address kept for a
  later store, a 32-bit value, a stack slot reused too early) was overwritten (`V2_NO_ABRI_DEST_DEMENAGE`,
  `V2_NO_ALU_IMM_X_RECOPIE_ABRI`, `V2_NO_U32X_CASE_LIBRE_IXY`, `V2_NO_U32X_CASE_ABRI_PILE`,
  `V2_NO_ACC_U32_ECHANGE_COMMUTATIF`, `V2_NO_MUL_ELARGI_CASE_REDONNEE`).

### Programs that were refused and now build
- An editor project template of the companion game editor (`scene_actors.c`) was refused with
  `add WA,XWA` since the previous update; it builds again (`V2_NO_COMPOSE_GLOBALE_SRC_CHAINE`).
- `u32 k; k += *p;` with `p` pointing to a byte or a 16-bit value (refused by the assembler).
- The difference of two 32-bit fields of a local structure (`s.c - s.a`).
- 32-bit helper calls, shifts and address computations in functions where every 32-bit register is
  in use (the register allocator previously gave up).
- A global structure initialized with strings (`const T s = { "NAME", … }`): the strings were
  never emitted (link error).
- A local array of string pointers (`char *t[3] = { "A", "B", "C" }`), and pointer initializers
  written with a cast (`(void *)table`).
- `*(p + k) *= m` through a pointer.
- A 32-bit `|` of byte structure fields (`o.x | ((u32)(u8)o.vx << 8) | ((u32)o.y << 16)`) (`or XBC,C`
  refused by the instruction selector).
- A byte multiplied by the constant 1 (`r = b * 1`, `1 * b`).
- Assembler (`.asm` files and `__asm`): an `equ` used before its definition, constant expressions in
  operands (`ld xde,40960+40*16`), `ldl`/`ldw`/`ldb` with a register operand, `jp cc,label`, and
  indented labels. Output bytes checked against the vendor assembler.
- A file-scope variable declared twice in the same file (`u8 g;` then `static u8 g;`) was emitted
  twice (duplicate label refused by the assembler); it is now emitted once, like the vendor compiler.
- A field of a structure placed at a fixed address (`#define S (*(T *)0x7FA0)`, `S.count = 0`), and
  expressions that read a 32-bit value at a fixed address (`L & 0xFF00FF00`, `L + x`, `L / 16`,
  `S.a ^ S.b`).

- A comparison with a 32-bit value at a fixed address (`v = (*(u32 *)A == 0)`).
- `x %= m` and `x /= m` with a divisor that is not a constant.
- Indexing an array of pointers in two dimensions (`t[p][l][i]`, `t` an array of string pointers) inside a
  loop (`add XDE,BC` refused by the assembler).
- `v /= 10u` on an `unsigned long`.
- `g ^= x`, `g &= x` and `g |= x` on a 32-bit global when `x` is held in a register.
- A structure initializer that leaves a pointer field out (the field is set to 0, like the vendor compiler).

- A project whose `.lcf` file uses the vendor linker's syntax (`memory { … }`, `sections { out org=… addr=… : { *(f_code) }
  NAME = expr; }`, code copied to RAM) now links: the linker reads that syntax too (`V2_NO_LCF_TULINK`).
- A jump table of a function placed in another section with `#pragma` stayed in `f_code` (undefined label).
- `ld (sym),ix` / `lda xde,sym` in assembly with a symbol defined in another file.
- Pointer + 32-bit index when the index is kept on the stack.
- A function whose inverted condition jumps to an exit of a `void` function (undefined label).
- Very large functions (thousands of lines, arrays of structures indexed by a global) that took more than
  40 minutes or were refused; and functions where no 32-bit register is left for an address (the selector now
  retries with one register kept out of the allocator).
- `offsetof` written by hand (`(unsigned short)&(((T *)0)->field)`, also `->tab[k]`) in the initializer of a
  static variable.
- A project whose makefile lists many object files (the variables are now read from `make` in small parts:
  the Windows command line limit made the build fall back to a reader that missed `$(wildcard)`).
- A variable that is used without being declared is now an error, like the vendor compiler (it was silently
  treated as `extern`). Calling an undeclared function is still allowed (C89). A missing `#include` and an
  active `#error` now stop the build.

### Faster code
- Loops are laid out body-first, so each iteration takes one jump instead of two.
- `(attr & (3u << 3)) == (u8)X` and `d = (u8)(x | (3 << 3))` on bytes are done on 8 bits again when the
  high byte of the result is not used afterwards (no `extz` before the `and`/`or`/`xor`).
- An interrupt handler that calls a function only on some paths (e.g. a `switch` on the raster line where
  only a few cases call `MoveSprite`) saves the full register set only on those paths; the common path saves
  only what it uses. A raster interrupt measured at 138 → 74 cycles per call.
- A condition that mixes `&&` and `||` in an `if` (`if ((x1 < 0 || y1 < 0) && (x2 < 0 || y2 < 0))`) is compiled
  as a chain of jumps, like the vendor compiler, instead of computing a 0/1 value first and testing it.
- The same holds for the condition of a `while`, `for` or `do … while` loop that uses `&&` and `||`
  (mixed, or a chain of `||`, or a chain of `&&` whose operands are not all comparisons): the test is
  placed after the body and jumps back while the condition holds, like the vendor compiler, instead of
  computing a 0/1 value twice per loop (switches `V2_NO_BOUCLE_CC_MIXTE`, `V2_NO_BOUCLE_CC_PURE`). A negated
  operand (`i < 28u && !(*o & 0x18u)`) is tested directly (`and C,0x18 ; j eq`) instead of being turned into a 0/1
  value at each iteration (`V2_NO_BOUCLE_CC_NON`).
- A byte widened to 16 bits (`extz`/`exts`) whose upper byte is never read afterwards is no longer widened
  (`V2_NO_EXTENSION_MORTE`).
- The address of a constant element of a global array, later indexed (`&tab[2]` used as the base of a 2-D
  array), is loaded in one instruction, `lda XBC,_tab + 0x2`, like the vendor compiler, instead of
  `ld XBC,_tab ; add XBC,0x2` (`V2_NO_SYM_PLUS_K`).
- The constants of a 16-bit index sum are merged, like the vendor compiler (`2u + g * 64u + 0x16` is computed as
  `g * 64u + 24u`), one instruction less per access (`V2_NO_PLI_CONSTANTES_SOMME`). Sums that involve a byte
  value are left as written, since they follow the 8-bit rules above.
- Optional (`V2_IZ_POIDS=1`): the register kept across function calls (`IZ`) goes to the value used most
  inside loops (for example the error term of a line-drawing loop) instead of the first one met, such as a
  parameter that is only passed on. Measured on a line-drawing routine: 750 → 680 cycles per call; a
  gear-drawing routine 9 109 → 8 676. It is off by default because it can make some functions use more
  stack (a game with a very small stack margin overflowed it).
- A value can live in the upper half of the register kept across calls (`QIZ`), with stack operations such
  as `e -= dy` done through a free register.
- `mul XWA,(mem)` is used inside loops instead of loading the operand first; dead 16-bit copies,
  repeated 32-bit extensions and `j cc,L … L: ret` (now `ret cc`) are removed; `%` and `/` by a power of
  two on an unsigned parameter or local use `and`/`srl`.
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
- Stack stores that are never read back on any path (a value written to its slot and overwritten, or
  dropped, before any read) are removed, and the stack frame shrinks accordingly.

- `(u16)(v / d)` and `v % d` with a 32-bit `v` and a 16-bit `d` are done with two hardware `div`
  instructions (long division) instead of a call to the 32-bit divide routine. Each `div` stays in the range
  where the console's divider is exact (one single `div`, as the vendor compiler emits it, gives a wrong
  quotient on the console when the high half of `v` is 2·`d` or more).
- A global variable defined in the module and placed in RAM is accessed with a 16-bit absolute address
  (`(sym:16)`): one byte and one state less per access. The linker refuses the build if such an address does
  not fit in 16 bits. `V2_NO_GLOBALES_ABS16=1` turns it off.

- An array or structure used through a global pointer or a global array several times in a function is
  addressed from one base kept in a register (`lda XDE,_sym ; (XDE+k)`) instead of a 32-bit address in every
  instruction; a base is not kept that way when it would make the stack frame grow.
- `extern` RAM variables that are not `const` use 16-bit absolute addresses too.
- `(T *)((u8 *)g + k)` with a constant `k` is one address (`lda X,_g + k`).
- Shorter address forms: `lda XR,XR+k` when the flags are not needed, `(XR+k)` folded into the access, an
  index kept in 16 bits, `lda xr,XDE+BC` directly.
- A `for` loop whose bounds are constants skips the entry test; unreachable code is removed; a 32-bit product
  by `(2^p ± 1) · 2^k` is done with shifts and adds without saving the helper registers.
- Compilation of very large functions is much faster.

### Tools
- Two builds or test benches running at the same time on Windows no longer fail with "permission denied"
  on the shared compilation cache (a cache file being replaced could not be read, and the other way
  round). The random test bench (`fuzz.py`) now builds each program in its own folder.
- The execution benches run the test program with interrupts enabled, so the vertical-blank handler feeds the
  watchdog during a long computation (the emulator now models the watchdog, like the console: a long
  computation with interrupts disabled ended in the BIOS).
- The execution bench links the NgpCraft library on the NgpCraft side, so test programs that use the 32-bit
  multiply and divide routines are now compared too (they used to fail at link time and were skipped).

### Known issues
- A product of two bytes (or of a byte and a constant) that exceeds 255 and is stored into a 16-bit value
  inside a loop is a grey area: the vendor compiler at `-O3` sometimes keeps the 16-bit result (when it turns
  the loop counter into a running sum) and sometimes keeps only 8 bits, depending on details of the code (a
  call in the loop, a constant or variable bound, a cast, an array element or a plain variable). NgpCraft
  follows the vendor rule outside such loops (the 16-bit result is kept when the product and the destination
  have the same signedness) and does not imitate the loop case. The byte-overflow warning points these places
  out; cast an operand to `(u16)` or `(int)` to get the full value everywhere.
- An element of a 2-D array of pointers read through a third index (`t[p][l][i]`) can still produce an
  instruction the assembler refuses (`add XDE,BC`) in some functions with loops.
- The order in which two function calls are evaluated inside one comparison does not always match
  the vendor compiler (it matters only when both calls have side effects on the same data).
- A few register conflicts are still detected only when a function can be compiled in more than
  one way; when only the last fallback succeeds, the conflict is not caught.
- Bit-fields are laid out as plain bytes/words (each field gets its own storage, no masking); a bit-field
  struct filled by the BIOS (`LeapYear:4; Weekday:4`) is therefore read at the wrong place. Fixed in the next
  release.
- A 32-bit sum that reads a field of a LOCAL struct (`s.a + s.c`) can be computed on 16 bits, or be refused by
  the assembler (`ld HL,XWA`), in some register layouts.

- The random test bench still finds a few old differences with the vendor compiler (about one program in
  twenty, always present in earlier versions); they are being reduced and fixed one by one.
- Some programs take a few more frames than with the vendor compiler during a long loading loop (speed, not
  a wrong result).


#### Found on 2026-12-14 with a versus-fighting engine (about 1,500 lines of C) — to fix
The engine was run tick by tick against the same C compiled on a PC (and against the vendor compiler, which
gives 0 difference). All cases below are still present in the sources of 2026-12-02. Types: `u8`, `u16`, `s32`
are the usual unsigned/signed 8, 16 and 32-bit types; structures are reached through a pointer parameter.

Wrong code, no message (highest priority)
1. **Address of an array element whose index comes from another pointer, in a local initialiser**: the
   address is computed in one register and read from another one that was never loaded.
   `void f(G *g, F *f) { A *a = &g->ai[f->me]; D *d = &f->det[a->cmd - 1]; d->value = a->var; d->life = a->cmd; }`
   → `ld A,(XDE+0x6)` while nothing has set `XDE`.
   Also seen with `F *f = &g->f[s->owner];` used after a few calls: the unset register is saved to the stack
   and reloaded around the calls, which hides it. Copying the index to a local first does not always help;
   passing the element pointer as a parameter does.
2. **Array element store with a shifted byte index**: the index is computed in `L`, then another register is
   widened and used as the address: a write to a random address.
   `void f(G *g, F *v) { g->stop[v->me << 1] = v->stop; }`
   → `sla 1,L / extz BC / extz XBC / add XBC,8 / add XBC,(XSP+4) / ld (XBC),A`.
   Workaround: compute the index and the value into two locals.
3. **Chained assignment of two fields through an array element pointer**: the base of the inner store is never
   loaded.
   `void f(G *g, u8 i) { F *f = &g->f[i]; f->held = f->pressed = 0; }`
   → address in `XWA`, then `ld XDE,XHL / ldw (XDE+2),0`. Workaround: two statements.
4. **32-bit field compared with 0, then added to a large constant**: the constant is lost, the field is added
   to itself.
   `void f(F *f) { if (f->fx >= 0) f->vx = f->fx + 0x1FFFFL; }`
   → `ld XWA,(XBC+4) / cp XWA,0 / ret lt / ld XHL,(XBC+4) / add XHL,XWA`. Workaround: read the field into a
   local first, then `v += 0x1FFFFL`.
5. **32-bit local changed under a condition after a call, then added to a field**: the sum uses `XWA`, which
   the call has destroyed, instead of the register that holds the local.
   `d = y - g->y; if (labs32(d >> 1) > 0x1000) d >>= 1; y = g->y + d;`
   → `ld XHL,(XIY+4) / add XHL,XWA` while `d` is in `XIZ`. Workaround: `g->y += d; y = g->y;`.
6. **`return` lost after a `while` loop nested in an `if`, when the function has a stack frame**: the loop falls
   through into the code after the block.
   `if (r == 3) { f->c = n; if (first(f) == 1) while (again(f) == 1) ; return; } after(f, n);`
   → `j eq,L4` (the loop) is followed directly by the label of `after`. It only shows when the loop body runs
   at least once. Frameless functions get their `ret`. Workaround: move the loop to a small function.
7. **`tab16[j] = p->byte_field` in a large function**: the copy of `p` is in `XWA`, and `A` is overwritten by
   the index before the read (`ld XWA,XHL / ld A,E / extz WA / … / ld E,(XWA+1)`). Not reduced yet: the same line
   alone in a small function is correct (it needs register pressure). Workaround: read the field into a local
   at the top of the function.

Refused by the compiler
8. `s->n_flags = (u8)(((s->flags & 12) << 3) | (s->side & 0x80));` (four `u8` fields of one structure) stops
   with `AttributeError: 'InstrSelector' object has no attribute '_loaded_base'`. Reproduced alone in a
   one-line function. Workaround: build the value in a local, one operation per statement.
9. `isel …: base hors X habité : aucun X-reg libre : Quad(+ …)` in a large function (a `switch` of 45 cases)
   containing `f->vx = f->ax = f->fx = f->vy = f->ay = 0;` on 32-bit fields. Not reduced. Workaround: move that
   line to a small function.
10. `CodegenError: unsupported static initializer element Cast`: a cast inside the initialiser of a static table, met
   in the debug build of the same export (the release build does not contain it). Not reduced.

Suggested guard: cases 1, 2, 3 and 5 are all *reads of a register that nothing has set* (since the function
entry or since the last call). A data-flow pass on the emitted assembly, following registers and stack slots
through the jumps, finds them at build time: on the 2,146 functions of a complete game export it reported only
real defects and one name clash. Such a pass could refuse the function instead of emitting wrong code.

### Known differences with the vendor compiler (NgpCraft gives the C result)
- `sizeof` in an arithmetic expression is treated by the vendor compiler as an 8-bit constant
  (`sizeof(ST) * 100` truncated to 8 bits); NgpCraft keeps the full value.
- A 32-bit field at a 16-bit displacement updated with `+=` (`gp->d += 5`, field at offset 630) loses its high
  half with the vendor compiler; NgpCraft keeps it.
- Inside a loop, the vendor compiler sometimes computes `(u16)(0xBEEF + j)` (stored through a pointer) or
  `(u8)(a32 >> 16)` in an 8-bit register and stores a truncated value; NgpCraft keeps the full value.
- A volatile read whose value is discarded (`(void)REG8(0x8009);`) is removed by the vendor compiler; NgpCraft
  keeps it (it may acknowledge a hardware flag).
- Inside a loop, the vendor compiler may hoist `(unsigned long)(l) >> n` (with `l` a `long`) and then shift
  it arithmetically (`sra`), as if it were signed; NgpCraft shifts it as unsigned.

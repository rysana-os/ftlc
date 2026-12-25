# arm64 Linux

Experimental: a cross compiler, and a compiler that runs on arm64 Linux itself.

- Output: a static ELF executable.
- The output, and the arm64 `ftlc` itself, needs ARMv8.1 (LSE atomics): it does not run on Cortex-A53 or A72
  class chips such as the Raspberry Pi 3 and 4.
- `long double` has `double`'s precision in 16 bytes, not the 128-bit format GCC uses on arm64 Linux.
- Float loops use NEON; no `<arm_neon.h>`.
- No inline asm beyond a few barrier instructions, and no x86 intrinsics.
- `-g` writes the symbol table and the types, but no function or line information yet.
- Plain `char` is unsigned, as with GCC.

# x86-64 Linux

Stable: the main target, the most optimized and the most tested.

- Output: a static ELF executable.
- The default CPU is Haswell (AVX2). `-march=x86-64` targets any x86-64 CPU, `-march=native` this one; AVX-512
  intrinsics compile under every `-march`, so code that uses them runs only on AVX-512 CPUs.
- Inline asm (AT&T syntax) and the `<immintrin.h>` intrinsics up to AVX-512 work. Inline asm takes no x87
  constraints (`t`, `u`).
- `-S`, `-g`, `ftlc run` and `--diff-opt` work. With `-g -O0`, gdb breaks at functions and at `file:line`, `bt`
  shows names and lines, and locals, arguments and class members print; library types such as `std::vector` show
  their raw fields.

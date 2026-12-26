# How FTLC differs from GCC and Clang

FTLC compiles ordinary C23 and C++23 as GCC and Clang do. The differences below are deliberate. A feature FTLC
does not support gives one error (the few noted below throw at run time instead):

    error: FTLC does not support <feature>

## Building

- The output is one executable: static on Linux; on macOS and Windows it links only the system's own libraries.
  No shared libraries; `dlopen` returns null.
- FTLC links only what it compiles: no prebuilt `.o`, `.a` or `.so`. Put a library's sources on the command line.
- `-f` options are a fixed list: an unknown one is an error. `-ffast-math` has no effect.
- On Linux and Windows executables load at a fixed address (no PIE); on Linux the stack and the heap are still
  randomized. `-D_FORTIFY_SOURCE` and `-D_GLIBCXX_ASSERTIONS` have no effect. `-fhardened` turns on heap checks,
  and stack canaries on x86-64; other targets warn and go without canaries.
- Without `-g` an executable has no symbol table and no unwind tables: `nm` and debuggers see no function names.
- No OpenMP, no `--coverage`, no sanitizers except `-fsanitize=undefined`.

## Language

- C is C23 with GNU extensions (`gnu23`) by default. C++ is C++23 (`__cplusplus` is `202302`); `-std=c++26`
  (`202400`) adds contracts (experimental).
- C89 forms (implicit `int`, undeclared functions) are errors with every `-std`; GCC 14 accepts them with
  `-std=gnu89`.
- Modules: only `import std;` and `import std.compat;`.
- No decimal floats, nested functions, `.intel_syntax` or `ms_abi`.
- A function pointer holds a small number, not a code address. Assembly that calls through one, or puts one on a
  new stack as a return address (hand-written fiber switches), crashes. Call the function by name from a
  file-scope `asm` block (`call f`, `jmp f`); an `asm` statement inside a function cannot name it yet.

## Numbers

- Math results can differ from glibc's in the last digit; FTLC's are usually the correctly rounded ones.
- Math functions report errors through the floating-point flags. A few also set `errno`: sin, cos, tan, sincos,
  sinh, cosh, acosh, atanh, log10, erfc, tgamma, lgamma, and their `float` forms but sinf, cosf and sincosf; the
  `long double` forms do not.
- At `-O1` and above the default rounding mode is assumed, and constant operations are folded without raising
  their floating-point flags (`#pragma STDC FENV_ACCESS ON` is ignored).
- `_Float16` and `__bf16` are experimental: computed in `float`, rounded when stored.
- On arm64, macOS and WebAssembly `long double` has `double`'s precision. On Windows it is the 80-bit type of
  x86-64 Linux, in 16 bytes.

## Libraries

- `rand()` is a PCG generator: seeded sequences differ from GCC's. Fast engines: `ftl::pcg32`, `ftl::pcg64`.
- FTLC's own additions (`<ftl/debug.h>`, `<ftl/sha256.h>`, the PCG engines): [library additions](library.md).
- A core of the library needs no `#include`: `std::string`, `std::vector`, `std::function`, `uint32_t`, `size_t` (in C too) compile without their headers, which GCC and Clang reject. The rest (`std::map`, `std::optional` ...) needs its header.
- Seeded `<random>` distributions, `std::shuffle` and `std::sample` print other values than GCC's, also under `-fstrict-std`; the engines (`std::mt19937` ...), `std::seed_seq` and `std::generate_canonical` match.
- `std::sort`, `std::partial_sort`, `std::nth_element` and the heap functions may leave equal elements (`-0.0` and `0.0`, records with equal keys) in another order than GCC, and make a different number of copies and moves.
- The C++17 Bessel functions (`std::cyl_bessel_j`, `std::cyl_neumann`, `std::sph_bessel` ...) are not provided, and `__cpp_lib_math_special_functions` is not defined; a call is a compile error.
- `std::vector<bool>` stores one byte per element.
- `sizeof` of library types differs (`std::string` is 24 bytes).
- `std::regex` is ECMAScript only: a POSIX grammar compiles and throws `std::regex_error` at run time.
  `std::wregex` is an error.
- Locales: only `"C"`, `"POSIX"`, `"C.UTF-8"` and `""`. `std::locale` with another name throws `std::runtime_error`
  at run time; `setlocale` returns null.
- Time zones: `std::chrono` knows only UTC; on Linux `localtime` and `TZ` use the system's zone files.
- No DNS: `getaddrinfo` takes numeric addresses, `localhost` and `/etc/hosts` names.

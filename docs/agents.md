# FTLC for coding agents

## Invoking

```sh
ftlc -o app main.cpp util.cpp   # a static executable, optimized (-O3)
ftlc -O0 -g -o app main.cpp     # a debug build
ftlc run -O0 prog.cpp args...   # compile (skipped if unchanged) and run: options go after run
```

Options use GCC's spelling, so `CC=ftlc CXX=ftlc` works. C defaults to gnu23 (C23 with GNU extensions); C++ is
always C++23. `ftlc` uses the network only for `ftlc upgrade`.

## Diagnostics as data

`--diagnostics-format=json`: one JSON object per line on standard error, with `kind`, `severity`, `file` (`null`
and `line` 0 when no file is involved), `line`, `col` (bytes, from 1), `message`, `notes` and `fixits` (replace
`len` bytes at the place with `text`; `applies`: whether `--fix` makes it); some also have `flag`, `label` (such
as "did you mean") and `help`. `--fix` adds a last line `{"kind":"fix_summary","text":...}`.
See [diagnostics](diagnostics.md#json).

## Exit codes

0 success; 1 errors in the program; 2 a wrong command line; 4 an internal compiler error. Under `ftlc run`, any
code can also be the program's own (128 + n for signal n).

## What breaks generated code

1. No prebuilt libraries: `-lz`, `-lssl` and prebuilt `.o` / `.a` / `.so` are errors. Compile the library's
   sources with the program.
2. `error: FTLC does not support <feature>` (`std::wregex`, OpenMP, shared libraries, `-fsanitize=address`):
   change the code, do not retry with flags. Named locales and POSIX `std::regex` grammars compile and throw at
   run time.
3. An unknown `-f` option is an error: drop it.
4. `rand()`, `<random>` distributions, `sizeof` of library types and `std::vector<bool>` differ from GCC's: do
   not hard-code another compiler's output for them (`std::mt19937` matches; `ftl::pcg32` is faster).
5. Out of memory, a `new` expression throws `std::bad_alloc` only inside a `try` block of the same function, and
   `new T[n]` with a run-time `n` in any function of a file that uses exceptions; elsewhere, and in containers and
   strings, the program stops. `new (std::nothrow)` and `malloc` return null.

More in [how FTLC differs](differences.md). `ftlc --diff-opt prog.c` compares `-O0` and `-O3` runs (a difference
usually means undefined behavior).

FTLC's own library additions: [library.md](library.md).

## Reporting a bug

https://rysana.com/ftlc/issues: `ftlc --version`, the command, and the smallest source that shows it.
More: https://rysana.com/ftlc/agents

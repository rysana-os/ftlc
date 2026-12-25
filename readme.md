# FTLC

FTLC is a fast C23 and C++23 compiler with its own runtime and library.

- Tested against GCC and Clang on tens of millions of programs and real-world projects.
- Zero dependencies; static executables for x86-64 Linux (best support), arm64 Linux, macOS,
  Windows and WebAssembly (WASI).
- Optimizes by default and compiles on all cores, direct to machine code.
- Clear diagnostics with auto-fixes, built-in lints, and JSON form for tools.
- Make it your own: [plugins](docs/plugins.md) fuse into the compiler and run at native speed.
  They can read files, check types, generate code, and add syntax and errors of their own.

## Install

```sh
curl -fsSL https://ftlc.sh | bash
```

This release's binary runs on x86-64 Linux. On other machines, [build from source](docs/build.md).

## More

- Docs: [start here](docs/start-here.md)
- News: [rysana.com/ftlc/news](https://rysana.com/ftlc/news)
- Issues: [rysana.com/ftlc/issues](https://rysana.com/ftlc/issues)

## License

MIT. Programs you compile with FTLC are yours ([LICENSE](LICENSE)).

The FTLC name and logo are trademarks of Rysana, Inc. The license does not cover them: please give a modified
version a different name.

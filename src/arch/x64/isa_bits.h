// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

#pragma once

namespace {

enum IsaBit : u64 {
    Sse2       = 1ull <<  0, Sse3       = 1ull <<  1, Ssse3    = 1ull <<  2, Sse41     = 1ull <<  3,
    Sse42      = 1ull <<  4, Crc32      = 1ull <<  5, Popcnt   = 1ull <<  6, Avx       = 1ull <<  7,
    Avx2       = 1ull <<  8, Fma        = 1ull <<  9, F16c     = 1ull << 10, Bmi       = 1ull << 11,
    Bmi2       = 1ull << 12, Lzcnt      = 1ull << 13, Movbe    = 1ull << 14, Pclmul    = 1ull << 15,
    Aes        = 1ull << 16, Sha        = 1ull << 17, Adx      = 1ull << 18, Rdrnd     = 1ull << 19,
    Rdseed     = 1ull << 20, Xsave      = 1ull << 21, Xsaveopt = 1ull << 22, Xsavec    = 1ull << 23,
    Xsaves     = 1ull << 24, Fsgsbase   = 1ull << 25, Prfchw   = 1ull << 26, Sahf      = 1ull << 27,
    Clflushopt = 1ull << 28, Clwb       = 1ull << 29, Sse4a    = 1ull << 30, Abm       = 1ull << 31,
    Vpclmulqdq = 1ull << 32, Gfni       = 1ull << 33, Vaes     = 1ull << 34, AvxVnni   = 1ull << 35,
    Rdpid      = 1ull << 36, Pku        = 1ull << 37, Movdiri  = 1ull << 38, Movdir64b = 1ull << 39,
    Serialize  = 1ull << 40, Waitpkg    = 1ull << 41, Avx512   = 1ull << 42, Avx512Icl = 1ull << 43,
    Avx512Vnni = 1ull << 44, Avx512Bf16 = 1ull << 45
};

}

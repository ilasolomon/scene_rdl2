// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// GCC's <cpuid.h>, for Microsoft's compiler.

#pragma once

#include <intrin.h>

// Leaf 1, EDX
#define bit_SSE (1u << 25)
#define bit_SSE2 (1u << 26)
// Leaf 1, ECX
#define bit_SSE3 (1u << 0)
#define bit_SSSE3 (1u << 9)
#define bit_FMA (1u << 12)
#define bit_SSE4_1 (1u << 19)
#define bit_SSE4_2 (1u << 20)
#define bit_POPCNT (1u << 23)
#define bit_AVX (1u << 28)
#define bit_F16C (1u << 29)
#define bit_RDRND (1u << 30)
// Leaf 0x80000001, ECX
#define bit_LZCNT (1u << 5)
#define bit_FMA4 (1u << 16)
// Leaf 7, EBX
#define bit_BMI (1u << 3)
#define bit_AVX2 (1u << 5)
#define bit_BMI2 (1u << 8)
#define bit_AVX512F (1u << 16)
#define bit_AVX512DQ (1u << 17)
#define bit_AVX512IFMA (1u << 21)
#define bit_AVX512CD (1u << 28)
#define bit_AVX512BW (1u << 30)
#define bit_AVX512VL (1u << 31)
// Leaf 7, ECX
#define bit_AVX512VBMI (1u << 1)

inline unsigned int
__get_cpuid_max(unsigned int extended, unsigned int* signature)
{
    int registers[4];
    __cpuid(registers, static_cast<int>(extended));
    if (signature) *signature = static_cast<unsigned int>(registers[1]);
    return static_cast<unsigned int>(registers[0]);
}

inline int
__get_cpuid_count(unsigned int leaf, unsigned int subleaf, unsigned int* eax, unsigned int* ebx, unsigned int* ecx,
                  unsigned int* edx)
{
    const unsigned int last = __get_cpuid_max(leaf & 0x80000000u, nullptr);
    if (last == 0 || last < leaf) return 0;
    int registers[4];
    __cpuidex(registers, static_cast<int>(leaf), static_cast<int>(subleaf));
    *eax = static_cast<unsigned int>(registers[0]);
    *ebx = static_cast<unsigned int>(registers[1]);
    *ecx = static_cast<unsigned int>(registers[2]);
    *edx = static_cast<unsigned int>(registers[3]);
    return 1;
}

inline int
__get_cpuid(unsigned int leaf, unsigned int* eax, unsigned int* ebx, unsigned int* ecx, unsigned int* edx)
{
    return __get_cpuid_count(leaf, 0, eax, ebx, ecx, edx);
}

// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// The GCC built-in functions MoonRay uses, for Microsoft's compiler. As with GCC's, the results of the `ctz` and
// `clz` functions are undefined for 0.

#pragma once

#if defined(_MSC_VER) && !defined(__clang__)

#include <intrin.h>
#include <immintrin.h>
#include <malloc.h>

__forceinline int __builtin_clz(unsigned int v) { return static_cast<int>(_lzcnt_u32(v)); }
__forceinline int __builtin_clzll(unsigned long long v) { return static_cast<int>(_lzcnt_u64(v)); }
__forceinline int __builtin_ctz(unsigned int v) { return static_cast<int>(_tzcnt_u32(v)); }
__forceinline int __builtin_ctzll(unsigned long long v) { return static_cast<int>(_tzcnt_u64(v)); }
__forceinline int __builtin_popcount(unsigned int v) { return static_cast<int>(_mm_popcnt_u32(v)); }
__forceinline int __builtin_popcountll(unsigned long long v) { return static_cast<int>(_mm_popcnt_u64(v)); }

// Half floats
__forceinline unsigned short _cvtss_sh(float v, int rounding)
{
    (void)rounding; // _mm_cvtps_ph() needs a constant : MoonRay only rounds to the nearest
    return static_cast<unsigned short>(_mm_cvtsi128_si32(_mm_cvtps_ph(_mm_set_ss(v), _MM_FROUND_TO_NEAREST_INT)));
}
__forceinline float _cvtsh_ss(unsigned short v) { return _mm_cvtss_f32(_mm_cvtph_ps(_mm_cvtsi32_si128(v))); }

#define __builtin_expect(value, expected) (value)
#define __builtin_prefetch(address, ...) _mm_prefetch(reinterpret_cast<const char*>(address), _MM_HINT_T0)
#define __builtin_assume_aligned(pointer, ...) (pointer)
#define __builtin_bswap32(value) _byteswap_ulong(value)
#define __builtin_bswap64(value) _byteswap_uint64(value)
#define __builtin_unreachable() __assume(0)

// Not a built-in function, but Microsoft's <malloc.h>, which can't be replaced, doesn't have it.
inline int malloc_trim(size_t) { return _heapmin() == 0; }

#ifndef __PRETTY_FUNCTION__
#define __PRETTY_FUNCTION__ __FUNCSIG__
#endif

#endif

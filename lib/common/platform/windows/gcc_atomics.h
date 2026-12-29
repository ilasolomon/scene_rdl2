// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

#pragma once

#if defined(_MSC_VER) && !defined(__clang__)

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

// The GCC atomic functions MoonRay uses, for Microsoft's compiler. The Interlocked functions are full barriers, and
// x86-64's loads and stores have acquire and release semantics, so the weaker memory orders are always met.
enum { __ATOMIC_RELAXED, __ATOMIC_CONSUME, __ATOMIC_ACQUIRE, __ATOMIC_RELEASE, __ATOMIC_ACQ_REL, __ATOMIC_SEQ_CST };

constexpr bool __atomic_always_lock_free(std::size_t size, const void*)
{
    return size == 1 || size == 2 || size == 4 || size == 8;
}
constexpr bool __atomic_is_lock_free(std::size_t size, const void* ptr)
{
    return __atomic_always_lock_free(size, ptr);
}

namespace gcc_atomics_detail {

// The type the functions below use for values of each size
template <std::size_t Size> struct Integer;
template <> struct Integer<1> { using Type = char; };
template <> struct Integer<2> { using Type = short; };
template <> struct Integer<4> { using Type = long; };
template <> struct Integer<8> { using Type = __int64; };

inline char compareExchange(volatile char* p, char d, char e) { return _InterlockedCompareExchange8(p, d, e); }
inline short compareExchange(volatile short* p, short d, short e) { return _InterlockedCompareExchange16(p, d, e); }
inline long compareExchange(volatile long* p, long d, long e) { return _InterlockedCompareExchange(p, d, e); }
inline __int64 compareExchange(volatile __int64* p, __int64 d, __int64 e)
{
    return _InterlockedCompareExchange64(p, d, e);
}

inline char exchange(volatile char* p, char d) { return _InterlockedExchange8(p, d); }
inline short exchange(volatile short* p, short d) { return _InterlockedExchange16(p, d); }
inline long exchange(volatile long* p, long d) { return _InterlockedExchange(p, d); }
inline __int64 exchange(volatile __int64* p, __int64 d) { return _InterlockedExchange64(p, d); }

inline char load(const volatile char* p) { return __iso_volatile_load8(p); }
inline short load(const volatile short* p) { return __iso_volatile_load16(p); }
inline long load(const volatile long* p) { return __iso_volatile_load32(reinterpret_cast<const volatile int*>(p)); }
inline __int64 load(const volatile __int64* p) { return __iso_volatile_load64(p); }

inline void store(volatile char* p, char v) { __iso_volatile_store8(p, v); }
inline void store(volatile short* p, short v) { __iso_volatile_store16(p, v); }
inline void store(volatile long* p, long v) { __iso_volatile_store32(reinterpret_cast<volatile int*>(p), v); }
inline void store(volatile __int64* p, __int64 v) { __iso_volatile_store64(p, v); }

} // namespace gcc_atomics_detail

template <typename T, typename V>
bool __atomic_compare_exchange(T* ptr, V* expected, V* desired, bool, int, int) noexcept
{
    static_assert(sizeof(T) == sizeof(V));
    using I = typename gcc_atomics_detail::Integer<sizeof(T)>::Type;
    I e, d;
    std::memcpy(&e, expected, sizeof(I));
    std::memcpy(&d, desired, sizeof(I));
    const I previous = gcc_atomics_detail::compareExchange(reinterpret_cast<volatile I*>(ptr), d, e);
    if (previous == e) return true;
    std::memcpy(expected, &previous, sizeof(I));
    return false;
}

template <typename T, typename V>
void __atomic_exchange(T* ptr, V* desired, V* result, int) noexcept
{
    static_assert(sizeof(T) == sizeof(V));
    using I = typename gcc_atomics_detail::Integer<sizeof(T)>::Type;
    I d;
    std::memcpy(&d, desired, sizeof(I));
    const I previous = gcc_atomics_detail::exchange(reinterpret_cast<volatile I*>(ptr), d);
    std::memcpy(result, &previous, sizeof(I));
}

template <typename T, typename V>
void __atomic_load(const T* ptr, V* result, int) noexcept
{
    static_assert(sizeof(T) == sizeof(V));
    using I = typename gcc_atomics_detail::Integer<sizeof(T)>::Type;
    const I v = gcc_atomics_detail::load(reinterpret_cast<const volatile I*>(ptr));
    std::memcpy(result, &v, sizeof(I));
    _ReadWriteBarrier();
}

template <typename T, typename V>
void __atomic_store(T* ptr, V* value, int order) noexcept
{
    static_assert(sizeof(T) == sizeof(V));
    using I = typename gcc_atomics_detail::Integer<sizeof(T)>::Type;
    I v;
    std::memcpy(&v, value, sizeof(I));
    if (order == __ATOMIC_SEQ_CST) {
        gcc_atomics_detail::exchange(reinterpret_cast<volatile I*>(ptr), v);
        return;
    }
    _ReadWriteBarrier();
    gcc_atomics_detail::store(reinterpret_cast<volatile I*>(ptr), v);
}

#endif

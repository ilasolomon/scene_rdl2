// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <sched.h> : CPU affinity masks. Implemented in Posix.cc.

#pragma once

#include "posix_types.h"

#include <cstring>
#include <intrin.h>

#define CPU_SETSIZE 1024

struct cpu_set_t
{
    unsigned __int64 bits[CPU_SETSIZE / 64];
};

inline void CPU_ZERO(cpu_set_t* s) { std::memset(s, 0, sizeof(*s)); }
inline void CPU_SET(size_t cpu, cpu_set_t* s) { s->bits[cpu / 64] |= 1ull << (cpu % 64); }
inline void CPU_CLR(size_t cpu, cpu_set_t* s) { s->bits[cpu / 64] &= ~(1ull << (cpu % 64)); }
inline bool CPU_ISSET(size_t cpu, const cpu_set_t* s) { return (s->bits[cpu / 64] >> (cpu % 64)) & 1; }
inline bool CPU_EQUAL(const cpu_set_t* a, const cpu_set_t* b) { return std::memcmp(a, b, sizeof(*a)) == 0; }
inline int CPU_COUNT(const cpu_set_t* s)
{
    int result = 0;
    for (unsigned __int64 b : s->bits) result += static_cast<int>(__popcnt64(b));
    return result;
}
inline void CPU_AND(cpu_set_t* d, const cpu_set_t* a, const cpu_set_t* b)
{
    for (size_t i = 0; i < CPU_SETSIZE / 64; ++i) d->bits[i] = a->bits[i] & b->bits[i];
}
inline void CPU_OR(cpu_set_t* d, const cpu_set_t* a, const cpu_set_t* b)
{
    for (size_t i = 0; i < CPU_SETSIZE / 64; ++i) d->bits[i] = a->bits[i] | b->bits[i];
}

// These work within one processor group, so with the first 64 CPUs. They set `errno` when they fail.
int sched_setaffinity(pid_t pid, size_t size, const cpu_set_t* mask);
int sched_getaffinity(pid_t pid, size_t size, cpu_set_t* mask);
int sched_getcpu();

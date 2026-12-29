// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <sys/mman.h> : only anonymous private mappings. Implemented in Posix.cc.

#pragma once

#include "../posix_types.h"

#define PROT_READ 1
#define PROT_WRITE 2
#define MAP_PRIVATE 2
#define MAP_ANON 32
#define MAP_ANONYMOUS MAP_ANON
#define MAP_FAILED reinterpret_cast<void*>(-1)

void* mmap(void* address, size_t size, int protection, int flags, int fd, __int64 offset);
int munmap(void* address, size_t size);

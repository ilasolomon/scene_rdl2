// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <dlfcn.h>. Implemented in Posix.cc.

#pragma once

#define RTLD_LAZY 1
#define RTLD_NOW 2
#define RTLD_LOCAL 0
#define RTLD_GLOBAL 256

/// DLLs are loaded with their own directory in the search path.
void* dlopen(const char* fileName, int flags);
void* dlsym(void* handle, const char* name);
int dlclose(void* handle);
/// Returns null if there has been no error since the last call.
char* dlerror();

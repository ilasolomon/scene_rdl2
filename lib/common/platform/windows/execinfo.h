// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <execinfo.h>. Implemented in Posix.cc.

#pragma once

int backtrace(void** buffer, int size);
/// The result must be released with `free()`.
char** backtrace_symbols(void* const* buffer, int size);

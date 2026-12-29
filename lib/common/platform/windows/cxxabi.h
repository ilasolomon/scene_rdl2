// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <cxxabi.h>.

#pragma once

#include <cstdlib>
#include <cstring>

namespace abi {

/// `std::type_info::name()` is readable already, so this only returns a copy, for the caller to `free()`.
inline char* __cxa_demangle(const char* name, char*, size_t*, int* status)
{
    if (status) *status = 0;
    return _strdup(name);
}

} // namespace abi

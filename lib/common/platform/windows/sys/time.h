// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <sys/time.h>. Implemented in Posix.cc.

#pragma once

#include "../posix_types.h"

#include <time.h>

// <winsock2.h> defines the same struct : include it first where both are needed.
#if !defined(_WINSOCKAPI_) && !defined(_WINSOCK2API_)
struct timeval
{
    long tv_sec;
    long tv_usec;
};
#endif

int gettimeofday(struct timeval* tv, void* timeZone);

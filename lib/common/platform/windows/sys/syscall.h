// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <sys/syscall.h>. Only SYS_gettid is available. Implemented in Posix.cc.

#pragma once

#include "../unistd.h"

#define SYS_gettid 186

long syscall(long number, ...);

// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of the POSIX types that Microsoft's <sys/types.h> doesn't have.

#pragma once

#include <sys/types.h>

typedef __int64 ssize_t;
typedef int pid_t;
typedef unsigned int uid_t;
typedef unsigned int gid_t;
typedef unsigned int mode_t;
typedef unsigned int uint;
typedef unsigned int useconds_t;

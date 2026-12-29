// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <grp.h> : groups only matter for shared memory, which we don't have.

#pragma once

#include "posix_types.h"

struct group
{
    char* gr_name;
};

inline struct group* getgrgid(gid_t) { return nullptr; }

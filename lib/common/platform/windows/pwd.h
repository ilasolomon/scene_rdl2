// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <pwd.h> : only the current user. Implemented in Posix.cc.

#pragma once

#include "posix_types.h"

struct passwd
{
    char* pw_name;
};

/// Returns the current user, whatever `uid` is.
struct passwd* getpwuid(uid_t uid);

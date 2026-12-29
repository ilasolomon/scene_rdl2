// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <glob.h>. Wildcards only work in the last part of the path. Implemented in Posix.cc.

#pragma once

#include <stddef.h>

struct glob_t
{
    size_t gl_pathc;
    char** gl_pathv;
};

#define GLOB_TILDE 0x1000
#define GLOB_NOMATCH 3

int glob(const char* pattern, int flags, int (*errorFunction)(const char*, int), glob_t* result);
void globfree(glob_t* result);

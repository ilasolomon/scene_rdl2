// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <sys/sendfile.h>. Implemented in Posix.cc.

#pragma once

#include "../posix_types.h"

/// Copies up to `size` bytes, but maybe fewer, from one open file to another. Reads from `offset` if it isn't null,
/// and advances it.
ssize_t sendfile(int outputFd, int inputFd, off_t* offset, size_t size);



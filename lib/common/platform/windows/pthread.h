// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <pthread.h> : only the thread affinity functions. Implemented in Posix.cc.

#pragma once

#include "sched.h"

typedef void* pthread_t;

/// Like GetCurrentThread(), only meaningful in the calling thread.
pthread_t pthread_self();
// These return an error number, as POSIX's do.
int pthread_setaffinity_np(pthread_t thread, size_t size, const cpu_set_t* mask);
int pthread_getaffinity_np(pthread_t thread, size_t size, cpu_set_t* mask);

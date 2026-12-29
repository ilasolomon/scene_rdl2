// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <unistd.h> : what scene_rdl2 uses of it. Implemented in Posix.cc.

#pragma once

#include "posix_types.h"

#include <direct.h> // getcwd()
#include <io.h> // access(), close(), read(), unlink(), write()
#include <process.h> // getpid()
#include <time.h> // timespec

#define F_OK 0
#define X_OK 0 // Windows has no execute permission to test for
#define W_OK 2
#define R_OK 4

#define HOST_NAME_MAX 256

// Missing from Microsoft's <sys/stat.h>
#include <sys/stat.h>
#define S_IRUSR _S_IREAD
#define S_IWUSR _S_IWRITE
#define S_ISDIR(mode) (((mode) & _S_IFMT) == _S_IFDIR)
#define S_ISREG(mode) (((mode) & _S_IFMT) == _S_IFREG)

#define _SC_PAGESIZE 1
#define _SC_NPROCESSORS_ONLN 2
#define _SC_PHYS_PAGES 3
#define _SC_PAGE_SIZE _SC_PAGESIZE

#include <stdlib.h>
#define PATH_MAX _MAX_PATH

#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2

int fsync(int fd);
int usleep(unsigned int microseconds);
unsigned int sleep(unsigned int seconds);
int gethostname(char* name, size_t size);
long sysconf(int name);
/// The result must be released with `free()`.
char* get_current_dir_name();
uid_t getuid();
int setenv(const char* name, const char* value, int overwrite);
int unsetenv(const char* name);

/// Allocates the result if `resolved` is null, in which case it must be released with `free()`.
inline char* realpath(const char* path, char* resolved) { return _fullpath(resolved, path, PATH_MAX); }

// These belong in <time.h>, but shadowing that would be asking for trouble.
#define CLOCK_REALTIME 0
#define CLOCK_MONOTONIC 1
#define CLOCK_THREAD_CPUTIME_ID 3
#define CLOCK_MONOTONIC_RAW 4
typedef int clockid_t;
int clock_gettime(clockid_t clock, struct timespec* t);
int nanosleep(const struct timespec* duration, struct timespec* remaining);

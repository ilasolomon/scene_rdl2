// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <sys/shm.h>. Windows has no System V shared memory : these functions fail with
// ENOSYS, so that the code using them reports an error.

#pragma once

#include "ipc.h"

#include <cerrno>
#include <time.h>

#define SHM_R 0400
#define SHM_W 0200
#define SHM_RDONLY 010000
#define SHM_STAT 13
#define SHM_INFO 14

typedef unsigned long long shmatt_t;

struct shmid_ds
{
    struct ipc_perm shm_perm;
    size_t shm_segsz;
    time_t shm_atime;
    time_t shm_dtime;
    time_t shm_ctime;
    pid_t shm_cpid;
    pid_t shm_lpid;
    shmatt_t shm_nattch;
};

struct shm_info
{
    int used_ids;
};

inline int shmget(key_t, size_t, int) { errno = ENOSYS; return -1; }
inline void* shmat(int, const void*, int) { errno = ENOSYS; return reinterpret_cast<void*>(-1); }
inline int shmdt(const void*) { errno = ENOSYS; return -1; }
inline int shmctl(int, int, struct shmid_ds*) { errno = ENOSYS; return -1; }

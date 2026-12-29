// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <sys/sem.h>. As with <sys/shm.h>, these functions fail with ENOSYS.

#pragma once

#include "ipc.h"

#include <cerrno>
#include <time.h>

#define SEM_UNDO 0x1000
#define GETVAL 12
#define SETVAL 16

struct sembuf
{
    unsigned short sem_num;
    short sem_op;
    short sem_flg;
};

struct semid_ds
{
    struct ipc_perm sem_perm;
    time_t sem_otime;
    time_t sem_ctime;
    unsigned long long sem_nsems;
};

inline int semget(key_t, int, int) { errno = ENOSYS; return -1; }
inline int semop(int, struct sembuf*, size_t) { errno = ENOSYS; return -1; }
inline int semtimedop(int, struct sembuf*, size_t, const struct timespec*) { errno = ENOSYS; return -1; }
template <typename... Args> inline int semctl(int, int, int, Args...) { errno = ENOSYS; return -1; }

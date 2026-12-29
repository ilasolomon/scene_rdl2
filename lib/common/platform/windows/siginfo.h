// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// The parts of siginfo_t MoonRay uses. Windows only tells signal handlers the number of the signal.

#pragma once

#include "posix_types.h"

struct siginfo_t
{
    int si_signo;
    int si_code;
    pid_t si_pid;
    uid_t si_uid;
};

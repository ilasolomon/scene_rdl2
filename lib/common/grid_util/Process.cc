// Copyright 2025 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0
#include "Process.h"

#if defined(_WIN32)
#include <windows.h>
#else
#include <signal.h>
#endif
#include <errno.h>

namespace scene_rdl2 {
namespace grid_util {

bool
processExists(const pid_t pid)
{
    if (pid <= 0) return false;
#if defined(_WIN32)
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, static_cast<DWORD>(pid));
    if (!process) {
        return GetLastError() == ERROR_ACCESS_DENIED; // process exists but we can't query it
    }
    DWORD exitCode = 0;
    const bool running = GetExitCodeProcess(process, &exitCode) && exitCode == STILL_ACTIVE;
    CloseHandle(process);
    return running;
#else

    if (kill(pid, 0) == 0) {
        return true; // process exists and can send a signal
    }
    if (errno == ESRCH) {
        return false; // no process
    }
    if (errno == EPERM) {
        return true; // process exists but can not send a signal
    }
    return false; // EINVAL and others
#endif
}

} // namespace grid_util
} // namespace sacene_rdl2

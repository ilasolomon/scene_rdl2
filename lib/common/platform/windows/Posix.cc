// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Implements the POSIX functions declared by the headers in this directory, which is only used on Windows.

#include "dlfcn.h"
#include "execinfo.h"
#include "glob.h"
#include "pthread.h"
#include "pwd.h"
#include "sched.h"
#include "sys/ioctl.h"
#include "sys/mman.h"
#include "sys/sendfile.h"
#include "sys/syscall.h"
#include "sys/time.h"
#include "unistd.h"

#include <algorithm>
#include <chrono>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

#include <windows.h>

namespace {

constexpr size_t sGroupSize = 64;

/// Returns the mask for the first processor group, or 0 if `mask` holds CPUs outside it.
DWORD_PTR
toWindows(size_t size, const cpu_set_t* mask)
{
    for (size_t cpu = sGroupSize; cpu < size * 8; ++cpu) {
        if (CPU_ISSET(cpu, mask)) return 0;
    }
    return mask->bits[0];
}

bool
processAffinity(HANDLE process, DWORD_PTR& mask)
{
    DWORD_PTR system;
    return GetProcessAffinityMask(process, &mask, &system) && mask;
}

thread_local std::string sError;
thread_local bool sHasError = false;

void
setError()
{
    const DWORD code = GetLastError();
    char* message = nullptr;
    const DWORD size = FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        nullptr, code, 0, reinterpret_cast<char*>(&message), 0, nullptr);
    sError = size ? std::string(message, size) : "error " + std::to_string(code);
    LocalFree(message);
    while (!sError.empty() && (sError.back() == '\n' || sError.back() == '\r')) sError.pop_back();
    sHasError = true;
}

} // namespace

//------------------------------------------------------------------------------------------
// unistd.h

int
usleep(unsigned int microseconds)
{
    std::this_thread::sleep_for(std::chrono::microseconds(microseconds));
    return 0;
}

unsigned int
sleep(unsigned int seconds)
{
    std::this_thread::sleep_for(std::chrono::seconds(seconds));
    return 0;
}

int
nanosleep(const struct timespec* duration, struct timespec* remaining)
{
    // Windows sleeps for a millisecond at least, so only give up the rest of this thread's turn if that's too long
    const auto d = std::chrono::seconds(duration->tv_sec) + std::chrono::nanoseconds(duration->tv_nsec);
    if (d < std::chrono::microseconds(100)) {
        std::this_thread::yield();
    } else {
        std::this_thread::sleep_for(d);
    }
    if (remaining) *remaining = {};
    return 0;
}

int
gethostname(char* name, size_t size)
{
    DWORD s = static_cast<DWORD>(size);
    if (!GetComputerNameExA(ComputerNameDnsHostname, name, &s)) {
        errno = ENAMETOOLONG;
        return -1;
    }
    return 0;
}

long
sysconf(int name)
{
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    switch (name) {
    case _SC_PAGESIZE : return static_cast<long>(info.dwPageSize);
    case _SC_NPROCESSORS_ONLN : return static_cast<long>(GetActiveProcessorCount(ALL_PROCESSOR_GROUPS));
    case _SC_PHYS_PAGES : {
        MEMORYSTATUSEX status;
        status.dwLength = sizeof(status);
        if (!GlobalMemoryStatusEx(&status)) break;
        return static_cast<long>(status.ullTotalPhys / info.dwPageSize);
    }
    }
    errno = EINVAL;
    return -1;
}

int
clock_gettime(clockid_t clock, struct timespec* t)
{
    if (clock == CLOCK_THREAD_CPUTIME_ID) {
        // GetThreadTimes() only advances every 16 ms, so use the thread's cycle count, which runs at the nominal
        // speed of the processor.
        static const double nanosecondsPerCycle = [] {
            DWORD megahertz = 0;
            DWORD size = sizeof(megahertz);
            RegGetValueW(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", L"~MHz",
                         RRF_RT_REG_DWORD, nullptr, &megahertz, &size);
            return megahertz ? 1000.0 / megahertz : 1.0;
        }();
        ULONG64 cycles = 0;
        QueryThreadCycleTime(GetCurrentThread(), &cycles);
        const long long nanoseconds = static_cast<long long>(static_cast<double>(cycles) * nanosecondsPerCycle);
        t->tv_sec = nanoseconds / 1000000000;
        t->tv_nsec = static_cast<long>(nanoseconds % 1000000000);
        return 0;
    }
    const auto now = clock == CLOCK_REALTIME
        ? std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::system_clock::now().time_since_epoch())
        : std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch());
    t->tv_sec = now.count() / 1000000000;
    t->tv_nsec = static_cast<long>(now.count() % 1000000000);
    return 0;
}

char*
get_current_dir_name()
{
    return _getcwd(nullptr, 0);
}

int
setenv(const char* name, const char* value, int overwrite)
{
    if (!overwrite && std::getenv(name)) return 0;
    return _putenv_s(name, value) == 0 ? 0 : -1;
}

int
unsetenv(const char* name)
{
    return _putenv_s(name, "") == 0 ? 0 : -1;
}

uid_t
getuid()
{
    return 0;
}

struct passwd*
getpwuid(uid_t)
{
    static std::string name = [] {
        const char* n = std::getenv("USERNAME");
        return std::string(n ? n : "unknown");
    }();
    static struct passwd result = { name.data() };
    return &result;
}

//------------------------------------------------------------------------------------------
// sys/mman.h

void*
mmap(void*, size_t size, int, int flags, int, __int64)
{
    if (flags != (MAP_PRIVATE | MAP_ANONYMOUS)) {
        errno = ENOSYS;
        return MAP_FAILED;
    }
    void* result = VirtualAlloc(nullptr, size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!result) {
        errno = ENOMEM;
        return MAP_FAILED;
    }
    return result;
}

int
munmap(void* address, size_t)
{
    if (VirtualFree(address, 0, MEM_RELEASE)) return 0;
    errno = EINVAL;
    return -1;
}

//------------------------------------------------------------------------------------------
// sys/time.h

int
gettimeofday(struct timeval* tv, void*)
{
    const auto us = std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    tv->tv_sec = static_cast<long>(us / 1000000);
    tv->tv_usec = static_cast<long>(us % 1000000);
    return 0;
}

//------------------------------------------------------------------------------------------
// sched.h, pthread.h

int
sched_setaffinity(pid_t pid, size_t size, const cpu_set_t* mask)
{
    HANDLE process = OpenProcess(PROCESS_SET_INFORMATION | PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                                 pid ? pid : GetCurrentProcessId());
    if (!process) {
        errno = ESRCH;
        return -1;
    }
    const DWORD_PTR m = toWindows(size, mask);
    const bool ok = m && SetProcessAffinityMask(process, m);
    CloseHandle(process);
    if (!ok) errno = EINVAL;
    return ok ? 0 : -1;
}

int
sched_getaffinity(pid_t pid, size_t, cpu_set_t* mask)
{
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid ? pid : GetCurrentProcessId());
    if (!process) {
        errno = ESRCH;
        return -1;
    }
    DWORD_PTR m = 0;
    const bool ok = processAffinity(process, m);
    CloseHandle(process);
    if (!ok) {
        errno = EINVAL;
        return -1;
    }
    CPU_ZERO(mask);
    mask->bits[0] = m;
    return 0;
}

int
sched_getcpu()
{
    PROCESSOR_NUMBER n;
    GetCurrentProcessorNumberEx(&n);
    return static_cast<int>(n.Group * sGroupSize + n.Number);
}

pthread_t
pthread_self()
{
    return GetCurrentThread();
}

int
pthread_setaffinity_np(pthread_t thread, size_t size, const cpu_set_t* mask)
{
    const DWORD_PTR m = toWindows(size, mask);
    return m && SetThreadAffinityMask(thread, m) ? 0 : EINVAL;
}

int
pthread_getaffinity_np(pthread_t thread, size_t, cpu_set_t* mask)
{
    GROUP_AFFINITY affinity;
    if (!GetThreadGroupAffinity(thread, &affinity)) return EINVAL;
    CPU_ZERO(mask);
    mask->bits[affinity.Group] = affinity.Mask;
    return 0;
}

//------------------------------------------------------------------------------------------
// dlfcn.h

void*
dlopen(const char* fileName, int)
{
    sHasError = false;
    // LOAD_WITH_ALTERED_SEARCH_PATH adds the DLL's own directory, but only for absolute paths.
    char path[MAX_PATH];
    const DWORD size = GetFullPathNameA(fileName, MAX_PATH, path, nullptr);
    HMODULE module = size && size < MAX_PATH
        ? LoadLibraryExA(path, nullptr, LOAD_WITH_ALTERED_SEARCH_PATH)
        : LoadLibraryA(fileName);
    // That searches the DLL's directory instead of the program's, where the libraries needed by
    // MoonRay's DSOs are.
    if (!module && GetLastError() == ERROR_MOD_NOT_FOUND) module = LoadLibraryA(path);
    if (!module) setError();
    return module;
}

void*
dlsym(void* handle, const char* name)
{
    sHasError = false;
    void* result = reinterpret_cast<void*>(GetProcAddress(static_cast<HMODULE>(handle), name));
    if (!result) setError();
    return result;
}

int
dlclose(void* handle)
{
    sHasError = false;
    if (FreeLibrary(static_cast<HMODULE>(handle))) return 0;
    setError();
    return -1;
}

char*
dlerror()
{
    if (!sHasError) return nullptr;
    sHasError = false;
    return sError.data();
}

//-----------------------------------------------------------------------------------------
// unistd.h, sys/syscall.h and sys/ioctl.h

int
fsync(int fd)
{
    return _commit(fd);
}

long
syscall(long number, ...)
{
    if (number == SYS_gettid) return static_cast<long>(GetCurrentThreadId());
    errno = ENOSYS;
    return -1;
}

int
ioctl(int fd, unsigned long request, winsize* size)
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    *size = {};
    if (request != TIOCGWINSZ ||
        !GetConsoleScreenBufferInfo(reinterpret_cast<HANDLE>(_get_osfhandle(fd)), &info)) {
        errno = ENOTTY;
        return -1;
    }
    size->ws_col = static_cast<unsigned short>(info.srWindow.Right - info.srWindow.Left + 1);
    size->ws_row = static_cast<unsigned short>(info.srWindow.Bottom - info.srWindow.Top + 1);
    return 0;
}

//-----------------------------------------------------------------------------------------
// execinfo.h and glob.h

namespace {

// An array of strings in a single block of memory, as backtrace_symbols() returns.
char**
stringArray(const std::vector<std::string>& strings)
{
    size_t size = strings.size() * sizeof(char*);
    for (const std::string& s : strings) size += s.size() + 1;
    char** const result = static_cast<char**>(std::malloc(size ? size : 1));
    if (!result) return nullptr;
    char* text = reinterpret_cast<char*>(result + strings.size());
    for (size_t i = 0; i < strings.size(); ++i) {
        std::memcpy(text, strings[i].c_str(), strings[i].size() + 1);
        result[i] = text;
        text += strings[i].size() + 1;
    }
    return result;
}

} // namespace

int
backtrace(void** buffer, int size)
{
    return CaptureStackBackTrace(1, static_cast<DWORD>(size), buffer, nullptr);
}

char**
backtrace_symbols(void* const* buffer, int size)
{
    // The module and the offset in it, which is all that is known without the debugging files.
    std::vector<std::string> strings;
    for (int i = 0; i < size; ++i) {
        char name[MAX_PATH] = "?";
        HMODULE module = nullptr;
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               static_cast<const char*>(buffer[i]), &module)) {
            GetModuleFileNameA(module, name, MAX_PATH);
        }
        const char* const base = std::strrchr(name, '\\');
        char text[MAX_PATH + 32];
        std::snprintf(text, sizeof(text), "%s(+0x%llx)", base ? base + 1 : name,
                      static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(buffer[i]) -
                                                      reinterpret_cast<uintptr_t>(module)));
        strings.push_back(text);
    }
    return stringArray(strings);
}

int
glob(const char* pattern, int, int (*)(const char*, int), glob_t* result)
{
    *result = {};
    const std::string path = pattern;
    const size_t slash = path.find_last_of("/\\");
    const std::string directory = slash == std::string::npos ? "" : path.substr(0, slash + 1);

    std::vector<std::string> paths;
    WIN32_FIND_DATAA data;
    const HANDLE find = FindFirstFileA(pattern, &data);
    if (find != INVALID_HANDLE_VALUE) {
        do {
            const std::string name = data.cFileName;
            if (name != "." && name != "..") paths.push_back(directory + name);
        } while (FindNextFileA(find, &data));
        FindClose(find);
    }
    if (paths.empty()) return GLOB_NOMATCH;

    std::sort(paths.begin(), paths.end());
    result->gl_pathv = stringArray(paths);
    result->gl_pathc = paths.size();
    return 0;
}

void
globfree(glob_t* result)
{
    std::free(result->gl_pathv);
    *result = {};
}

//------------------------------------------------------------------------------------------
// sys/sendfile.h

ssize_t
sendfile(int outputFd, int inputFd, off_t* offset, size_t size)
{
    if (offset && _lseeki64(inputFd, *offset, SEEK_SET) == -1) return -1;
    std::vector<char> buffer(std::min(size, size_t(1) << 20));
    const int numRead = _read(inputFd, buffer.data(), static_cast<unsigned int>(buffer.size()));
    if (numRead <= 0) return numRead;
    for (int done = 0; done < numRead;) {
        const int numWritten = _write(outputFd, buffer.data() + done, static_cast<unsigned int>(numRead - done));
        if (numWritten < 0) return -1;
        done += numWritten;
    }
    if (offset) *offset += numRead;
    return numRead;
}

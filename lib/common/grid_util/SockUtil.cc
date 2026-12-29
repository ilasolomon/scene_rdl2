// Copyright 2023-2024 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0

//
//
#include "SockUtil.h"

#include <sys/socket.h>
#include <sys/types.h>
#include <cerrno>
#include <fcntl.h>
#include <unistd.h>

namespace scene_rdl2 {
namespace grid_util {

bool
setSockBufferSize(int sock, int level, int sizeBytes)
{
    int sendBuffSize = sizeBytes;
    if (::setsockopt(sock, level, SO_SNDBUF, (char*)&sendBuffSize, sizeof(sendBuffSize)) < 0) {
        return false;
    }

    int recvBuffSize = sizeBytes;
    if (::setsockopt(sock, level, SO_RCVBUF, (char*)&recvBuffSize, sizeof(recvBuffSize)) < 0) {
        return false;
    }

    return true;
}

#if defined(_WIN32)

bool
sockStartup()
{
    static const bool result = [] {
        WSADATA data;
        return WSAStartup(MAKEWORD(2, 2), &data) == 0;
    }();
    return result;
}

int
sockRead(int sock, void* data, int size)
{
    return ::recv(sock, static_cast<char*>(data), size, 0);
}

int
sockWrite(int sock, const void* data, int size)
{
    return ::send(sock, static_cast<const char*>(data), size, 0);
}

int
sockClose(int sock)
{
    return ::closesocket(sock);
}

bool
sockSetNonBlocking(int sock)
{
    u_long on = 1;
    return ::ioctlsocket(sock, FIONBIO, &on) == 0;
}

int
sockErrno()
{
    const int error = WSAGetLastError();
    switch (error) {
    case WSAEWOULDBLOCK : return EAGAIN;
    case WSAEINTR : return EINTR;
    case WSAENOTSOCK : return EBADF;
    case WSAECONNRESET :
    case WSAECONNABORTED :
    case WSAESHUTDOWN : return EPIPE;
    case WSAEADDRINUSE : return EADDRINUSE;
    case WSAEACCES : return EACCES;
    }
    return error;
}

#else // !_WIN32

bool sockStartup() { return true; }
int sockRead(int sock, void* data, int size) { return static_cast<int>(::read(sock, data, size)); }
int sockWrite(int sock, const void* data, int size) { return static_cast<int>(::write(sock, data, size)); }
int sockClose(int sock) { return ::close(sock); }
bool sockSetNonBlocking(int sock) { return ::fcntl(sock, F_SETFL, O_NONBLOCK) >= 0; }
int sockErrno() { return errno; }

#endif // !_WIN32

} // namespace grid_util
} // namespace scene_rdl2


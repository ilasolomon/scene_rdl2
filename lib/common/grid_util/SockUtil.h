// Copyright 2023-2024 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0

//
//
#pragma once

namespace scene_rdl2 {
namespace grid_util {

bool setSockBufferSize(int sock, int level, int sizeBytes);

// Windows sockets aren't file descriptors and don't set errno, so these stand in for the calls which differ.
bool sockStartup(); // call before creating a socket
int sockRead(int sock, void* data, int size);
int sockWrite(int sock, const void* data, int size);
int sockClose(int sock);
bool sockSetNonBlocking(int sock);
int sockErrno(); // error number of the last socket call

} // namespace grid_util
} // namespace scene_rdl2


// Copyright 2025 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <scene_rdl2/common/platform/Platform.h> // pid_t on Windows

#include <sys/types.h>

namespace scene_rdl2 {
namespace grid_util {

bool processExists(const pid_t pid);

} // namespace grid_util
} // namespace sacene_rdl2

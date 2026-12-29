// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <endian.h> : Windows only runs on little-endian machines.

#pragma once

#include <cstdint>
#include <cstdlib>

inline uint16_t htobe16(uint16_t v) { return _byteswap_ushort(v); }
inline uint32_t htobe32(uint32_t v) { return _byteswap_ulong(v); }
inline uint64_t htobe64(uint64_t v) { return _byteswap_uint64(v); }
inline uint16_t be16toh(uint16_t v) { return _byteswap_ushort(v); }
inline uint32_t be32toh(uint32_t v) { return _byteswap_ulong(v); }
inline uint64_t be64toh(uint64_t v) { return _byteswap_uint64(v); }

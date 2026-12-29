// Copyright (c) 2026, Gaffer[X] contributors
// SPDX-License-Identifier: Apache-2.0

// Windows version of <sys/ioctl.h>. Only the terminal's size is available. Implemented in Posix.cc.

#pragma once

struct winsize
{
    unsigned short ws_row;
    unsigned short ws_col;
    unsigned short ws_xpixel;
    unsigned short ws_ypixel;
};

#define TIOCGWINSZ 0x5413

int ioctl(int fd, unsigned long request, struct winsize* size);

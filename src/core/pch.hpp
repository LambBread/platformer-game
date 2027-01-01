/*
    Copyright (c) 2026 LambBread

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#pragma once
#define _USE_MATH_DEFINES
#ifndef __cplusplus
#    error "Cube Dungeon only supports C++!"
#endif
#if (defined(_MSVC_LANG) && _MSVC_LANG >= 202002L) ||                          \
        (!defined(_MSVC_LANG) && __cplusplus >= 202002L)
// C++20 or newer
#else
#    error "Cube Dungeon requires at least C++20 to compile."
#endif

#if !defined(__linux__) && !defined(__EMSCRIPTEN__) && !defined(_WIN32) &&     \
        !defined(__APPLE__) && !defined(__FreeBSD__) &&                        \
        !defined(CD_ALLOW_UNSUPPORTED_PLATFORM)
#    error "Cube Dungeon currently only officially supports Linux, \
Emscripten, Windows, macOS, and FreeBSD. Define CD_ALLOW_UNSUPPORTED_PLATFORM \
if you know what you are doing."
#endif
// raylib only supports GetApplicationDirectory() on
// Windows/Linux/macOS/Emscripten/FreeBSD

// #include <algorithm>
#include <cmath>
#include <fstream>
#include <functional>
#include <iostream>
#include <memory>
#include <random>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#ifdef _WIN32
#    ifndef WIN32_LEAN_AND_MEAN
#        define WIN32_LEAN_AND_MEAN
#    endif
#    ifndef NOGDI
#        define NOGDI
#    endif
#    ifndef NOUSER
#        define NOUSER
#    endif
#    ifndef NOSOUND
#        define NOSOUND
#    endif
#    ifndef NOMINMAX
#        define NOMINMAX
#    endif
#    include <windows.h>
#    ifdef near
#        undef near
#    endif
#    ifdef far
#        undef far
#    endif
#endif

#include <raylib.h>
#include <toml++/toml.hpp>
// clang-format off
#include "Layer.hpp"
#include "Utils.hpp"
// clang-format on

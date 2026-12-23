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
#include <algorithm>
#include <any>
#include <cmath>
#include <fstream>
#include <functional>
#include <iostream>
#include <memory>
#include <random>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
// #include <optional>
#include <unordered_map>
#include <vector>
#ifndef __EMSCRIPTEN__
#    include <filesystem>
#    if !defined(__linux__) && !defined(_WIN32)
#        error Cube Dungeon currently only supports Linux, Emscripten, and Windows.
#    endif
#else
#    include <emscripten.h>
#endif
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
#        define NOMIXMAX
#    endif
#    include <windows.h>
#    ifdef near
#        undef near
#    endif
#    ifdef far
#        undef far
#    endif
#endif

// #include <lipsum.hpp>
#include <raylib.h>
#ifndef M_PI
#    define M_PI 3.14159265358979323846
#endif
#define DEG_TO_RAD (M_PI / 180.0)
// clang-format off
#include "Layer.hpp"
#include "App.hpp"
#include "Utils.hpp"
// clang-format on

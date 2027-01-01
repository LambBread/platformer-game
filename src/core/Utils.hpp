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
#ifndef M_PI
#    define M_PI 3.14159265358979323846
#endif
#define DEG_TO_RAD (M_PI / 180.0)
#ifndef CD_VERSION
#    define CD_VERSION "unknown"
#endif

// for special dialogue
#ifdef _WIN32
#    define CD_CURRENT_PLATFORM 1
#elif defined(__APPLE__)
#    define CD_CURRENT_PLATFORM 2
#elif defined(__linux__)
#    define CD_CURRENT_PLATFORM 3
#elif defined(__FreeBSD__)
#    define CD_CURRENT_PLATFORM 4
#elif defined(__EMSCRIPTEN__)
#    define CD_CURRENT_PLATFORM 5
#else
#    define CD_CURRENT_PLATFORM 0
#endif

#define CD_CONTROLLER_MOVEMENT_THRESHOLD 0.2f
#define CD_GAMEPAD_IS_DOWN(x)                                                  \
    (IsGamepadAvailable(0) ? IsGamepadButtonDown(0, x) : false)
#define CD_GAMEPAD_IS_PRESSED(x)                                               \
    (IsGamepadAvailable(0) ? IsGamepadButtonPressed(0, x) : false)
#define CD_GAMEPAD_GET_MOVEMENT(x, cond)                                       \
    (IsGamepadAvailable(0) ? GetGamepadAxisMovement(0, x) cond : false)
#define CD_PRESSING_Z                                                          \
    (IsKeyPressed(KEY_Z) ||                                                    \
     CD_GAMEPAD_IS_PRESSED(GAMEPAD_BUTTON_RIGHT_FACE_RIGHT))

#define GOING_RIGHT                                                            \
    (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D) ||                               \
     CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_X,                              \
                             > CD_CONTROLLER_MOVEMENT_THRESHOLD))
#define GOING_LEFT                                                             \
    (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A) ||                                \
     CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_X,                              \
                             < -CD_CONTROLLER_MOVEMENT_THRESHOLD))
#define GOING_UP (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
#define GOING_DOWN                                                             \
    (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S) ||                                \
     CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y,                              \
                             > CD_CONTROLLER_MOVEMENT_THRESHOLD))

namespace cd
{
    inline constexpr int              TYPICAL_WIDTH  = 667;
    inline constexpr int              TYPICAL_HEIGHT = 500;
    inline constexpr float            HUGE_NUMBER    = 9999.0f;
    template <typename T> std::string ToString(const T& x)
    {
        std::stringstream ss;
        ss << x;
        return ss.str();
    }

    void        DrawTextCenteredRect(const char* text,
                                     Rectangle   rect,
                                     int         fontSize,
                                     bool        hovered);
    std::string WrapText(const std::string& str, int fontSize, int maxWidth);

} // namespace cd

#pragma once
#include "Level.hpp"
#include "pch.hpp"

#define GAME_GAMEPAD_IS_DOWN(x)                                                \
    (IsGamepadAvailable(0) ? IsGamepadButtonDown(0, x) : false)
#define GAME_GAMEPAD_IS_PRESSED(x)                                             \
    (IsGamepadAvailable(0) ? IsGamepadButtonPressed(0, x) : false)
#define GAME_GAMEPAD_GET_MOVEMENT(x, cond)                                     \
    (IsGamepadAvailable(0) ? GetGamepadAxisMovement(0, x) cond : false)
#define GAME_PRESSING_Z                                                        \
    (IsKeyPressed(KEY_Z) ||                                                    \
     GAME_GAMEPAD_IS_PRESSED(GAMEPAD_BUTTON_RIGHT_FACE_RIGHT))

#define GOING_RIGHT                                                            \
    (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D) ||                               \
     GAME_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_X, > 0.2))
#define GOING_LEFT                                                             \
    (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A) ||                                \
     GAME_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_X, < -0.2))
#define GOING_UP (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
#define GOING_DOWN                                                             \
    (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S) ||                                \
     GAME_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y, > 0.2))

template <typename T> std::string ToString(const T& x)
{
    std::stringstream ss;
    ss << x;
    return ss.str();
}

bool IsCollidingRecVec(Rectangle                x,
                       const std::vector<Tile>& rects,
                       char                     expected);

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
#include "MainMenu.hpp"

#include "core/pch.hpp"

void MainMenu::OnCreate()
{
    constexpr float X_TILES = 11.0f;
    constexpr float Y_TILES = 9.0f;
    playButton              = {2.0f * (GetScreenWidth() / X_TILES),
                               3.0f * (GetScreenHeight() / Y_TILES),
                               7.0f * (GetScreenWidth() / X_TILES),
                               (GetScreenHeight() / Y_TILES)};
    creditButton            = {2.0f * (GetScreenWidth() / X_TILES),
                               7.0f * (GetScreenHeight() / Y_TILES),
                               7.0f * (GetScreenWidth() / X_TILES),
                               (GetScreenHeight() / Y_TILES)};
    title                   = {2.0f * (GetScreenWidth() / X_TILES),
                               (GetScreenHeight() / Y_TILES)};
    controlsButton          = {2.0f * (GetScreenWidth() / X_TILES),
                               5.0f * (GetScreenHeight() / Y_TILES),
                               7.0f * (GetScreenWidth() / X_TILES),
                               (GetScreenHeight() / Y_TILES)};

    camera.offset   = {0, 0};
    camera.target   = {0, 0};
    camera.rotation = 0.0f;
    camera.zoom     = 1.0f;
}

void MainMenu::OnUpdate(float fDeltaTime)
{
    constexpr float TIMER_INTERVAL = 0.25f;
    timer += fDeltaTime;
    if ((CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y, > 0.95) &&
         timer >= TIMER_INTERVAL) ||
        IsKeyPressed(KEY_DOWN))
    {
        timer      = 0.0f;
        usingMouse = false;
        ++currentButtonHovered;
        if (currentButtonHovered >= 4)
        {
            currentButtonHovered = 1;
        }
    }
    if ((CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y, < -0.95) &&
         timer >= TIMER_INTERVAL) ||
        IsKeyPressed(KEY_UP))
    {
        timer = 0.0f;
        --currentButtonHovered;
        usingMouse = false;
        if (currentButtonHovered <= 0)
        {
            currentButtonHovered = 3;
        }
    }

    if (!inMenu)
    {
        if (CheckCollisionPointRec(GetMousePosition(), playButton))
        {
            currentButtonHovered = 1;
            usingMouse           = true;
        }
        if ((currentButtonHovered == 1 && CD_PRESSING_Z) ||
            (CheckCollisionPointRec(GetMousePosition(), playButton) &&
             IsMouseButtonDown(MOUSE_BUTTON_LEFT)))
        {
            inMainMenu = false;
        }

        if (CheckCollisionPointRec(GetMousePosition(), creditButton))
        {
            currentButtonHovered = 3;
            usingMouse           = true;
        }
        if ((currentButtonHovered == 3 && CD_PRESSING_Z) ||
            (CheckCollisionPointRec(GetMousePosition(), creditButton) &&
             IsMouseButtonDown(MOUSE_BUTTON_LEFT)))
        {
            state  = 1;
            inMenu = true;
        }

        if (CheckCollisionPointRec(GetMousePosition(), controlsButton))
        {
            currentButtonHovered = 2;
            usingMouse           = true;
        }
        if ((currentButtonHovered == 2 && CD_PRESSING_Z) ||
            (CheckCollisionPointRec(GetMousePosition(), controlsButton) &&
             IsMouseButtonDown(MOUSE_BUTTON_LEFT)))
        {
            state  = 2;
            inMenu = true;
        }

        if (!CheckCollisionPointRec(GetMousePosition(), playButton) &&
            !CheckCollisionPointRec(GetMousePosition(), creditButton) &&
            !CheckCollisionPointRec(GetMousePosition(), controlsButton) &&
            usingMouse)
        {
            currentButtonHovered = 0;
        }
    }
    else
    {
        Vector2 scroll = GetMouseWheelMoveV();
        if (CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y, > 0.2))
        {
            scroll = {0.0f, -0.1f};
        }
        if (CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y, < -0.2))
        {
            scroll = {0.0f, 0.1f};
        }
        camera.target.x += 3000.0f * scroll.x * fDeltaTime;
        camera.target.y -= 3000.0f * scroll.y * fDeltaTime;
        if (CD_PRESSING_Z)
        {
            state  = 0;
            inMenu = false;
        }
    }
}
static void DrawTextCenteredRect(const char* text,
                                 Rectangle   rect,
                                 int         fontSize,
                                 bool        hovered)
{
    int textWidth = MeasureText(text, fontSize);

    int textX = static_cast<int>(rect.x + (rect.width - textWidth) / 2.0f);
    int textY = static_cast<int>(rect.y + (rect.height - fontSize) / 2.0f);

    DrawRectangleRec(rect, hovered ? LIGHTGRAY : GRAY);
    DrawText(text, textX, textY, fontSize, BLACK);
}

void MainMenu::OnDraw()
{
    constexpr int fontSize = 40;
    std::string   creator  = "By LambBread";
    std::string   cdName   = "Cube Dungeon ";
    cdName += CD_VERSION;
#ifdef CD_CREATOR_REAL_NAME
    creator += " (";
    creator += CD_CREATOR_REAL_NAME;
    creator += ")";
#endif
    if (state == 0)
    {
        DrawTextCenteredRect("Play Game",
                             playButton,
                             fontSize,
                             currentButtonHovered == 1);
        DrawTextCenteredRect("Credits",
                             creditButton,
                             fontSize,
                             currentButtonHovered == 3);
        DrawTextCenteredRect("Controls",
                             controlsButton,
                             fontSize,
                             currentButtonHovered == 2);
        DrawText("Cube    Dungeon", title.x, title.y, 50, WHITE);
    }
    else if (state == 1)
    {
        BeginMode2D(camera);
        DrawText(cdName.c_str(), 20, 30, 30, BLACK);
        DrawText(creator.c_str(), 20, 90, 30, BLACK);
        DrawText("Uses raylib by raysan5,\nunder zlib license.",
                 20,
                 150,
                 30,
                 BLACK);
        DrawText("Cube Dungeon under GNU GPLv3 or later:", 20, 240, 30, BLACK);
        DrawText(
                R"(Copyright (c) 2026 LambBread

This program is free software: you can
redistribute it and/or modify it
under the terms of the GNU General
Public License as published by the 
Free Software Foundation, either 
version 3 of the License, or
(at your option) any later version.

This program is distributed in the 
hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied
warranty of MERCHANTABILITY or 
FITNESS FOR A PARTICULAR PURPOSE. 
See the GNU General Public License 
for more details.

You should have received a copy of the
GNU General Public License along
with this program.  If not, see 
<https://www.gnu.org/licenses/>.)",
                20,
                300,
                30,
                BLACK);
        EndMode2D();
    }
    else if (state == 2)
    {
        BeginMode2D(camera);
        DrawText("Gameplay:", 20, 30, 40, BLUE);
        DrawText("WASD/Arrow keys/left joystick - move", 20, 100, 30, BLACK);
        DrawText("Space/Cross - Jump", 20, 130, 30, BLACK);
        DrawText("Z/Circle - Interact", 20, 160, 30, BLACK);
        DrawText("R/Start - Go to beginning", 20, 190, 30, BLACK);
        DrawText("Ctrl+R/O/Select - Restart", 20, 220, 30, BLACK);
        DrawText("Main Menu:", 20, 260, 40, BLUE);
        DrawText("Left-click/Z/Circle - Click", 20, 330, 30, BLACK);
        DrawText("Scroll wheel/Left joystick - Scroll", 20, 360, 30, BLACK);
        DrawText("Z/Circle - Close", 20, 390, 30, BLACK);
        DrawText("Mouse/Left joystick/Arrow keys\n - Select button",
                 20,
                 420,
                 30,
                 BLACK);
        EndMode2D();
    }
}

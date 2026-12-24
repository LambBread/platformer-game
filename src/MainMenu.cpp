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

static void DrawTextCenteredRect(const char* text,
                                 Rectangle   rect,
                                 int         fontSize,
                                 bool        hovered)
{
    int textWidth = MeasureText(text, fontSize);

    int textX = static_cast<int>(
            rect.x + (rect.width - static_cast<float>(textWidth)) / 2.0f);
    int textY = static_cast<int>(
            rect.y + (rect.height - static_cast<float>(fontSize)) / 2.0f);

    DrawRectangleRec(rect, hovered ? LIGHTGRAY : GRAY);
    DrawText(text, textX, textY, fontSize, BLACK);
}

namespace cd
{
    void MainMenu::OnCreate()
    {
        constexpr float X_TILES = 11.0f;
        constexpr float Y_TILES = 9.0f;
        playButton              = {2.0f * (TYPICAL_WIDTH / X_TILES),
                                   3.0f * (TYPICAL_HEIGHT / Y_TILES),
                                   7.0f * (TYPICAL_WIDTH / X_TILES),
                                   (TYPICAL_HEIGHT / Y_TILES)};
        creditButton            = {2.0f * (TYPICAL_WIDTH / X_TILES),
                                   7.0f * (TYPICAL_HEIGHT / Y_TILES),
                                   7.0f * (TYPICAL_WIDTH / X_TILES),
                                   (TYPICAL_HEIGHT / Y_TILES)};
        title = {2.0f * (TYPICAL_WIDTH / X_TILES), (TYPICAL_HEIGHT / Y_TILES)};
        controlsButton = {2.0f * (TYPICAL_WIDTH / X_TILES),
                          5.0f * (TYPICAL_HEIGHT / Y_TILES),
                          7.0f * (TYPICAL_WIDTH / X_TILES),
                          (TYPICAL_HEIGHT / Y_TILES)};
        // srcLink =

        camera.offset   = {0, 0};
        camera.target   = {0, 0};
        camera.rotation = 0.0f;
        camera.zoom     = 1.0f;
    }

    void MainMenu::OnUpdate(float fDeltaTime)
    {
        constexpr float TIMER_INTERVAL = 0.25f;
        timer += fDeltaTime;
        // if(IsWindowResized())
        //{
        //     OnCreate();
        // }
        if ((CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y, > 0.95f) &&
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
        if ((CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y, < -0.95f) &&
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
            if (CheckCollisionPointRec(virtMouse, playButton))
            {
                currentButtonHovered = 1;
                usingMouse           = true;
            }
            if ((currentButtonHovered == 1 && CD_PRESSING_Z) ||
                (CheckCollisionPointRec(virtMouse, playButton) &&
                 IsMouseButtonDown(MOUSE_BUTTON_LEFT)))
            {
                inMainMenu = false;
            }

            if (CheckCollisionPointRec(virtMouse, creditButton))
            {
                currentButtonHovered = 3;
                usingMouse           = true;
            }
            if ((currentButtonHovered == 3 && CD_PRESSING_Z) ||
                (CheckCollisionPointRec(virtMouse, creditButton) &&
                 IsMouseButtonDown(MOUSE_BUTTON_LEFT)))
            {
                state  = 1;
                inMenu = true;
            }

            if (CheckCollisionPointRec(virtMouse, controlsButton))
            {
                currentButtonHovered = 2;
                usingMouse           = true;
            }
            if ((currentButtonHovered == 2 && CD_PRESSING_Z) ||
                (CheckCollisionPointRec(virtMouse, controlsButton) &&
                 IsMouseButtonDown(MOUSE_BUTTON_LEFT)))
            {
                state  = 2;
                inMenu = true;
            }

            if (!CheckCollisionPointRec(virtMouse, playButton) &&
                !CheckCollisionPointRec(virtMouse, creditButton) &&
                !CheckCollisionPointRec(virtMouse, controlsButton) &&
                usingMouse)
            {
                currentButtonHovered = 0;
            }
        }
        else
        {
            Vector2 scroll = GetMouseWheelMoveV();
            if (CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y, > 0.2f))
            {
                scroll = {0.0f, -0.1f};
            }
            if (CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y, < -0.2f))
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
            DrawText("Cube    Dungeon",
                     static_cast<int>(title.x),
                     static_cast<int>(title.y),
                     50,
                     WHITE);
        }
        else if (state == 1)
        {
            BeginMode2D(camera);
            DrawText(cdName.c_str(), 20, 30, 30, BLACK);
            DrawText(creator.c_str(), 20, 90, 30, BLACK);
            DrawText(
                    R"(Uses raylib by raysan5,
  under zlib license. 
View its source code at
  https://github.com/raysan5/raylib.)",
                    20,
                    150,
                    30,
                    BLACK);
            DrawText(R"(Cube Dungeon is free software
  under the GNU GPLv3 or later.
View its source code at
  https://github.com/LambBread/
  platformer-game.)",
                     20,
                     300,
                     30,
                     BLACK);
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
<https://www.gnu.org/licenses/>.

Press Z to close the menu.)",
                    20,
                    480,
                    30,
                    BLACK);
            EndMode2D();
        }
        else if (state == 2)
        {
            BeginMode2D(camera);
            DrawText("Gameplay:", 20, 0, 40, BLUE);
            DrawText(
                    R"(WASD/Arrow keys/left joystick - Move
Space/Cross - Jump
Z/Circle - Interact
    - Talk with NPCs, go back a level, 
      destroy enemies
R/Start - Go to beginning
O/Select - Restart)",
                    20,
                    70,
                    30,
                    BLACK);
            DrawText("Main Menu:", 20, 320, 40, BLUE);
            DrawText(
                    R"(Left-click/Z/Circle - Click
Scroll wheel/Left joystick - Scroll
Z/Circle - Close menu
Mouse/Left joystick/Arrow keys
  - Select button

Press Z to close this menu)",
                    20,
                    390,
                    30,
                    BLACK);
            EndMode2D();
        }
    }
} // namespace cd

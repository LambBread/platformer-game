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

// could move to utils?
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

static std::string WrapText(const std::string& str, int fontSize, int maxWidth)
{
    std::istringstream paragraphs(str);
    std::string        paragraph;
    std::string        wrappedText;
    bool               firstParagraph = true;

    while (std::getline(paragraphs, paragraph))
    {
        if (!firstParagraph)
        {
            wrappedText += "\n";
        }
        firstParagraph = false;

        std::istringstream words(paragraph);
        std::string        word;
        std::string        currentLine;
        while (words >> word)
        {
            std::string testLine =
                    currentLine.empty() ? word : currentLine + " " + word;
            int lineWidth = MeasureText(testLine.c_str(), fontSize);
            if (lineWidth > maxWidth && !currentLine.empty())
            {
                wrappedText += currentLine + "\n";
                currentLine = word;
            }
            else
            {
                currentLine = testLine;
            }
        }
        wrappedText += currentLine;
    }
    return wrappedText;
}

namespace cd
{
    void MainMenu::OnCreate()
    {
        // very hacky
        // TODO: make less hard-coded

        playButton   = {2.0f * (TYPICAL_WIDTH / X_TILES),
                        3.0f * (TYPICAL_HEIGHT / Y_TILES),
                        7.0f * (TYPICAL_WIDTH / X_TILES),
                        (TYPICAL_HEIGHT / Y_TILES)};
        creditButton = {2.0f * (TYPICAL_WIDTH / X_TILES),
                        7.0f * (TYPICAL_HEIGHT / Y_TILES),
                        7.0f * (TYPICAL_WIDTH / X_TILES),
                        (TYPICAL_HEIGHT / Y_TILES)};
        title = {2.0f * (TYPICAL_WIDTH / X_TILES), (TYPICAL_HEIGHT / Y_TILES)};
        controlsButton = {2.0f * (TYPICAL_WIDTH / X_TILES),
                          5.0f * (TYPICAL_HEIGHT / Y_TILES),
                          7.0f * (TYPICAL_WIDTH / X_TILES),
                          (TYPICAL_HEIGHT / Y_TILES)};

        camera.offset               = {0.0f, 0.0f};
        camera.target               = {0.0f, 0.0f};
        camera.rotation             = 0.0f;
        camera.zoom                 = 1.0f;
        currentButtonHovered.status = ButtonHoveredEnum::PlayGame;

        std::ifstream      zlibFile("res/licenses/raylib-Zlib.txt");
        std::ifstream      mitFile("res/licenses/tomlplusplus-MIT.txt");
        std::ifstream      gplFile("res/licenses/GPL-3.0-or-later.txt");
        std::ifstream      ccbysaFile("res/licenses/CC-BY-SA-4.0.txt");
        std::ostringstream ss;
        std::string        creator = "By LambBread";
        std::string        cdName  = "Cube Dungeon ";
        cdName += CD_VERSION;
#ifdef CD_CREATOR_REAL_NAME
        creator += " (";
        creator += CD_CREATOR_REAL_NAME;
        creator += ")";
#endif
        creditText += creator + "\n\n";
        creditText += cdName + "\n\n";
        creditText += R"(Uses raylib, under zlib license.
Depending on your build, it may
be a static or a shared library.
View its source code at
  https://github.com/raysan5/raylib.)";
        creditText += "\n\n";
        ss << zlibFile.rdbuf();
        creditText += WrapText(ss.str(), 30, TYPICAL_WIDTH - 20);
        ss.str("");
        creditText += "\n\n";
        creditText += R"(Uses tomlplusplus, under MIT license.
Depending on your build, it may be a 
header-only, static, or shared library.
View its source code at
  https://github.com/marzer/
  tomlplusplus.)";
        creditText += "\n\n";
        ss << mitFile.rdbuf();
        creditText += WrapText(ss.str(), 30, TYPICAL_WIDTH - 20);
        ss.str("");
        creditText += "\n\n";
        creditText += R"(Cube Dungeon is under the
  GNU GPLv3 or later, with
  the game assets under the
  CC-BY-SA 4.0.
View its source code at
  https://github.com/LambBread/
  platformer-game.

Copyright (c) 2026 LambBread.)";
        creditText += "\n\n";
        ss << gplFile.rdbuf();
        creditText += WrapText(ss.str(), 30, TYPICAL_WIDTH - 20);
        ss.str("");
        creditText += "\n\n";
        ss << ccbysaFile.rdbuf();
        creditText += WrapText(ss.str(), 30, TYPICAL_WIDTH - 20);
        ss.str("");
        creditText += "\n\nPress Z to exit.";
    }

    void MainMenu::OnUpdate(float fDeltaTime)
    {
        timer += fDeltaTime;
        if ((CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y,
                                     > CONTROLLER_NEXTBUTTON_THRESHOLD) &&
             timer >= TIMER_INTERVAL) ||
            IsKeyPressed(KEY_DOWN))
        {
            timer      = 0.0f;
            usingMouse = false;
            ++currentButtonHovered.id;
            if (currentButtonHovered.id >= 4)
            {
                currentButtonHovered.id = 1; // main menu button
            }
        }
        if ((CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y,
                                     < -CONTROLLER_NEXTBUTTON_THRESHOLD) &&
             timer >= TIMER_INTERVAL) ||
            IsKeyPressed(KEY_UP))
        {

            timer = 0.0f;
            --currentButtonHovered.id;
            usingMouse = false;
            if (currentButtonHovered.id <= 0)
            {
                currentButtonHovered.id = 3; // credits
            }
        }

        if (!inMenu)
        {
            if (CheckCollisionPointRec(virtMouse, playButton))
            {
                currentButtonHovered.status = ButtonHoveredEnum::PlayGame;
                usingMouse                  = true;
            }
            if ((currentButtonHovered.status == ButtonHoveredEnum::PlayGame &&
                 CD_PRESSING_Z) ||
                (CheckCollisionPointRec(virtMouse, playButton) &&
                 IsMouseButtonDown(MOUSE_BUTTON_LEFT)))
            {
                inMainMenu = false;
            }

            if (CheckCollisionPointRec(virtMouse, creditButton))
            {
                currentButtonHovered.status = ButtonHoveredEnum::Credits;
                usingMouse                  = true;
            }
            if ((currentButtonHovered.status == ButtonHoveredEnum::Credits &&
                 CD_PRESSING_Z) ||
                (CheckCollisionPointRec(virtMouse, creditButton) &&
                 IsMouseButtonDown(MOUSE_BUTTON_LEFT)))
            {
                state         = State::Credits;
                inMenu        = true;
                camera.target = {0.0f, 0.0f};
            }

            if (CheckCollisionPointRec(virtMouse, controlsButton))
            {
                currentButtonHovered.status = ButtonHoveredEnum::Controls;
                usingMouse                  = true;
            }
            if ((currentButtonHovered.status == ButtonHoveredEnum::Controls &&
                 CD_PRESSING_Z) ||
                (CheckCollisionPointRec(virtMouse, controlsButton) &&
                 IsMouseButtonDown(MOUSE_BUTTON_LEFT)))
            {
                state         = State::Controls;
                inMenu        = true;
                camera.target = {0.0f, 0.0f};
            }

            if (!CheckCollisionPointRec(virtMouse, playButton) &&
                !CheckCollisionPointRec(virtMouse, creditButton) &&
                !CheckCollisionPointRec(virtMouse, controlsButton) &&
                usingMouse)
            {
                currentButtonHovered.status = ButtonHoveredEnum::None;
            }
        }
        // in menu
        else
        {
            Vector2 scroll = GetMouseWheelMoveV();
            if (CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y,
                                        > CONTROLLER_SCROLL_THRESHOLD))
            {
                scroll = {0.0f, -CONTROLLER_SCROLL};
            }
            if (CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y,
                                        < -CONTROLLER_SCROLL_THRESHOLD))
            {
                scroll = {0.0f, CONTROLLER_SCROLL};
            }
            camera.target.x += SCROLL_SPEED * scroll.x * fDeltaTime;
            camera.target.y -= SCROLL_SPEED * scroll.y * fDeltaTime;
            if (CD_PRESSING_Z)
            {
                state  = State::MainMenu;
                inMenu = false;
            }
        }
    }

    void MainMenu::OnDraw()
    {
        // TODO: make less hard-coded
        constexpr int fontSize      = 40;
        constexpr int itemsFontSize = 30;
        constexpr int leftOffset    = 20;
        constexpr int titleSize     = 50;

        if (state == State::MainMenu)
        {
            DrawTextCenteredRect("Play Game",
                                 playButton,
                                 fontSize,
                                 currentButtonHovered.status ==
                                         ButtonHoveredEnum::PlayGame);
            DrawTextCenteredRect("Credits",
                                 creditButton,
                                 fontSize,
                                 currentButtonHovered.status ==
                                         ButtonHoveredEnum::Credits);
            DrawTextCenteredRect("Controls",
                                 controlsButton,
                                 fontSize,
                                 currentButtonHovered.status ==
                                         ButtonHoveredEnum::Controls);
            DrawText("Cube    Dungeon",
                     static_cast<int>(title.x),
                     static_cast<int>(title.y),
                     titleSize,
                     WHITE);
        }
        else if (state == State::Credits)
        {
            BeginMode2D(camera);
            DrawText(creditText.c_str(),
                     leftOffset,
                     itemsFontSize,
                     itemsFontSize,
                     BLACK);
            // 30px gap
            // DrawText(cdName.c_str(),
            //         leftOffset,
            //         itemsFontSize,
            //         itemsFontSize,
            //         BLACK);
            //// 30px gap
            // DrawText(creator.c_str(),
            //          leftOffset,
            //          itemsFontSize * 3,
            //          itemsFontSize,
            //          BLACK);
            //// 30px gap
            // DrawText(

            //        leftOffset,
            //        itemsFontSize * 5,
            //        itemsFontSize,
            //        BLACK);
            EndMode2D();
        }
        else if (state == State::Controls)
        {
            BeginMode2D(camera);
            // 30px gap
            DrawText("Gameplay:", leftOffset, itemsFontSize, fontSize, BLUE);
            // 40px gap
            DrawText(
                    R"(WASD/Arrow keys/left joystick - Move
Space/Cross - Jump
Z/Circle - Interact
    - Talk with NPCs, go back a level, 
      destroy enemies
R/Start - Go to beginning
O/Select - Restart

Debug Mode:
Keypad Multiply - Enable/disable
Keypad Add - Next level
Keypad Subtract - Previous level
Keypad Divide - Toggle ladders)",
                    leftOffset,
                    itemsFontSize + (2 * fontSize),
                    itemsFontSize,
                    BLACK);
            // 40px gap
            DrawText("Main Menu:",
                     leftOffset,
                     (fontSize * 3) + (itemsFontSize * 14),
                     fontSize,
                     BLUE);
            // 40px gap
            DrawText(
                    R"(Left-click/Z/Circle - Click
Scroll wheel/Left joystick - Scroll
Z/Circle - Close menu
Mouse/Left joystick/Arrow keys
  - Select button

Press Z to close this menu)",
                    leftOffset,
                    (fontSize * 5) + (itemsFontSize * 14),
                    itemsFontSize,
                    BLACK);
            EndMode2D();
        }
    }
} // namespace cd

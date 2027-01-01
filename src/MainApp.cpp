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
#include "MainApp.hpp"

#include "core/pch.hpp"

namespace cd
{

    void MainApp::OnCreate()
    {

        camera.offset     = {TYPICAL_WIDTH / 2.0f, TYPICAL_HEIGHT / 2.0f};
        camera.target     = {player->GetHitbox().x +
                                     player->GetHitbox().width / 2.0f,
                             player->GetHitbox().y +
                                     player->GetHitbox().height / 2.0f};
        camera.rotation   = 0.0f;
        camera.zoom       = 2.0f;
        resources->player = player.get();
        resources->OnCreate();
        player->resources = resources.get();
        player->diabox    = diabox.get();
        diabox->resources = resources.get();
        player->OnCreate();
        mainMenu->OnCreate();
        Image icon = LoadImage("CubeDungeon.png");
        ImageFormat(&icon, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        SetWindowIcon(icon);
        UnloadImage(icon);

        SetTargetFPS(120);
    }
    void MainApp::OnUpdate(float fDeltaTime)
    {
        if (!mainMenu->inMainMenu)
        {
            player->OnUpdate(fDeltaTime);
            resources->OnUpdate(fDeltaTime);
            diabox->OnUpdate(fDeltaTime);

            camera.target = {player->GetHitbox().x +
                                     player->GetHitbox().width / 2.0f,
                             player->GetHitbox().y +
                                     player->GetHitbox().height / 2.0f};
        }
        else
        {
            mainMenu->virtMouse = virtMouse;
            mainMenu->OnUpdate(fDeltaTime);
        }
    }
    void MainApp::OnDraw()
    {
        static constexpr int fontSize = 30;
        ClearBackground(DARKGRAY);
        if (!mainMenu->inMainMenu)
        {
            BeginMode2D(camera);
            player->OnDraw();
            resources->OnDraw();
            EndMode2D();
            diabox->OnDraw();
            DrawText((ToString(resources->GetCoins()) + std::string("/") +
                      ToString(resources->NumCoins()) + " coins")
                             .c_str(),
                     0,
                     40,
                     fontSize,
                     BLACK);
            DrawText((std::string("Level ") +
                      ToString(resources->CurrentLevel() + 1))
                             .c_str(),
                     0,
                     40 + fontSize,
                     fontSize,
                     BLACK);
            if (resources->debugMode)
            {
                DrawText("Debug Mode", 0, 40 + (2 * fontSize), fontSize, BLACK);
            }
        }
        else
        {
            mainMenu->OnDraw();
        }
        DrawFPS(0, 0);
    }
    void MainApp::OnDestroy()
    {
        resources->OnDestroy();
    }
} // namespace cd

#ifdef _WIN32
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
#else
int main()
#endif
{
#ifndef __EMSCRIPTEN
    // std::cout << GetApplicationDirectory();
    ChangeDirectory(GetApplicationDirectory());
    ChangeDirectory("../share/CubeDungeon");
#endif
    // cd::MoveToResDir();
    cd::MainApp app;
    app.Run(cd::TYPICAL_WIDTH, cd::TYPICAL_HEIGHT, "Cube Dungeon");
    return 0;
}

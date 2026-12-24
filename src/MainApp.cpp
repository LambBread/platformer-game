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

// static float ZoomFactor()
//{
//     int width  = GetScreenWidth();
//     int height = GetScreenHeight();
//     if (width <= 0 || height <= 0)
//     {
//         return 1.0f;
//     }
//
//     double scaleX =
//             static_cast<float>(width) / static_cast<float>(TYPICAL_WIDTH);
//     double scaleY =
//             static_cast<float>(height) / static_cast<float>(TYPICAL_HEIGHT);
//
//     return (width <= TYPICAL_WIDTH && height <= TYPICAL_HEIGHT)
//                    ? 1.0f
//                    : (std::min(scaleX, scaleY) * 1.0f);
// }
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
        SetTargetFPS(120);
    }
    void MainApp::OnUpdate(float fDeltaTime)
    {
        if (!mainMenu->inMainMenu)
        {
            player->OnUpdate(fDeltaTime);
            resources->OnUpdate(fDeltaTime);
            diabox->OnUpdate(fDeltaTime);

            // if(IsWindowResized())
            //{
            // camera.offset   = {GetScreenWidth() / 2.0f, GetScreenHeight()
            // / 2.0f};
            // }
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
        ClearBackground(DARKGRAY);
        if (!mainMenu->inMainMenu)
        {
            // camera.zoom = 2.0f * ZoomFactor();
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
                     30,
                     BLACK);
            DrawText((std::string("Level ") +
                      ToString(resources->CurrentLevel() + 1))
                             .c_str(),
                     0,
                     70,
                     30,
                     BLACK);
            if (resources->debugMode)
            {
                DrawText("Debug Mode", 0, 100, 30, BLACK);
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

namespace fs = std::filesystem;

int main(int argc, char** argv)
{
    (void)argv;
    (void)argc;
// TODO: macOS, BSD support
#ifndef __EMSCRIPTEN__
    if (argc > 0)
    {
        fs::path exePath;
#    ifdef __linux__
        exePath = fs::canonical("/proc/self/exe");
#    elif defined(_WIN32)
        std::vector<wchar_t> buffer(MAX_PATH);
        while (true)
        {
            DWORD length =
                    GetModuleFileNameW(nullptr,
                                       buffer.data(),
                                       static_cast<DWORD>(buffer.size()));
            if (length == 0)
            {
                throw std::runtime_error("GetModuleFileNameW failed");
            }
            if (length < buffer.size())
            {
                exePath = fs::canonical(
                        fs::path(buffer.data(), buffer.data() + length));
                break;
            }
            buffer.resize(buffer.size() * 2);
        }
#    endif
        fs::path exeDir = exePath.parent_path();
        exeDir /= "../share/CubeDungeon";
        fs::current_path(exeDir);
        // std::cout << "Executable Directory: " << exeDir << '\n';
    }
#endif
    cd::MainApp app;
    app.Run(TYPICAL_WIDTH, TYPICAL_HEIGHT, "Cube Dungeon");
    return 0;
}
// RAYAPP_MAIN(MainApp, TYPICAL_WIDTH, TYPICAL_HEIGHT, "Game")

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
#include "App.hpp"

#include "pch.hpp"
namespace cd
{
    void App::Run(int width, int height, const std::string& title)
    {
        SetConfigFlags(FLAG_WINDOW_RESIZABLE);
        OnBeforeCreate();
        InitWindow(width, height, title.c_str());
        OnCreate();
        RenderTexture2D target = LoadRenderTexture(width, height);
        while (!WindowShouldClose())
        {
            int winWidth  = GetScreenWidth();
            int winHeight = GetScreenHeight();

            float scale;
            if (width == 0 || height == 0)
            {
                scale = 1.0f; // fallback
            }
            scale              = fminf(static_cast<float>(winWidth) /
                                  static_cast<float>(width),
                          static_cast<float>(winHeight) /
                                  static_cast<float>(height));
            float   destWidth  = static_cast<float>(width) * scale;
            float   destHeight = static_cast<float>(height) * scale;
            float   destX = (static_cast<float>(winWidth) - destWidth) * 0.5f;
            float   destY = (static_cast<float>(winHeight) - destHeight) * 0.5f;
            Vector2 mouse = GetMousePosition();
            virtMouse = {(mouse.x - destX) / scale, (mouse.y - destY) / scale};

            OnUpdate(GetFrameTime());
            BeginTextureMode(target);
            OnDraw();
            EndTextureMode();
            BeginDrawing();
            ClearBackground(BLACK);
            Rectangle source = {0.0f,
                                0.0f,
                                static_cast<float>(target.texture.width),
                                -static_cast<float>(target.texture.height)};
            Rectangle dest   = {destX, destY, destWidth, destHeight};
            DrawTexturePro(target.texture,
                           source,
                           dest,
                           {0.0f, 0.0f},
                           0.0f,
                           WHITE);
            EndDrawing();
        }
        OnDestroy();
        UnloadRenderTexture(target);
        CloseWindow();
        OnAfterDestroy();
    }
} // namespace cd

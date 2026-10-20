#include "App.hpp"

#include <raylib.h>

#include "pch.hpp"
void App::Run(int width, int height, const std::string& title)
{
    OnBeforeCreate();
    InitWindow(width, height, title.c_str());
    OnCreate();
    while (!WindowShouldClose())
    {
        OnUpdate(GetFrameTime());
        BeginDrawing();
        OnDraw();
        EndDrawing();
    }
    OnDestroy();
    CloseWindow();
    OnAfterDestroy();
}

#include "App.hpp"

#include <raylib.h>
#define LOOP_THROUGH(x)                                                        \
    for (auto& e : m_Layers)                                                   \
    {                                                                          \
        if (e->IsEnabled())                                                    \
        {                                                                      \
            x                                                                  \
        }                                                                      \
    }
void App::Run(int width, int height, const std::string& title)
{
    OnBeforeCreate();
    LOOP_THROUGH(e->OnBeforeCreate();)
    InitWindow(width, height, title.c_str());
    OnCreate();
    LOOP_THROUGH(e->OnCreate();)
    while (!WindowShouldClose())
    {
        OnUpdate(GetFrameTime());
        LOOP_THROUGH(e->OnUpdate(GetFrameTime());)
        BeginDrawing();
        OnDraw();
        LOOP_THROUGH(e->OnDraw();)
        EndDrawing();
    }
    OnDestroy();
    LOOP_THROUGH(e->OnDestroy();)
    CloseWindow();
    OnAfterDestroy();
    LOOP_THROUGH(e->OnAfterDestroy();)
}

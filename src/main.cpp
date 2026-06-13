#include "App.hpp"

//plan: multi-level platformer?

class MainApp : public App
{
    void OnCreate()
    {
        SetTargetFPS(75);
    }
    void OnUpdate(float fDeltaTime)
    {
        
    }
    void OnDraw()
    {
        ClearBackground(WHITE);
    }
};

RAYAPP_MAIN(MainApp, 800, 600, "Game")

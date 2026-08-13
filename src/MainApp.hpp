#pragma once
#include "App.hpp"
#include "Level.hpp"
#include <functional>

class MainApp : public App
{
public:
    void OnCreate() override;
    void OnUpdate(float fDeltaTime) override;
    void OnDraw() override;
    void OnDestroy() override;

private:
    void               Movement(float fDeltaTime);
    void               MoveAngle(float angle, float px);
    void GoHome();
    void ClearTileTouching(char tile, const std::function<void()>& func);
    std::vector<Level> m_Lvls;
    Rectangle          m_Player    = {150, 250, 40, 40};
    Camera2D           camera      = {0};
    bool               onGround    = false;
    bool              canWallJump = true;
    int                level       = 4;
    int greatestLevel = 4;
    int coins = 0;
    Vector2            velocity    = {0};
        std::vector<Texture2D> m_Textures;
    Texture2D          tileTex;
    Texture2D coinTex;
    Texture2D nextTex;
};

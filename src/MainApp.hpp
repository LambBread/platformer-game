#pragma once
#include <functional>

#include "App.hpp"
#include "Level.hpp"

class MainApp : public App
{
public:
    void OnCreate() override;
    void OnUpdate(float fDeltaTime) override;
    void OnDraw() override;
    void OnDestroy() override;

private:
    void Movement(float fDeltaTime);
    void MoveAngle(float angle, float px);
    void GoHome();
    void ClearTileTouching(char tile, const std::function<void()>& func);
    std::vector<Level>     m_Lvls;
    Rectangle              m_Player      = {150, 250, 40, 40};
    Camera2D               camera        = {0};
    bool                   onGround      = false;
    bool                   canWallJump   = true;
    int                    level         = 9;
    //int                    greatestLevel = 0;
    std::vector<int>                    coins;
    Vector2                velocity      = {0};
    std::vector<Texture2D> m_Textures;
    static constexpr float SPEED        = 1000.0f;
    static constexpr float GRAVITY      = 700.0f;
    static constexpr float JUMP_SPEED   = 400.0f;
    static constexpr float VELOCITY_MAX = 2000.0f;
    static constexpr float FRICTION     = 6.0f;
    static constexpr float SMASH_SPEED  = 100.0f;
    static constexpr int NUM_LEVELS =  10;
};

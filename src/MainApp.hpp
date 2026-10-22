#pragma once
#include "App.hpp"
#include "Level.hpp"
#include "Resources.hpp"
#include "Textbox.hpp"
#include "pch.hpp"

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
    void ClearTileTouching(char                         tile,
                           const std::function<void()>& func,
                           bool                         condition = true);
    // std::vector<Level>     m_Lvls;
    // std::vector<Texture2D> m_Textures;
    // std::vector<int>       coins;
    std::unique_ptr<Resources> resources    = std::make_unique<Resources>();
    std::unique_ptr<Textbox>   textbox      = std::make_unique<Textbox>();
    Rectangle                  m_Player     = {150, 250, 40, 40};
    Camera2D                   camera       = {0};
    Vector2                    velocity     = {0};
    bool                       onGround     = false;
    bool                       canWallJump  = true;
    bool                       hasLadderKey = true;
    // int                    level        = 0;
    static constexpr float SPEED        = 1000.0f;
    static constexpr float GRAVITY      = 700.0f;
    static constexpr float JUMP_SPEED   = 400.0f;
    static constexpr float VELOCITY_MAX = 2000.0f;
    static constexpr float FRICTION     = 6.0f;
    static constexpr float SMASH_SPEED  = 100.0f;
};

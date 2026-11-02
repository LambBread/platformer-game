#pragma once
#include "Entity.hpp"
#include "Textbox.hpp"
#include "pch.hpp"

class Player : public Entity
{
public:
    void OnDraw() override;
    void OnCreate() override;
    void OnUpdate(float fDeltaTime) override;

    Textbox* textbox;

private:
    void                   OnMaxSpeed() override;
    void                   SmashLogicHoriz() override;
    void                   SmashLogicVerti() override;
    void                   MovementControls(float fDeltaTime) override;
    void                   GoHome();
    void                   ClearTileTouching(char                         tile,
                                             const std::function<void()>& func,
                                             bool                         condition = true);
    static constexpr float SMASH_SPEED = 100.0f;
    static constexpr float JUMP_SPEED  = 400.0f;
    static constexpr float SPEED       = 1000.0f;
};

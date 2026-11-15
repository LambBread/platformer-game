#pragma once
#include "Entity.hpp"
#include "core/pch.hpp"

class Player;
class Level;
class Enemy : public Entity
{
public:
    Enemy() = default;
    void    OnCreate() override;
    void    OnUpdate(float fDeltaTime) override;
    void    OnDraw() override;
    void    RandomPosition(Level* lev);
    Player* player;

private:
    inline void OnMaxSpeed() override
    {
        // std::cout << "ded\n";
        Disable();
    }
    inline void SmashLogicHoriz() override
    {
    }
    inline void SmashLogicVerti() override
    {
    }
    int                    GetChoice();
    void                   MovementControls(float fDeltaTime) override;
    float                  timer         = 0.0f;
    int                    currentChoice = 0;
    float                  waitTime      = 0.2f;
    static constexpr float SMASH_SPEED   = 100.0f;
    static constexpr float JUMP_SPEED    = 400.0f;
    static constexpr float SPEED         = 1000.0f;
};

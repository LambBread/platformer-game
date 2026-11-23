#pragma once
#include "Entity.hpp"
#include "core/pch.hpp"

class Player;
class Level;
enum class EnemyChoice
{
    Idle      = 0,
    Left      = 1,
    Right     = 2,
    Jump      = 3,
    JumpLeft  = 4,
    JumpRight = 5
};
class Enemy : public Entity
{
public:
    Enemy() = default;
    void        OnCreate() override;
    void        OnUpdate(float fDeltaTime) override;
    void        OnDraw() override;
    void        RandomPosition(Level* lev);
    Player*     player;
    inline void OnMaxSpeed() override
    {
        dying = true;
    }

private:
    void                   SmashLogicHoriz() override;
    void                   SmashLogicVerti() override;
    EnemyChoice            GetChoice();
    void                   MovementControls(float fDeltaTime) override;
    float                  timer         = 0.0f;
    EnemyChoice            currentChoice = EnemyChoice::Idle;
    float                  waitTime      = 0.2f;
    float                  deathTimer    = 0.0f;
    bool                   dying         = false;
    static constexpr float SMASH_SPEED   = 100.0f;
    static constexpr float JUMP_SPEED    = 400.0f;
    static constexpr float DEATH_TIME    = 0.3f;
    float                  speed         = 1000.0f;
};

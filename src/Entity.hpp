#pragma once
#include "Layer.hpp"
// #include "Resources.hpp"
#include "pch.hpp"

class Resources;
class Entity : public Layer
{
public:
    virtual ~Entity() = default;
    virtual void      OnCreate() override;
    virtual void      OnUpdate(float fDeltaTime) override;
    virtual void      OnDraw() override;
    inline Rectangle& GetHitbox()
    {
        return hitbox;
    }
    Resources* resources;

protected:
    Entity()                                                  = default;
    virtual void           OnMaxSpeed()                       = 0;
    virtual void           SmashLogicHoriz()                  = 0;
    virtual void           SmashLogicVerti()                  = 0;
    virtual void           MovementControls(float fDeltaTime) = 0;
    void                   Movement(float fDeltaTime);
    void                   MoveAngle(float angle, float px);
    Rectangle              hitbox       = {100, 700, 40, 40};
    Vector2                velocity     = {0};
    bool                   hasLadderKey = false;
    bool                   onGround     = false;
    bool                   canWallJump  = true;
    static constexpr float GRAVITY      = 700.0f;
    static constexpr float FRICTION     = 6.0f;
    static constexpr float VELOCITY_MAX = 2000.0f;
};

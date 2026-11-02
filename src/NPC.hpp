#pragma once
#include "Entity.hpp"
#include "pch.hpp"

class NPC : public Entity
{
public:
    NPC() = default;
    void OnCreate() override;
    void OnDraw() override;

private:
    int         type = 17;
    inline void OnMaxSpeed() override
    {
    }
    inline void SmashLogicHoriz() override
    {
    }
    inline void SmashLogicVerti() override
    {
    }
    inline void MovementControls(float) override
    {
    }
};

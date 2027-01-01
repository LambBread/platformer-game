/*
    Copyright (c) 2026 LambBread

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */
#pragma once
// #include "Resources.hpp"
#include "core/pch.hpp"

namespace cd
{
    class Resources;
    struct Tile;
    class Entity : public Layer
    {
    public:
        virtual ~Entity() = default;
        virtual void      OnCreate() override;
        virtual void      OnUpdate(float fDeltaTime) override;
        virtual void      OnDraw() override;
        virtual void      OnMaxSpeed() = 0;
        inline Rectangle& GetHitbox()
        {
            return hitbox;
        }
        Resources* resources;

    protected:
        Entity()                                                  = default;
        virtual void           SmashLogicHoriz()                  = 0;
        virtual void           SmashLogicVerti()                  = 0;
        virtual void           MovementControls(float fDeltaTime) = 0;
        void                   Movement(float fDeltaTime);
        void                   MoveAngle(int axis, float px);
        bool                   NearWall();
        bool                   NearLedge();
        bool                   AboveFloor();
        void                   ClearTileTouching(char                              tile,
                                                 const std::function<void(Tile&)>& func,
                                                 bool condition = true);
        bool                   NearLeftWall();
        bool                   NearRightWall();
        bool                   NearLeftLedge();
        bool                   NearRightLedge();
        Rectangle              hitbox       = {100, 700, 40, 40};
        Vector2                velocity     = {0.0f, 0.0f};
        bool                   hasLadderKey = false;
        bool                   onGround     = false;
        bool                   canWallJump  = true;
        bool                   isBlinking   = false;
        static constexpr float GRAVITY      = 700.0f;
        // static constexpr float FRICTION      = 6.0f;
        static constexpr float VELOCITY_MAX = 2000.0f;
        // static constexpr float LADDER_SMOOTH = 15.0f;
        static constexpr float LADDER_SMOOTH = 0.01f;
        static constexpr float FRICTION      = 0.0035f;
        static constexpr float WALLJUMP_BUMP = 4.0f;
        static constexpr float X_BOUNCINESS  = 0.4f;
        static constexpr float Y_BOUNCINESS  = 0.1f;

    private:
        static constexpr float STUCK_FIX      = 300.0f;
        static constexpr float DISTANCE_CHECK = 5.0f;
        static constexpr float BLINK_WAIT     = 5.0f;
        static constexpr float BLINK_TIME     = 0.08f;
        static constexpr int   MAX_STEPS      = 30;
        float                  blinkTimer     = 0.0f;
    };
} // namespace cd

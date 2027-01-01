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
#include "Entity.hpp"

#include "Level.hpp"
#include "Resources.hpp"
#include "core/pch.hpp"
namespace cd
{
    void Entity::OnCreate()
    {
    }

    void Entity::OnUpdate(float fDeltaTime)
    {
        Movement(fDeltaTime);
        blinkTimer += fDeltaTime;
        if (blinkTimer >= BLINK_WAIT && !isBlinking)
        {
            isBlinking = true;
            blinkTimer = 0.0f;
        }
        if (blinkTimer >= BLINK_TIME && isBlinking)
        {
            isBlinking = false;
            blinkTimer = 0.0f;
        }
    }

    bool Entity::NearWall()
    {
        return NearLeftWall() || NearRightWall();
    }
    bool Entity::NearLeftWall()
    {
        Rectangle newHit = hitbox;
        newHit.x -= DISTANCE_CHECK;
        return resources->GetLevel().TouchingSolid(newHit);
    }
    bool Entity::NearRightWall()
    {
        Rectangle newHit = hitbox;
        newHit.x += DISTANCE_CHECK;
        return resources->GetLevel().TouchingSolid(newHit);
    }
    bool Entity::NearLeftLedge()
    {
        Rectangle newHit = hitbox;
        newHit.y += DISTANCE_CHECK;
        newHit.x -= DISTANCE_CHECK;
        return (!resources->GetLevel().TouchingSolid(newHit)) && onGround;
    }

    bool Entity::NearRightLedge()
    {
        Rectangle newHit = hitbox;
        newHit.y += DISTANCE_CHECK;
        newHit.x += DISTANCE_CHECK;
        return (!resources->GetLevel().TouchingSolid(newHit)) && onGround;
    }

    bool Entity::NearLedge()
    {
        return NearLeftLedge() || NearRightLedge();
    }

    bool Entity::AboveFloor()
    {
        Rectangle newHit = hitbox;
        int       i      = 0;
        while (!resources->GetLevel().TouchingSolid(newHit) && i <= MAX_STEPS)
        {
            newHit.y += DISTANCE_CHECK;
            ++i;
        }
        if (!resources->GetLevel().TouchingSolid(newHit))
        {
            return false;
        }
        return true;
    }

    void Entity::ClearTileTouching(char                              tile,
                                   const std::function<void(Tile&)>& func,
                                   bool                              condition)
    {
        for (auto& e : resources->GetLevel().GetMap())
        {
            if (e.type == tile && CheckCollisionRecs(hitbox, e.rect) &&
                condition)
            {
                e.type = ' ';
                func(e);
            }
        }
    }

    void Entity::OnDraw()
    {
        DrawRectangleRec(hitbox, BLUE);
    }

    void Entity::Movement(float fDeltaTime)
    {
        MovementControls(fDeltaTime);
        if (velocity.y > 0.0f)
        {
            onGround = false;
        }
        if (resources->GetLevel().Touching(hitbox, 'l') && hasLadderKey)
        {
            onGround = true;
            // velocity.y *= (1.0f - LADDER_SMOOTH * fDeltaTime);
            velocity.y *= powf(LADDER_SMOOTH, fDeltaTime);
        }
        else
        {
            velocity.y += GRAVITY * fDeltaTime;
        }
        if (velocity.y > VELOCITY_MAX ||
            resources->GetLevel().Touching(hitbox, 'x'))
        {
            OnMaxSpeed();
        }
        // velocity.x *= (1.0f - FRICTION * fDeltaTime);
        velocity.x *= powf(FRICTION, fDeltaTime);
        MoveAngle(1, velocity.y * fDeltaTime);
        MoveAngle(0, velocity.x * fDeltaTime);

        if (resources->GetLevel().TouchingSolid(hitbox))
        {
            // move up
            hitbox.y -= STUCK_FIX * fDeltaTime;
        }
    }

    void Entity::MoveAngle(int axis, float px)
    {
        // axis 1 = vertical
        // 0 = horizontal

        Vector2 lastPos = {hitbox.x, hitbox.y};
        hitbox.x += (axis == 0) ? px : 0.0f;
        if (resources->GetLevel().TouchingSolid(hitbox))
        {
            // smashing logic

            SmashLogicHoriz();

            hitbox.x = lastPos.x;
            velocity.x *= -X_BOUNCINESS;
            if (canWallJump && !onGround)
            {
                onGround    = true;
                canWallJump = false;
            }
        }
        hitbox.y += (axis == 1) ? px : 0.0f;
        if (resources->GetLevel().TouchingSolid(hitbox))
        {
            // smashing logic

            SmashLogicVerti();

            hitbox.y = lastPos.y;

            // if not hitting ceiling
            if (velocity.y >= 0.0f)
            {
                onGround    = true;
                canWallJump = true;
            }
            velocity.y *= -Y_BOUNCINESS;
            // velocity.y = 0.0f;
        }
    }
} // namespace cd

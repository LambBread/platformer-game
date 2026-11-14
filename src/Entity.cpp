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

#include "Resources.hpp"
#include "core/pch.hpp"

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
        velocity.y *= (1 - 5 * fDeltaTime);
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
    // if (!resources->GetLevel().Touching(hitbox, 'l') || !hasLadderKey)
    //{
    //     velocity.y += GRAVITY * fDeltaTime;
    // }
    // else
    //{
    //     velocity.y *= (1 - 5 * fDeltaTime);
    // }
    velocity.x *= (1 - FRICTION * fDeltaTime);
    MoveAngle(M_PI * 1.5f, velocity.y * fDeltaTime);
    MoveAngle(0, velocity.x * fDeltaTime);
}

void Entity::MoveAngle(float angle, float px)
{
    Vector2 lastPos = {hitbox.x, hitbox.y};
    hitbox.x += px * cosf(angle);
    if (resources->GetLevel().TouchingSolid(hitbox))
    {
        // smashing logic

        // if (velocity.x >= SMASH_SPEED || velocity.x <= -SMASH_SPEED)
        //{
        //     ClearTileTouching('!', [&]() { velocity.x = 0.0f; });
        // }
        // if (velocity.x >= SMASH_SPEED)
        //{
        //     ClearTileTouching('>', [&]() { velocity.x = 0.0f; });
        // }
        // if (velocity.x <= -SMASH_SPEED)
        //{
        //     ClearTileTouching('<', [&]() { velocity.x = 0.0f; });
        // }
        SmashLogicHoriz();

        hitbox.x = lastPos.x;
        if (canWallJump && !onGround)
        {
            onGround    = true;
            canWallJump = false;
        }
    }
    hitbox.y -= px * sinf(angle);
    if (resources->GetLevel().TouchingSolid(hitbox))
    {
        // smashing logic

        // if (velocity.y >= SMASH_SPEED || velocity.y <= -SMASH_SPEED)
        //{
        //     ClearTileTouching('!', [&]() { velocity.y = 0.0f; });
        // }
        // if (velocity.y >= SMASH_SPEED)
        //{
        //     ClearTileTouching('v', [&]() { velocity.y = 0.0f; });
        // }
        // if (velocity.y <= -SMASH_SPEED)
        //{
        //     ClearTileTouching('^', [&]() { velocity.y = 0.0f; });
        // }
        SmashLogicVerti();

        hitbox.y = lastPos.y;

        // if not hitting ceiling
        if (velocity.y >= 0.0f)
        {
            onGround    = true;
            canWallJump = true;
        }
        velocity.y = 0.0f;
    }
}

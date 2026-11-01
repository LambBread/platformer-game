#include "Entity.hpp"

#include "Resources.hpp"
#include "pch.hpp"

void Entity::OnCreate()
{
}

void Entity::OnUpdate(float fDeltaTime)
{
    Movement(fDeltaTime);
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

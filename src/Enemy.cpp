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
#include "Enemy.hpp"

#include "Level.hpp"
#include "Player.hpp"
#include "Resources.hpp"

namespace cd
{
    void Enemy::OnCreate()
    {
        Entity::OnCreate();
        std::uniform_real_distribution<float> dist(800.0f, 1200.0f);
        speed = dist(resources->gen);
    }

    void Enemy::RandomPosition(Level* lev)
    {
        std::uniform_real_distribution<float> distX(lev->minX, lev->maxX);
        std::uniform_real_distribution<float> distY(lev->minY, lev->maxY);
        do
        {
            hitbox.x = distX(resources->gen);
            hitbox.y = distY(resources->gen);
        } while (lev->TouchingSolid(hitbox) || !AboveFloor());
        // std::cout << "HEWWO " << hitbox.x << " " << hitbox.y << "\n";
    }

    void Enemy::SmashLogicVerti()
    {
        if (velocity.y >= SMASH_SPEED || velocity.y <= -SMASH_SPEED)
        {
            ClearTileTouching('!', [&](Tile&) { velocity.y = 0.0f; });
            ClearTileTouching('k',
                              [&](Tile& tile)
                              {
                                  velocity.y = 0.0f;
                                  tile.timer = 0.0f;
                                  tile.type  = 'K';
                              });
        }
        if (velocity.y >= SMASH_SPEED)
        {
            ClearTileTouching('v', [&](Tile&) { velocity.y = 0.0f; });
        }
        if (velocity.y <= -SMASH_SPEED)
        {
            ClearTileTouching('^', [&](Tile&) { velocity.y = 0.0f; });
        }
    }

    void Enemy::SmashLogicHoriz()
    {
        if (velocity.x >= SMASH_SPEED || velocity.x <= -SMASH_SPEED)
        {
            ClearTileTouching('!', [&](Tile&) { velocity.x = 0.0f; });
            ClearTileTouching('k',
                              [&](Tile& tile)
                              {
                                  velocity.x = 0.0f;
                                  tile.timer = 0.0f;
                                  tile.type  = 'K';
                              });
        }
        if (velocity.x >= SMASH_SPEED)
        {
            ClearTileTouching('>', [&](Tile&) { velocity.x = 0.0f; });
        }
        if (velocity.x <= -SMASH_SPEED)
        {
            ClearTileTouching('<', [&](Tile&) { velocity.x = 0.0f; });
        }
    }

    EnemyChoice Enemy::GetChoice()
    {
        constexpr float DETECTION_RANGE = 110.0f;
        constexpr float JUMP_DISTANCE   = 60.0f;
        float           distanceX       = player->GetHitbox().x - hitbox.x;
        float           absDistanceX    = std::abs(distanceX);

        if (absDistanceX > DETECTION_RANGE)
        {
            return EnemyChoice::Idle;
        }

        bool playerIsRight = (distanceX > 0);
        bool isClosePlayer = (absDistanceX < JUMP_DISTANCE);

        bool blockedLeft  = NearLeftWall() || NearLeftLedge();
        bool blockedRight = NearRightWall() || NearRightLedge();

        bool wantLeft = playerIsRight;
        if (blockedLeft && blockedRight)
        {
            return EnemyChoice::Jump;
        }
        if (wantLeft && blockedLeft && !blockedRight)
        {
            wantLeft = false;
        }
        else if (!wantLeft && blockedRight && !blockedLeft)
        {
            wantLeft = true;
        }

        bool shouldJump =
                isClosePlayer || (wantLeft ? blockedLeft : blockedRight);

        if (shouldJump)
        {
            return playerIsRight
                           ? EnemyChoice::JumpLeft
                           : EnemyChoice::JumpRight; // jump away from player
        }
        return playerIsRight ? EnemyChoice::Left
                             : EnemyChoice::Right; // run away
    }

    void Enemy::OnUpdate(float fDeltaTime)
    {
        Entity::OnUpdate(fDeltaTime);

        // std::uniform_int_distribution<int> dist(0, 5);
        std::uniform_real_distribution<float> dist2(0.1f, 0.2f);
        // if((player->GetHitbox().x - hitbox.x) > 40.0f)
        //{
        //     tempChoice = 1;
        // }
        // else if((player->GetHitbox().x - hitbox.x) < -40.0f)
        //{
        //     tempChoice = 2;
        // }
        if (dying)
        {
            deathTimer += fDeltaTime;
            if (deathTimer >= DEATH_TIME)
            {
                Disable();
            }
        }
        timer += fDeltaTime;
        if (timer >= waitTime)
        {
            timer         = 0.0f;
            currentChoice = GetChoice();
            // currentChoice = dist(resources->gen);
            waitTime = dist2(resources->gen);
        }
    }

    void Enemy::OnDraw()
    {
        DrawTextureV(*resources->GetTexture(19),
                     {hitbox.x, hitbox.y},
                     ColorAlpha(WHITE, 1.0f - (deathTimer / DEATH_TIME)));
    }

    void Enemy::MovementControls(float fDeltaTime)
    {
        if (currentChoice == EnemyChoice::Left ||
            currentChoice == EnemyChoice::JumpLeft)
        {
            velocity.x += -speed * fDeltaTime;
        }
        if (currentChoice == EnemyChoice::Right ||
            currentChoice == EnemyChoice::JumpRight)
        {
            velocity.x += speed * fDeltaTime;
        }
        if ((currentChoice == EnemyChoice::Jump ||
             currentChoice == EnemyChoice::JumpLeft ||
             currentChoice == EnemyChoice::JumpRight) &&
            onGround)
        {
            velocity.y = -JUMP_SPEED;
            onGround   = false;
        }
    }
} // namespace cd

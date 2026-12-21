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
#include "Player.hpp"

#include "Resources.hpp"
#include "core/pch.hpp"

namespace cd
{
    void Player::OnCreate()
    {
        GoHome();
    }

    void Player::OnDraw()
    {
        if (!isBlinking)
        {
            DrawTextureV(*(resources->GetTexture(15)),
                         {hitbox.x, hitbox.y},
                         WHITE);
        }
        else
        {
            DrawTextureV(*(resources->GetTexture(18)),
                         {hitbox.x, hitbox.y},
                         WHITE);
        }
    }

    void Player::OnUpdate(float fDeltaTime)
    {
        constexpr float SEMILADDER_TIME = 5.0f;
        Entity::OnUpdate(fDeltaTime);
        // std::cout << NearLedge() << " " << NearWall() << "\n";
        for (auto& e : resources->GetLevel().GetMap())
        {
            if (e.type == 'K')
            {
                if (e.timer >= SEMILADDER_TIME)
                {
                    e.timer = 0.0f;
                    e.type  = 'l';
                    continue;
                }
                e.timer += fDeltaTime;
            }
        }
        if (IsKeyDown(KEY_R) || IsKeyDown(KEY_O) ||
            CD_GAMEPAD_IS_DOWN(GAMEPAD_BUTTON_MIDDLE_RIGHT) ||
            CD_GAMEPAD_IS_DOWN(GAMEPAD_BUTTON_MIDDLE_LEFT))
        {
            GoHome();
        }
    }

    void Player::OnMaxSpeed()
    {
        GoHome();
        PlaySound(*resources->GetSound(3));
    }

    void Player::SmashLogicHoriz()
    {
        if (velocity.x >= SMASH_SPEED || velocity.x <= -SMASH_SPEED)
        {
            ClearTileTouching('!',
                              [&](Tile&)
                              {
                                  velocity.x = 0.0f;
                                  PlaySound(*resources->GetSound(2));
                              });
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
            ClearTileTouching('>',
                              [&](Tile&)
                              {
                                  velocity.x = 0.0f;

                                  PlaySound(*resources->GetSound(2));
                              });
        }
        if (velocity.x <= -SMASH_SPEED)
        {
            ClearTileTouching('<',
                              [&](Tile&)
                              {
                                  velocity.x = 0.0f;

                                  PlaySound(*resources->GetSound(2));
                              });
        }
    }

    void Player::SmashLogicVerti()
    {
        if (velocity.y >= SMASH_SPEED || velocity.y <= -SMASH_SPEED)
        {
            ClearTileTouching('!',
                              [&](Tile&)
                              {
                                  velocity.y = 0.0f;

                                  PlaySound(*resources->GetSound(2));
                              });
            ClearTileTouching('k',
                              [&](Tile& tile)
                              {
                                  PlaySound(*resources->GetSound(2));
                                  velocity.y = 0.0f;
                                  tile.timer = 0.0f;
                                  tile.type  = 'K';
                              });
        }
        if (velocity.y >= SMASH_SPEED)
        {
            ClearTileTouching('v',
                              [&](Tile&)
                              {
                                  velocity.y = 0.0f;
                                  PlaySound(*resources->GetSound(2));
                              });
        }
        if (velocity.y <= -SMASH_SPEED)
        {
            ClearTileTouching('^',
                              [&](Tile&)
                              {
                                  velocity.y = 0.0f;
                                  PlaySound(*resources->GetSound(2));
                              });
        }
    }

    void Player::MovementControls(float fDeltaTime)
    {
        if (GOING_LEFT)
        {
            velocity.x += -speed * fDeltaTime;
        }
        if (GOING_RIGHT)
        {
            velocity.x += speed * fDeltaTime;
        }

        if (GOING_DOWN && resources->GetLevel().Touching(hitbox, 'l') &&
            hasLadderKey)
        {
            velocity.y = JUMP_SPEED;
        }

        if ((GOING_UP ||
             CD_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y, < -0.2)) &&
            resources->GetLevel().Touching(hitbox, 'l') && hasLadderKey)
        {
            velocity.y = -JUMP_SPEED;
        }

        if ((IsKeyDown(KEY_SPACE) || GOING_UP ||
             CD_GAMEPAD_IS_DOWN(GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) &&
            onGround)
        {
            velocity.y = -JUMP_SPEED;
            onGround   = false;
        }

        // if colliding and there exists next level, and got enough coins or
        // returning from backtracking
        if (((resources->GetLevel().Touching(hitbox, '@') &&
              (resources->GetCoins() >= resources->NumCoins())) ||
             (IsKeyPressed(KEY_KP_ADD) && resources->debugMode)) &&
            resources->CurrentLevel() < resources->NumLevels() - 1)
        {
            ++(resources->CurrentLevel());
            GoHome();
        }
        if (resources->GetLevel().Touching(hitbox, '$') &&
            resources->CurrentLevel() < resources->NumLevels() - 10)
        {
            resources->CurrentLevel() += 10;
            GoHome();
        }
        if (IsKeyPressed(KEY_KP_MULTIPLY))
        {
            resources->debugMode = !resources->debugMode;
        }
        if (IsKeyPressed(KEY_KP_DIVIDE) && resources->debugMode)
        {
            hasLadderKey = !hasLadderKey;
        }
        if (resources->GetLevel().Touching(hitbox, '%') &&
            resources->CurrentLevel() >= 10 &&
            (resources->GetCoins() >= resources->NumCoins()))
        {
            resources->CurrentLevel() -= 10;
            GoHome();
        }
        if (((resources->GetLevel().Touching(hitbox, 'p') && CD_PRESSING_Z) ||
             (IsKeyPressed(KEY_KP_SUBTRACT) && resources->debugMode)) &&
            resources->CurrentLevel() > 0)
        {
            --(resources->CurrentLevel());
            GoHome();
        }
        Enemy* touchingEnemy =
                resources->GetLevel().LocateEnemyTouching(hitbox);
        if (CD_PRESSING_Z && touchingEnemy != nullptr)
        {
            touchingEnemy->OnMaxSpeed();
            PlaySound(*resources->GetSound(3));
            speed += SPEED_REWARD;
            resources->GetLevel().speedRewardAccumed += SPEED_REWARD;
            // std::cout << resources->GetLevel().speedRewardAccumed << '\n';
        }
        if (CD_PRESSING_Z && !diabox->waitingForConfirmation &&
            resources->GetLevel().Touching(hitbox, 'i'))
        {
            auto* ptr = resources->GetLevel().LocateTouching(hitbox, 'i');
            if (ptr != nullptr)
            {
                diabox->stringPrinted =
                        resources->GetLevel().GetDialog(ptr->status);
                diabox->Enable();
            }
        }
        ClearTileTouching('c',
                          [&](Tile&)
                          {
                              ++(resources->GetCoins());
                              PlaySound(*resources->GetSound(1));
                          });
        ClearTileTouching(
                'L',
                [&](Tile&)
                {
                    hasLadderKey = true;

                    PlaySound(*resources->GetSound(1));
                },
                resources->GetCoins() >= resources->NumCoins());
    }

    void Player::GoHome()
    {
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        for (const auto& e : resources->GetLevel().GetMap())
        {
            if (e.type == 'h')
            {
                hitbox.x = e.rect.x;
                hitbox.y = e.rect.y;
                // std::cout << hitbox.x << " " << hitbox.y << '\n';
            }
        }
    }
} // namespace cd

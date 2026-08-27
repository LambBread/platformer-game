#include "MainApp.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <unordered_map>

#include "Utils.hpp"
#define GAME_GAMEPAD_IS_DOWN(x)                                                \
    (IsGamepadAvailable(0) ? IsGamepadButtonDown(0, x) : false)
#define GAME_GAMEPAD_GET_MOVEMENT(x, cond)                                     \
    (IsGamepadAvailable(0) ? GetGamepadAxisMovement(0, x) cond : false)
#define GOING_RIGHT                                                            \
    (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D) ||                               \
     GAME_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_X, > 0.2))
#define GOING_LEFT                                                             \
    (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A) ||                                \
     GAME_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_X, < -0.2))
#define GOING_UP (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
#define GOING_DOWN                                                             \
    (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S) ||                                \
     GAME_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y, > 0.2))

constexpr int TYPICAL_WIDTH  = 667;
constexpr int TYPICAL_HEIGHT = 500;

static float ZoomFactor()
{
    int width  = GetScreenWidth();
    int height = GetScreenHeight();
    if (width <= 0 || height <= 0)
    {
        return 1.0f;
    }

    double scaleX =
            static_cast<float>(width) / static_cast<float>(TYPICAL_WIDTH);
    double scaleY =
            static_cast<float>(height) / static_cast<float>(TYPICAL_HEIGHT);

    return (width <= TYPICAL_WIDTH && height <= TYPICAL_HEIGHT)
                   ? 1.0f
                   : (std::max(scaleX, scaleY) * 0.75f);
}

// plan: multi-level platformer?

void MainApp::OnCreate()
{
    m_Textures.push_back(LoadTexture("res/spr/tile.png"));
    m_Textures.push_back(LoadTexture("res/spr/coin.png"));
    m_Textures.push_back(LoadTexture("res/spr/next.png"));
    m_Textures.push_back(LoadTexture("res/spr/prev.png"));
    m_Textures.push_back(LoadTexture("res/spr/home.png"));
    m_Textures.push_back(LoadTexture("res/spr/tile_cracked.png"));
    m_Textures.push_back(LoadTexture("res/spr/tile_left.png"));
    m_Textures.push_back(LoadTexture("res/spr/tile_right.png"));
    m_Textures.push_back(LoadTexture("res/spr/shock.png"));
    m_Textures.push_back(LoadTexture("res/spr/tile_down.png"));
    m_Textures.push_back(LoadTexture("res/spr/tile_up.png"));
    m_Textures.push_back(LoadTexture("res/spr/ladder.png"));
    m_Textures.push_back(LoadTexture("res/spr/key_ladder.png"));
    m_Textures.push_back(LoadTexture("res/spr/next_area.png"));
    m_Textures.push_back(LoadTexture("res/spr/prev_area.png"));

    for (int i = 0; i < NUM_LEVELS; ++i)
    {
        m_Lvls.emplace_back(std::string("res/levels/level") + ToString(i) +
                            ".txt");
        coins.push_back(0);
    }
    camera.offset   = {GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};
    camera.target   = {m_Player.x + m_Player.width / 2.0f,
                       m_Player.y + m_Player.height / 2.0f};
    camera.rotation = 0.0f;
    camera.zoom     = 2.0f;
    GoHome();
    SetTargetFPS(120);
}
void MainApp::OnUpdate(float fDeltaTime)
{
    Movement(fDeltaTime);
    if (IsKeyDown(KEY_R) || GAME_GAMEPAD_IS_DOWN(GAMEPAD_BUTTON_RIGHT_FACE_UP))
    {
        GoHome();
    }
    if ((IsKeyDown(KEY_R) && IsKeyDown(KEY_LEFT_CONTROL)) ||
        GAME_GAMEPAD_IS_DOWN(GAMEPAD_BUTTON_MIDDLE_LEFT))
    {
        m_Lvls.at(level) = Level(std::string("res/levels/level") +
                                 ToString(level) + ".txt");
        GoHome();
        coins.at(level) = 0;
    }
    camera.target = {m_Player.x + m_Player.width / 2.0f,
                     m_Player.y + m_Player.height / 2.0f};
}
void MainApp::OnDraw()
{
    ClearBackground(DARKGRAY);
    camera.zoom = 2.0f * ZoomFactor();
    BeginMode2D(camera);
    DrawRectangleRec(m_Player, BLUE);
    std::unordered_map<char, int> tileMap = {{'#', 0},
                                             {'c', 1},
                                             {'@', 2},
                                             {'p', 3},
                                             {'h', 4},
                                             {'!', 5},
                                             {'<', 6},
                                             {'>', 7},
                                             {'x', 8},
                                             {'v', 9},
                                             {'^', 10},
                                             {'l', 11},
                                             {'L', 12},
                                             {'$', 13}, {'%', 14}};
    for (const auto& e : m_Lvls.at(level).GetMap())
    {
        for (const auto& [key, value] : tileMap)
        {
            if (e.type == key)
            {
                DrawTexture(m_Textures.at(value), e.rect.x, e.rect.y, WHITE);
            }
        }
    }
    EndMode2D();
    DrawFPS(0, 0);
    DrawText((ToString(coins.at(level)) + std::string("/") +
              ToString(m_Lvls.at(level).numCoins) + " coins")
                     .c_str(),
             0,
             40,
             30,
             BLACK);
    DrawText((std::string("Level ") + ToString(level + 1)).c_str(),  0, 70, 30, BLACK);

    // DrawText(ToString(GetScreenWidth()).c_str(), 0, 80, 30, BLACK);

    // DrawText(ToString(GetScreenHeight()).c_str(), 0, 120, 30, BLACK);
    // DrawText(ToString(camera.zoom).c_str(), 0, 150, 30, BLACK);
}
void MainApp::OnDestroy()
{
    for (auto& tex : m_Textures)
    {
        UnloadTexture(tex);
    }
}

void MainApp::GoHome()
{
    for (const auto& e : m_Lvls.at(level).GetMap())
    {
        if (e.type == 'h')
        {
            m_Player.x = e.rect.x;
            m_Player.y = e.rect.y;
        }
    }
}

void MainApp::ClearTileTouching(char tile, const std::function<void()>& func, bool condition)
{
    for (auto& e : m_Lvls.at(level).GetMap())
    {
        if (e.type == tile && CheckCollisionRecs(m_Player, e.rect) && condition)
        {
            e.type = ' ';
            func();
        }
    }
}

void MainApp::Movement(float fDeltaTime)
{
    if (GOING_LEFT)
    {
        velocity.x += -SPEED * fDeltaTime;
    }
    if (GOING_RIGHT)
    {
        velocity.x += SPEED * fDeltaTime;
    }

    if (GOING_DOWN && m_Lvls.at(level).Touching(m_Player, 'l') && hasLadderKey)
    {
        velocity.y = JUMP_SPEED;
    }

    if ((IsKeyDown(KEY_SPACE) || GOING_UP ||
         GAME_GAMEPAD_IS_DOWN(GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) &&
        onGround)
    {
        velocity.y = -JUMP_SPEED;
        onGround   = false;
    }
    if (velocity.y > 0.0f)
    {
        onGround = false;
    }
    if (m_Lvls.at(level).Touching(m_Player, 'l') && hasLadderKey)
    {
        onGround = true;
    }
    if (velocity.y > VELOCITY_MAX)
    {
        GoHome();
        velocity.y = 0;
    }
    // if colliding and there exists next level, and got enough coins or
    // returning from backtracking
    if (m_Lvls.at(level).Touching(m_Player, '@') && level < m_Lvls.size() - 1 &&
        (coins.at(level) >= m_Lvls.at(level).numCoins))
    {
        ++level;
        GoHome();
    }
    if(m_Lvls.at(level).Touching(m_Player, '$') && level < m_Lvls.size() - 10)
    {
        level += 10;
        GoHome();
    }
    if(m_Lvls.at(level).Touching(m_Player, '%') && level >= 10 && (coins.at(level) >= m_Lvls.at(level).numCoins))
    {
        level -= 10;
        GoHome();
    }
    if (m_Lvls.at(level).Touching(m_Player, 'p') && level > 0)
    {
        --level;
        GoHome();
    }
    ClearTileTouching('c', [&]() { ++coins.at(level); });
    ClearTileTouching('L', [&]() { hasLadderKey = true;}, coins.at(level) >= m_Lvls.at(level).numCoins);
    if (m_Lvls.at(level).Touching(m_Player, 'x'))
    {
        GoHome();
    }

    if (!m_Lvls.at(level).Touching(m_Player, 'l') || !hasLadderKey)
    {
        velocity.y += GRAVITY * fDeltaTime;
    }
    else
    {
        velocity.y *= (1 - 5 * fDeltaTime);
    }
    velocity.x *= (1 - FRICTION * fDeltaTime);
    MoveAngle(M_PI * 1.5f, velocity.y * fDeltaTime);
    MoveAngle(0, velocity.x * fDeltaTime);
}

void MainApp::MoveAngle(float angle, float px)
{
    Vector2 lastPos = {m_Player.x, m_Player.y};
    m_Player.x += px * cosf(angle);
    if (m_Lvls.at(level).TouchingSolid(m_Player))
    {
        if (velocity.x >= SMASH_SPEED || velocity.x <= -SMASH_SPEED)
        {
            ClearTileTouching('!', [&]() { velocity.x = 0.0f; });
        }
        if (velocity.x >= SMASH_SPEED)
        {
            ClearTileTouching('>', [&]() { velocity.x = 0.0f; });
        }
        if (velocity.x <= -SMASH_SPEED)
        {
            ClearTileTouching('<', [&]() { velocity.x = 0.0f; });
        }
        m_Player.x = lastPos.x;
        if (canWallJump && !onGround)
        {
            onGround    = true;
            canWallJump = false;
        }
    }
    m_Player.y -= px * sinf(angle);
    if (m_Lvls.at(level).TouchingSolid(m_Player))
    {
        if (velocity.y >= SMASH_SPEED || velocity.y <= -SMASH_SPEED)
        {
            ClearTileTouching('!', [&]() { velocity.y = 0.0f; });
        }
        if (velocity.y >= SMASH_SPEED)
        {
            ClearTileTouching('v', [&]() { velocity.y = 0.0f; });
        }
        if (velocity.y <= -SMASH_SPEED)
        {
            ClearTileTouching('^', [&]() { velocity.y = 0.0f; });
        }
        m_Player.y = lastPos.y;

        // if not hitting ceiling
        if (velocity.y >= 0.0f)
        {
            onGround    = true;
            canWallJump = true;
        }
        velocity.y = 0.0f;
    }
}
RAYAPP_MAIN(MainApp, TYPICAL_WIDTH, TYPICAL_HEIGHT, "Game")

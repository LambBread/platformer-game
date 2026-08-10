#include "MainApp.hpp"

#include <cmath>
#include <iostream>

#include "Utils.hpp"

// plan: multi-level platformer?

void MainApp::OnCreate()
{
    //tileTex = LoadTexture("res/tile.png");
    //coinTex = LoadTexture("res/coin.png");
    //nextTex = LoadTexture("res/next.png");
    m_Textures.push_back(LoadTexture("res/tile.png"));
    m_Textures.push_back(LoadTexture("res/coin.png"));
    m_Textures.push_back(LoadTexture("res/next.png"));
    m_Textures.push_back(LoadTexture("res/prev.png"));
    m_Textures.push_back(LoadTexture("res/home.png"));

    m_Lvls.push_back(Level("res/level0.txt"));
    m_Lvls.push_back(Level("res/level1.txt"));
    m_Lvls.push_back(Level("res/level2.txt"));
    camera.offset   = {GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};
    camera.target   = {m_Player.x + m_Player.width / 2.0f,
                       m_Player.y + m_Player.height / 2.0f};
    camera.rotation = 0.0f;
    camera.zoom     = 2.0f;
    GoHome();
    SetTargetFPS(75);
}
void MainApp::OnUpdate(float fDeltaTime)
{
    //std::cout << coins << '\n';
    Movement(fDeltaTime);
    camera.target = {m_Player.x + m_Player.width / 2.0f,
                     m_Player.y + m_Player.height / 2.0f};
}
void MainApp::OnDraw()
{
    ClearBackground(DARKGRAY);
    BeginMode2D(camera);
    DrawRectangleRec(m_Player, BLUE);
    for (const auto& e : m_Lvls.at(level).GetMap())
    {
        // DrawRectangleRec(e.rect, BLACK);
        if (e.type == '#')
        {
            DrawTexture(m_Textures.at(0), e.rect.x, e.rect.y, WHITE);
        }
        else if (e.type == '@')
        {
            //DrawRectangleRec(e.rect, RED);
            DrawTexture(m_Textures.at(2), e.rect.x, e.rect.y, WHITE);
        }
        else if(e.type == 'c')
        {
            DrawTexture(m_Textures.at(1), e.rect.x, e.rect.y, WHITE);
        }
        else if(e.type == 'h')
        {
            DrawTexture(m_Textures.at(4), e.rect.x, e.rect.y, WHITE);
        }
    }
    EndMode2D();
    DrawFPS(0, 0);
}
void MainApp::OnDestroy()
{
    //UnloadTexture(tileTex);
    //UnloadTexture(coinTex);
    //UnloadTexture(nextTex);
    for(auto& tex : m_Textures)
    {
        UnloadTexture(tex);
    }
}

void MainApp::GoHome()
{
    for(const auto& e : m_Lvls.at(level).GetMap())
    {
        if(e.type == 'h')
        {
            m_Player.x = e.rect.x;
            m_Player.y = e.rect.y;
        }
    }
}

#define GOING_RIGHT (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
#define GOING_LEFT (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
#define GOING_UP (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
#define GOING_DOWN (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
void MainApp::Movement(float fDeltaTime)
{
    constexpr float SPEED      = 150.0f;
    constexpr float GRAVITY    = 700.0f;
    constexpr float JUMP_SPEED = 400.0f;
    constexpr float VELOCITY_MAX = 2000.0f;
    constexpr float FRICTION = 6.0f;
    constexpr int MIN_COINS = 5;

    // std::cout << velocity.y << '\n';
    //std::cout << onGround << '\n';
    //std::cout << canWallJump << onGround << '\n';
    if (GOING_LEFT)
    {
        //MoveAngle(M_PI, SPEED * fDeltaTime);
        velocity.x = -SPEED;
    }
    if (GOING_RIGHT)
    {
        //MoveAngle(0, SPEED * fDeltaTime);
        velocity.x = SPEED;
    }

    if ((IsKeyDown(KEY_SPACE) || GOING_UP) && onGround)
    {
        velocity.y = -JUMP_SPEED;
        onGround   = false;
    }
    if (velocity.y > 0.0f)
    {
        onGround = false;
    }
    if (velocity.y > VELOCITY_MAX)
    {
        GoHome();
        m_Player.x = 150;
        m_Player.y = 250;
        velocity.y = 0;
    }
    if (IsCollidingRecVec(m_Player, m_Lvls.at(level).GetMap(), '@') &&
        level < m_Lvls.size() - 1 && coins >= MIN_COINS)
    {
        GoHome();
        ++level;
        coins = 0;
        m_Player.x = 150;
        m_Player.y = 250;
    }
    for(auto& tile : m_Lvls.at(level).GetMap())
    {
        if(tile.type == 'c' && CheckCollisionRecs(m_Player, tile.rect))
        {
            tile.type = ' ';
            ++coins;
        }
    }

    velocity.y += GRAVITY * fDeltaTime;
    velocity.x *= (1 - FRICTION * fDeltaTime);
    MoveAngle(M_PI * 1.5f, velocity.y * fDeltaTime);
    MoveAngle(0, velocity.x * fDeltaTime);
}

void MainApp::MoveAngle(float angle, float px)
{
    Vector2 lastPos = {m_Player.x, m_Player.y};
    m_Player.x += px * cosf(angle);
    if (IsCollidingRecVec(m_Player, m_Lvls.at(level).GetMap(), '#'))
    {
        m_Player.x = lastPos.x;
        if (canWallJump && !onGround)
        {
            onGround    = true;
            canWallJump = false;
        }
    }
    m_Player.y -= px * sinf(angle);
    if (IsCollidingRecVec(m_Player, m_Lvls.at(level).GetMap(), '#'))
    {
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
RAYAPP_MAIN(MainApp, 800, 600, "Game")

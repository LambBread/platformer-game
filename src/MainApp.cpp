#include "MainApp.hpp"

#include <cmath>
#include <iostream>

#include "Utils.hpp"

// plan: multi-level platformer?

void MainApp::OnCreate()
{
    m_Lvls.push_back(Level("res/level0.txt"));
    camera.offset   = {GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};
    camera.target   = {m_Player.x + m_Player.width / 2.0f,
                       m_Player.y + m_Player.height / 2.0f};
    camera.rotation = 0.0f;
    camera.zoom     = 2.0f;
    SetTargetFPS(75);
}
void MainApp::OnUpdate(float fDeltaTime)
{
    Movement(fDeltaTime);
    camera.target = {m_Player.x + m_Player.width / 2.0f,
                     m_Player.y + m_Player.height / 2.0f};
}
void MainApp::OnDraw()
{
    ClearBackground(WHITE);
    BeginMode2D(camera);
    DrawRectangleRec(m_Player, BLUE);
    for (const auto& e : m_Lvls.at(0).GetMap())
    {
        DrawRectangleRec(e.rect, BLACK);
    }
}

#define GOING_RIGHT (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
#define GOING_LEFT (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
#define GOING_UP (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
#define GOING_DOWN (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
void MainApp::Movement(float fDeltaTime)
{
    constexpr int SPEED      = 150.0f;
    constexpr int RIGHT_FLAG = 1 << 0;
    constexpr int LEFT_FLAG  = 1 << 1;
    constexpr int UP_FLAG    = 1 << 2;
    constexpr int DOWN_FLAG  = 1 << 3;
    int           flag       = 0;
    if (GOING_RIGHT)
    {
        flag |= RIGHT_FLAG;
    }
    if (GOING_LEFT)
    {
        flag |= LEFT_FLAG;
    }
    if (GOING_UP)
    {
        flag |= UP_FLAG;
    }
    if (GOING_DOWN)
    {
        flag |= DOWN_FLAG;
    }
    float mult = 0.25f;
    // 0000
    // 0011
    // 1100
    // 1111
    // cancelled out movement
    if (flag == 0 || flag == 3 || flag == 12 || flag == 15)
    {
        return;
    }
    // 0001
    // 1101
    // right
    if (flag == 1 || flag == 13)
    {
        mult = 0.0f;
    }
    // 0010
    // 1110
    // left
    if (flag == 2 || flag == 14)
    {
        mult = 1.0f;
    }

    // 0100
    // 0111
    // up
    if (flag == 4 || flag == 7)
    {
        mult = 0.5f;
    }

    // 1000
    // 1011
    // down
    if (flag == 8 || flag == 11)
    {
        mult = 1.5f;
    }

    // 0101
    // up-right
    if (flag == 5)
    {
        mult = 0.25f;
    }

    // 0110
    // up-left
    if (flag == 6)
    {
        mult = 0.75f;
    }

    // 1001
    // down-right
    if (flag == 9)
    {
        mult = 1.75f;
    }

    // 1010
    // down-left
    if (flag == 10)
    {
        mult = 1.25f;
    }

    MoveAngle(M_PI * mult, SPEED * fDeltaTime);
}

void MainApp::MoveAngle(float angle, float px)
{
    Vector2 lastPos = {m_Player.x, m_Player.y};
    m_Player.x += px * cosf(angle);
    if (IsCollidingRecVec(m_Player, m_Lvls.at(0).GetMap()))
    {
        m_Player.x = lastPos.x;
    }
    m_Player.y -= px * sinf(angle);
    if (IsCollidingRecVec(m_Player, m_Lvls.at(0).GetMap()))
    {
        m_Player.y = lastPos.y;
    }
}
RAYAPP_MAIN(MainApp, 800, 600, "Game")

#include "MainApp.hpp"

#include "Utils.hpp"
#include "pch.hpp"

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

    camera.offset   = {GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};
    camera.target   = {m_Player.x + m_Player.width / 2.0f,
                       m_Player.y + m_Player.height / 2.0f};
    camera.rotation = 0.0f;
    camera.zoom     = 2.0f;
    resources->OnCreate();
    GoHome();
    SetTargetFPS(120);
}
void MainApp::OnUpdate(float fDeltaTime)
{
    Movement(fDeltaTime);

    // r or "Start" button
    if (IsKeyDown(KEY_R) || GAME_GAMEPAD_IS_DOWN(GAMEPAD_BUTTON_MIDDLE_RIGHT) ||
        GAME_GAMEPAD_IS_DOWN(GAMEPAD_BUTTON_MIDDLE_LEFT))
    {
        GoHome();
    }

    if (IsKeyPressed(KEY_Z) && !textbox->waitingForConfirmation)
    {
        textbox->stringPrinted = "I'm a banana\nI'm a banana";
        textbox->Enable();
    }

    resources->OnUpdate(fDeltaTime);
    textbox->OnUpdate(fDeltaTime);

    camera.target = {m_Player.x + m_Player.width / 2.0f,
                     m_Player.y + m_Player.height / 2.0f};
}
void MainApp::OnDraw()
{
    ClearBackground(DARKGRAY);
    camera.zoom = 2.0f * ZoomFactor();
    BeginMode2D(camera);
    DrawRectangleRec(m_Player, BLUE);
    resources->OnDraw();
    EndMode2D();
    textbox->OnDraw();
    DrawFPS(0, 0);
    DrawText((ToString(resources->GetCoins()) + std::string("/") +
              ToString(resources->NumCoins()) + " coins")
                     .c_str(),
             0,
             40,
             30,
             BLACK);
    DrawText((std::string("Level ") + ToString(resources->CurrentLevel() + 1))
                     .c_str(),
             0,
             70,
             30,
             BLACK);

    // DrawText(ToString(GetScreenWidth()).c_str(), 0, 80, 30, BLACK);

    // DrawText(ToString(GetScreenHeight()).c_str(), 0, 120, 30, BLACK);
    // DrawText(ToString(camera.zoom).c_str(), 0, 150, 30, BLACK);
}
void MainApp::OnDestroy()
{
    resources->OnDestroy();
}

void MainApp::GoHome()
{
    velocity.x = 0;
    velocity.y = 0;
    for (const auto& e : resources->GetLevel().GetMap())
    {
        if (e.type == 'h')
        {
            m_Player.x = e.rect.x;
            m_Player.y = e.rect.y;
        }
    }
}

void MainApp::ClearTileTouching(char                         tile,
                                const std::function<void()>& func,
                                bool                         condition)
{
    for (auto& e : resources->GetLevel().GetMap())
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

    if (GOING_DOWN && resources->GetLevel().Touching(m_Player, 'l') &&
        hasLadderKey)
    {
        velocity.y = JUMP_SPEED;
    }

    if ((GOING_UP || GAME_GAMEPAD_GET_MOVEMENT(GAMEPAD_AXIS_LEFT_Y, < -0.2)) &&
        resources->GetLevel().Touching(m_Player, 'l') && hasLadderKey)
    {
        velocity.y = -JUMP_SPEED;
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

    if (resources->GetLevel().Touching(m_Player, 'l') && hasLadderKey)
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
    if (resources->GetLevel().Touching(m_Player, '@') &&
        resources->CurrentLevel() < resources->NumLevels() - 1 &&
        (resources->GetCoins() >= resources->NumCoins()))
    {
        ++(resources->CurrentLevel());
        GoHome();
    }
    if (resources->GetLevel().Touching(m_Player, '$') &&
        resources->CurrentLevel() < resources->NumLevels() - 10)
    {
        resources->CurrentLevel() += 10;
        GoHome();
    }
    if (resources->GetLevel().Touching(m_Player, '%') &&
        resources->CurrentLevel() >= 10 &&
        (resources->GetCoins() >= resources->NumCoins()))
    {
        resources->CurrentLevel() -= 10;
        GoHome();
    }
    if (resources->GetLevel().Touching(m_Player, 'p') &&
        resources->CurrentLevel() > 0)
    {
        --(resources->CurrentLevel());
        GoHome();
    }
    ClearTileTouching('c', [&]() { ++(resources->GetCoins()); });
    ClearTileTouching(
            'L',
            [&]() { hasLadderKey = true; },
            resources->GetCoins() >= resources->NumCoins());
    if (resources->GetLevel().Touching(m_Player, 'x'))
    {
        GoHome();
    }

    if (!resources->GetLevel().Touching(m_Player, 'l') || !hasLadderKey)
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
    if (resources->GetLevel().TouchingSolid(m_Player))
    {
        // smashing logic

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
    if (resources->GetLevel().TouchingSolid(m_Player))
    {
        // smashing logic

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

namespace fs = std::filesystem;

int main(int argc, char** argv)
{
#ifndef __EMSCRIPTEN__
    if (argc > 0)
    {
        fs::path exePath = fs::absolute(argv[0]);
        fs::path exeDir  = exePath.parent_path();
        exeDir /= "../share/GameThing";
        fs::current_path(exeDir);
        // std::cout << "Executable Directory: " << exeDir << '\n';
    }
#endif
    MainApp app;
    app.Run(TYPICAL_WIDTH, TYPICAL_HEIGHT, "Game");
    return 0;
}
// RAYAPP_MAIN(MainApp, TYPICAL_WIDTH, TYPICAL_HEIGHT, "Game")

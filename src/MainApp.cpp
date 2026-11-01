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
    camera.target   = {player->GetHitbox().x + player->GetHitbox().width / 2.0f,
                       player->GetHitbox().y + player->GetHitbox().height / 2.0f};
    camera.rotation = 0.0f;
    camera.zoom     = 2.0f;
    resources->OnCreate();
    player->resources = resources.get();
    player->textbox   = textbox.get();
    player->OnCreate();
    generator.change_setting("wordFmt", 2, 5);
    generator.change_setting("fragFmt", 1, 1);
    generator.change_setting("point", 8, 12);
    SetTargetFPS(120);
}
void MainApp::OnUpdate(float fDeltaTime)
{
    player->OnUpdate(fDeltaTime);

    // if (IsKeyPressed(KEY_Z) && !textbox->waitingForConfirmation)
    //{
    //     textbox->stringPrinted =
    //             generator.fmt_list(lpsm::ORDERED, lpsm::MARKDOWN);
    //     textbox->Enable();
    // }

    resources->OnUpdate(fDeltaTime);
    textbox->OnUpdate(fDeltaTime);

    camera.target = {player->GetHitbox().x + player->GetHitbox().width / 2.0f,
                     player->GetHitbox().y + player->GetHitbox().height / 2.0f};
}
void MainApp::OnDraw()
{
    ClearBackground(DARKGRAY);
    camera.zoom = 2.0f * ZoomFactor();
    BeginMode2D(camera);
    player->OnDraw();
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
}
void MainApp::OnDestroy()
{
    resources->OnDestroy();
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

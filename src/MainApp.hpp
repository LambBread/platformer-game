#pragma once
#include "App.hpp"
#include "Level.hpp"
#include "Player.hpp"
#include "Resources.hpp"
#include "Textbox.hpp"
#include "pch.hpp"

class MainApp : public App
{
public:
    void OnCreate() override;
    void OnUpdate(float fDeltaTime) override;
    void OnDraw() override;
    void OnDestroy() override;

private:
    lpsm::Generator            generator;
    std::unique_ptr<Resources> resources = std::make_unique<Resources>();
    std::unique_ptr<Textbox>   textbox   = std::make_unique<Textbox>();
    std::unique_ptr<Player>    player    = std::make_unique<Player>();
    Camera2D                   camera    = {0};
};

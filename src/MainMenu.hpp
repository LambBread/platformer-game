#pragma once
#include "pch.hpp"

class MainMenu : public Layer
{
public:
    void OnCreate() override;
    void OnUpdate(float fDeltaTime) override;
    void OnDraw() override;
    bool inMainMenu = true;

private:
    Rectangle playButton;
    Rectangle creditButton;
    Rectangle controlsButton;
    int       currentButtonHovered = 1;
    float     timer                = 0.0f;
    // bool playButtonHovered = false;
    // bool creditButtonHovered = false;
    bool     inMenu = false;
    int      state  = 0;
    Camera2D camera = {0};
    Vector2  title;

    /*
     * -----------
     * |  TITLE  |
     * -----------
     * | |PlayG| |
     * |         |
     * | |Ctrls| |
     * |         |
     * | |Credi| |
     * -----------
     */
};

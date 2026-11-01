#pragma once
#include "Layer.hpp"
#include "pch.hpp"

class Textbox : public Layer
{
public:
    Textbox();
    void        OnEnable() override;
    void        OnDisable() override;
    void        OnCreate() override;
    void        OnUpdate(float fDeltaTime) override;
    void        OnDraw() override;
    bool        waitingForConfirmation = false;
    std::string stringPrinted = "Hello world\nHello world\nHello world";

private:
    std::vector<std::string> printedLines;
    float                    timer = 0.0f;
    std::string              displayed;
    int                      idx      = -1;
    int                      lineIdx  = 0;
    static constexpr float   INTERVAL = 0.07f;
};

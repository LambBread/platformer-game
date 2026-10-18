#pragma once

#include <raylib.h>
#include <vector>

#include "Layer.hpp"
#include "Level.hpp"

class Resources : public Layer
{
public:
    void OnCreate() override;
    void OnDraw() override;
    void OnUpdate(float fDeltaTime) override;
    void OnDestroy() override;

    Level& GetLevel();
    int&   CurrentLevel();
    int&   GetCoins();
    int    NumLevels();
    int    NumCoins();

private:
    static constexpr int   NUM_LEVELS = 11;
    int                    level      = 0;
    std::vector<int>       coins;
    std::vector<Level>     m_Lvls;
    std::vector<Texture2D> m_Texs;
};

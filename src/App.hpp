#pragma once
#include <memory>
#include <raylib.h>
#include <string>
#include <vector>

#include "Layer.hpp"
class App : public Layer
{
public:
    virtual ~App() override = default;
    void Run(int width, int height, const std::string& title);

protected:
    std::vector<std::unique_ptr<Layer>> m_Layers;
    App() = default;
};
#define RAYAPP_MAIN(mainapp, width, height, title)                             \
    int main(int argc, char** argv)                                            \
    {                                                                          \
        mainapp app;                                                           \
        app.Run((width), (height), (title));                                   \
        return 0;                                                              \
    }

#pragma once
#include <raylib.h>
#include <vector>
#include <string>
#include <sstream>

#include "Level.hpp"

template<typename T>
std::string ToString(const T& x)
{
    std::stringstream ss;
    ss << x;
    return ss.str();
}

bool IsCollidingRecVec(Rectangle                x,
                       const std::vector<Tile>& rects,
                       char                     expected);

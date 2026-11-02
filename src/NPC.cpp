#include "NPC.hpp"

#include "Resources.hpp"
#include "pch.hpp"

void NPC::OnCreate()
{
    std::uniform_int_distribution dist(15, 17);
    type = dist(resources->gen);
}

void NPC::OnDraw()
{
    DrawTextureV(*(resources->GetTexture(type)), {hitbox.x, hitbox.y}, WHITE);
}

#pragma once

#include "Libraries.hpp"

#include "GameCore/TechTypes.hpp"

namespace GameCore::PlayerTechs::Reflection {

struct Variants1 {
    GameCore::TechTypes m_eCurrentResearch;
    int m_iTurnsLeft;
    // XP2 declaration 0x27ecd80
    Variants1();
};

} // namespace GameCore::PlayerTechs::Reflection

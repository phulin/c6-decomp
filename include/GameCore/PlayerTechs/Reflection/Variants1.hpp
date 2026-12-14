#pragma once

#include "XP2/Types.hpp"

namespace GameCore::PlayerTechs::Reflection {

class Variants1 {
public:
    Variants1();
    GameCore::TechTypes m_eCurrentResearch;  // 0x0
    int m_iTurnsLeft;  // 0x4
};

} // namespace GameCore::PlayerTechs::Reflection

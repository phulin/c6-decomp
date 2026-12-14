#pragma once

#include "xp2/types.hpp"

namespace GameCore::PlayerTechs::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27ecd80
    Variants1();
private:
    GameCore::TechTypes m_eCurrentResearch;  // 0x0
    int m_iTurnsLeft;  // 0x4
};

} // namespace GameCore::PlayerTechs::Reflection

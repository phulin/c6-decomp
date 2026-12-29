#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::PlayerTechs::Reflection {

struct Variants1 {
    GameCore::TechTypes m_eCurrentResearch;
    int m_iTurnsLeft;
    // XP2 declaration 0x27ecd80
    Variants1();
};

inline Variants1::Variants1()
    : m_eCurrentResearch(GameCore::TechTypes(-1)), m_iTurnsLeft(0) {}
}

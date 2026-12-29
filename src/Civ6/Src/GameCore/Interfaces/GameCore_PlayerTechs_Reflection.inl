#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerTechs_Reflection.h"
namespace GameCore::PlayerTechs::Reflection {
inline Variants1::Variants1()
    : m_eCurrentResearch(GameCore::TechTypes(-1)), m_iTurnsLeft(0) {}
}

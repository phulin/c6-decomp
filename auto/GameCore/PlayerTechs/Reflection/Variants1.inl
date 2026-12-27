#pragma once
#include "GameCore/PlayerTechs/Reflection/Variants1.hpp"
namespace GameCore::PlayerTechs::Reflection {
inline Variants1::Variants1()
    : m_eCurrentResearch(GameCore::TechTypes(-1)), m_iTurnsLeft(0) {}
}

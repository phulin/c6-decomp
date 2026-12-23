#pragma once

#include "GameCore/Player/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fcce80
inline GameCore::AI::Military & Instance::GetMilitaryAI() {
    return *m_pkMilitaryAI;
}

} // namespace GameCore::Player

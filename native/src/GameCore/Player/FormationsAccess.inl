#pragma once

#include "GameCore/Player/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x26b0d20
inline GameCore::Player::Formations & Instance::EditFormations() {
    return *m_pkFormations;
}

} // namespace GameCore::Player

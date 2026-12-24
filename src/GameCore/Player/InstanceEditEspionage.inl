#pragma once

#include "GameCore/Player/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x24215d0
inline GameCore::Player::Espionage & Instance::EditEspionage() {
    return *m_pkEspionage;
}

} // namespace GameCore::Player

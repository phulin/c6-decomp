#pragma once

#include "GameCore/Player/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x206f260
inline const GameCore::Player::Espionage & Instance::GetEspionage() const {
    return *m_pkEspionage;
}

} // namespace GameCore::Player

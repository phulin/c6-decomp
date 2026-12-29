#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x206f260
inline const GameCore::Player::Espionage & Instance::GetEspionage() const {
    return *m_pkEspionage;
}

} // namespace GameCore::Player

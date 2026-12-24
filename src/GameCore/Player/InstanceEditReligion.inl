#pragma once

#include "GameCore/Player/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x241f780
inline GameCore::Player::Religion & Instance::EditReligion() {
    return *m_pkReligion;
}

} // namespace GameCore::Player

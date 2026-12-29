#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x241f780
inline GameCore::Player::Religion & Instance::EditReligion() {
    return *m_pkReligion;
}

} // namespace GameCore::Player

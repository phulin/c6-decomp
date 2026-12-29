#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

// Linux XP2 RVA 0x1fe51f0
inline const GameCore::Player::Religion& GameCore::Player::Instance::GetReligion() const {
    return *m_pkReligion;
}

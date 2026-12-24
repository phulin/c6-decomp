#pragma once

#include "GameCore/Player/Instance.hpp"

// Linux XP2 RVA 0x1fe51f0
inline const GameCore::Player::Religion& GameCore::Player::Instance::GetReligion() const {
    return *m_pkReligion;
}

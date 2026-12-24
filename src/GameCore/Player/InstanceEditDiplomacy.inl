#pragma once

#include "GameCore/Player/Instance.hpp"

// Linux XP2 RVA 0x206da80
inline GameCore::Player::Diplomacy & GameCore::Player::Instance::EditDiplomacy() {
    return *m_pkDiplomacy;
}

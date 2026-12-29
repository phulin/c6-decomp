#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

// Linux XP2 RVA 0x206da80
inline GameCore::Player::Diplomacy & GameCore::Player::Instance::EditDiplomacy() {
    return *m_pkDiplomacy;
}

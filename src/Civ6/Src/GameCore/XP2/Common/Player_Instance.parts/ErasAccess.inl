#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

// Linux XP2 RVA 0x2036930
inline const GameCore::Player::Eras & GameCore::Player::Instance::GetEras() const {
    return *m_pkEras;
}

#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

// Linux XP2 RVA 0x2427bd0
inline const GameCore::Player::Scoring & GameCore::Player::Instance::GetScoring() const {
    return *m_pkScoring;
}

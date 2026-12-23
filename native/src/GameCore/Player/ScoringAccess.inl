#pragma once

#include "GameCore/Player/Instance.hpp"

// Linux XP2 RVA 0x2427bd0
inline const GameCore::Player::Scoring & GameCore::Player::Instance::GetScoring() const {
    return *m_pkScoring;
}

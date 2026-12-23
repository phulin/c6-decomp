#pragma once

#include "GameCore/Player/Instance.hpp"

// Linux XP2 RVA 0x2036930
inline const GameCore::Player::Eras & GameCore::Player::Instance::GetEras() const {
    return *m_pkEras;
}

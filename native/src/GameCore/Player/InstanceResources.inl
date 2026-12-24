#pragma once

#include "GameCore/Player/Instance.hpp"

// Linux XP2 RVA 0x1fcd190
inline const GameCore::Player::Resources & GameCore::Player::Instance::GetResources() const {
    return *m_pkResources;
}

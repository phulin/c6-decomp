#pragma once

#include "GameCore/Game/Capabilities/Instance.hpp"

namespace GameCore::Game::Capabilities {

// Linux XP2 RVA 0x2965af0
inline uint Instance::GetType() const {
    return m_hType;
}

// Linux XP2 RVA 0x2965b00
inline void Instance::SetAllowances(const PlayerAllowances* allowances) {
    m_pkPlayerAllowances = allowances;
}

} // namespace GameCore::Game::Capabilities

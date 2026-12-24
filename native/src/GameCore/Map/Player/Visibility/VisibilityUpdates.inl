#pragma once

#include "GameCore/Map/Player/Visibility/Manager.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x29fb8c0
inline bool Player::Visibility::Manager::DisableVisibilityUpdateMessages(bool bState) {
    const bool previous = m_bDisabledVisibilityUpdateMessages;
    m_bDisabledVisibilityUpdateMessages = bState;
    return previous;
}

} // namespace GameCore::Map

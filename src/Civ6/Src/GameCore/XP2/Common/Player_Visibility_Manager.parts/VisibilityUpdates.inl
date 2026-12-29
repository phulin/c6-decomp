#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x29fb8c0
inline bool Player::Visibility::Manager::DisableVisibilityUpdateMessages(bool bState) {
    const bool previous = m_bDisabledVisibilityUpdateMessages;
    m_bDisabledVisibilityUpdateMessages = bState;
    return previous;
}

} // namespace GameCore::Map

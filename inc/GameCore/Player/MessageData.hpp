#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Player {

struct MessageData {
    bool m_isKudo;
    GameCore::PlayerTypes m_recipient;
    uint m_messageHash;
    bool m_isHiddenAgenda;
    // XP2 declaration 0x2ab8bf0
    AutoVariableString toString() const;
    // XP2 declaration 0x2abc6d0
    MessageData();
};

} // namespace GameCore::Player

#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class MessageData {
public:
    // XP2 declaration 0x2ab8bf0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2abc6d0
    MessageData();
private:
    bool m_isKudo;  // 0x0
    GameCore::PlayerTypes m_recipient;  // 0x4
    unsigned int m_messageHash;  // 0x8
    bool m_isHiddenAgenda;  // 0xc
};

} // namespace GameCore::Player

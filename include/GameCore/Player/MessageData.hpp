#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class MessageData {
public:
    // XP2 declaration 0x2ab8bf0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2abc6d0
    MessageData();
    MessageData(bool kudo, int recipient, unsigned hash, bool hidden)
        : m_isKudo(kudo), m_recipient(PlayerTypes(recipient)), m_messageHash(hash), m_isHiddenAgenda(hidden) {}
    bool operator==(const MessageData&) const = default;
    bool m_isKudo;  // 0x0
    GameCore::PlayerTypes m_recipient;  // 0x4
    unsigned int m_messageHash;  // 0x8
    bool m_isHiddenAgenda;  // 0xc
};

} // namespace GameCore::Player

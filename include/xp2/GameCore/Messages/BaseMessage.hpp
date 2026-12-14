#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Messages {

class BaseMessage {
public:
    // XP2 declaration 0x203bd50
    // XP2 declaration 0x2d21450
    virtual ~BaseMessage();
    // XP2 declaration 0x2d20f20
    void DebugPrint(char * szAddendum, size_t lenAddendum) const;
private:
    xp2::Type<"const uint"> m_msgHash;  // 0x8
    const char * m_msgName;  // 0x10
};

} // namespace xp2::GameCore::Messages

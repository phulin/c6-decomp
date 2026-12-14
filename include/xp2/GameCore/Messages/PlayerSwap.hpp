#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class PlayerSwap : public GameCore::Messages::BaseMessage {
protected:
    // XP2 declaration 0x2d279e0
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
public:
    // XP2 declaration 0x2d27a10
    virtual ~PlayerSwap();
private:
    GameCore::PlayerTypes m_firstPlayer;  // 0x18
    GameCore::PlayerTypes m_secondPlayer;  // 0x1c
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages

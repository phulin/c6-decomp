#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class GameTurnComplete : public GameCore::Messages::BaseMessage {
protected:
    // XP2 declaration 0x2d23330
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
public:
    // XP2 declaration 0x2d23360
    virtual ~GameTurnComplete();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x18
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages

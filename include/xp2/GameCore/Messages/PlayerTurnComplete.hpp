#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class PlayerTurnComplete : public GameCore::Messages::BaseMessage {
protected:
    // XP2 declaration 0x2d28060
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
public:
    // XP2 declaration 0x2d280d0
    virtual ~PlayerTurnComplete();
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x18
    xp2::Type<"GameCore::Messages::PlayerTurnComplete::Reason"> m_eReason;  // 0x1c
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages

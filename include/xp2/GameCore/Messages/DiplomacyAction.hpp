#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class DiplomacyAction : public GameCore::Messages::BaseMessage {
public:
    // XP2 declaration 0x29155b0
    // XP2 declaration 0x2d224c0
    virtual ~DiplomacyAction();
protected:
    // XP2 declaration 0x2d22440
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
private:
    GameCore::PlayerTypes m_eFromPlayer;  // 0x18
    GameCore::PlayerTypes m_eToPlayer;  // 0x1c
    xp2::Type<"Data::TypedVariantMap"> m_kValues;  // 0x20
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages

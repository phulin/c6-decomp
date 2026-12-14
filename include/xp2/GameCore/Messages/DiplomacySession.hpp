#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class DiplomacySession : public GameCore::Messages::BaseMessage {
public:
    // XP2 declaration 0x2917d60
    // XP2 declaration 0x2d22cd0
    virtual ~DiplomacySession();
protected:
    // XP2 declaration 0x2d22c30
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
private:
    GameCore::Diplomacy::SessionID m_id;  // 0x18
    GameCore::Diplomacy::Session::CommandTypes::Type m_eCommand;  // 0x1c
    GameCore::PlayerTypes m_eFromPlayer;  // 0x20
    xp2::Type<"Data::TypedVariantVectorMap"> m_kValues;  // 0x28
    xp2::Type<"Data::TypedVariantVectorMap"> m_kStatement;  // 0x70
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages

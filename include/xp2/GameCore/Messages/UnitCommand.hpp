#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class UnitCommand : public GameCore::Messages::BaseMessage {
public:
    // XP2 declaration 0x2807a00
    // XP2 declaration 0x2d287e0
    virtual ~UnitCommand();
protected:
    // XP2 declaration 0x2d28770
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
private:
    xp2::Type<"GameCore::Player::ComponentID"> m_kUnit;  // 0x18
    xp2::Type<"GameCore::Unit::Commands::Request"> m_kRequest;  // 0x20
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages

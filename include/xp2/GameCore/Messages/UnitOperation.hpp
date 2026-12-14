#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class UnitOperation : public GameCore::Messages::BaseMessage {
public:
    // XP2 declaration 0x28079d0
    // XP2 declaration 0x2d28d70
    virtual ~UnitOperation();
protected:
    // XP2 declaration 0x2d28b30
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
private:
    xp2::Type<"GameCore::Player::ComponentID"> m_kUnit;  // 0x18
    xp2::Type<"GameCore::Unit::Operations::Request"> m_kRequest;  // 0x20
    GameCore::Unit::Operations::InsertMode m_eInsertMode;  // 0x40
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages

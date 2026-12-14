#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class CityOperation : public GameCore::Messages::BaseMessage {
public:
    // XP2 declaration 0x271c970
    // XP2 declaration 0x2d21880
    virtual ~CityOperation();
protected:
    // XP2 declaration 0x2d217b0
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
private:
    xp2::Type<"GameCore::Player::ComponentID"> m_kCity;  // 0x18
    GameCore::City::Operations::Request m_kRequest;  // 0x20
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class CityCommand : public GameCore::Messages::BaseMessage {
public:
    // XP2 declaration 0x271c9a0
    // XP2 declaration 0x2d213b0
    virtual ~CityCommand();
protected:
    // XP2 declaration 0x2d21290
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
public:
    // XP2 declaration 0x2d21350
    static const char * GetInstanceName();
private:
    xp2::Type<"GameCore::Player::ComponentID"> m_kCityOrDistrict;  // 0x18
    GameCore::City::Commands::Request m_kRequest;  // 0x20
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages

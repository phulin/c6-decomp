#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Messages/BaseMessage.hpp"

namespace xp2::GameCore::Messages {

class PlayerOperation : public GameCore::Messages::BaseMessage {
public:
    // XP2 declaration 0x203b5f0
    // XP2 declaration 0x2d26f10
    virtual ~PlayerOperation();
protected:
    // XP2 declaration 0x2d26de0
    virtual void DebugPrintBody(char * szAddendum, size_t lenAddendum) const;
private:
    GameCore::PlayerTypes m_ePlayer;  // 0x18
    xp2::Type<"GameCore::Player::Operations::Request"> m_kRequest;  // 0x20
    const char * ms_szIntanceName;
};

} // namespace xp2::GameCore::Messages

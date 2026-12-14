#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIsHuman : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2386120
    static const char * GetTypeName();
    // XP2 declaration 0x2386130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2386280
    // XP2 declaration 0x2386300
    virtual ~PlayerIsHuman();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerConnectedHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerDisconnectedHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements

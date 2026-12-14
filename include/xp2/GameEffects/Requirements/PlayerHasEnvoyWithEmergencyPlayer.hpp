#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasEnvoyWithEmergencyPlayer : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bcfc0
    // XP2 declaration 0x23bd020
    virtual ~PlayerHasEnvoyWithEmergencyPlayer();
    // XP2 declaration 0x23bd040
    static const char * GetTypeName();
    // XP2 declaration 0x23bd050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerAtWarWithEmergencyPlayer : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b78c0
    // XP2 declaration 0x23b7920
    virtual ~PlayerAtWarWithEmergencyPlayer();
    // XP2 declaration 0x23b7940
    static const char * GetTypeName();
    // XP2 declaration 0x23b7950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements

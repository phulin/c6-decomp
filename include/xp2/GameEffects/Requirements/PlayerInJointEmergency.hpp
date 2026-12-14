#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerInJointEmergency : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23f3710
    static const char * GetTypeName();
    // XP2 declaration 0x23f3720
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f38a0
    // XP2 declaration 0x23f3920
    virtual ~PlayerInJointEmergency();
private:
    const GameCore::Emergency::Instance * m_localEmergencyInstance;  // 0x88
    bool m_bHostileOnly;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnEmergencyStartHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnEmergencyEndHandle;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements

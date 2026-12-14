#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class EspionageIntrusionDetected : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23799e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2379aa0
    // XP2 declaration 0x2379b00
    virtual ~EspionageIntrusionDetected();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnEspionageDetectedHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements

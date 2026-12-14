#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasSameGovernment : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2385120
    static const char * GetTypeName();
    // XP2 declaration 0x2385130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23851f0
    // XP2 declaration 0x2385250
    virtual ~PlayerHasSameGovernment();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnGovernmentChangedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements

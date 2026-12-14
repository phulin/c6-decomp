#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class TouristsExceedStaycationers : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2395ba0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2395c60
    // XP2 declaration 0x2395cc0
    virtual ~TouristsExceedStaycationers();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements

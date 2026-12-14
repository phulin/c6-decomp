#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class AllianceCityHasRouteBetweenAllies : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23af9e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23afb30
    // XP2 declaration 0x23afbb0
    virtual ~AllianceCityHasRouteBetweenAllies();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnRouteStarted;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnRouteEnded;  // 0x98
};

} // namespace xp2::GameEffects::Requirements

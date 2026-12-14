#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasFullLoyalty : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b0950
    static const char * GetTypeName();
    // XP2 declaration 0x23b0960
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b0b40
    // XP2 declaration 0x23b0ba0
    virtual ~CityHasFullLoyalty();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityLoyaltyScoreChangedHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements

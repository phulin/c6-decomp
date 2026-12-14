#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasXFeatureType : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b23e0
    static const char * GetTypeName();
    // XP2 declaration 0x23b23f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b2600
    // XP2 declaration 0x23b2680
    virtual ~CityHasXFeatureType();
private:
    int m_Amount;  // 0x88
    GameCore::FeatureTypes m_eFeatureType;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConqueredHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnPlotAnnexedHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements

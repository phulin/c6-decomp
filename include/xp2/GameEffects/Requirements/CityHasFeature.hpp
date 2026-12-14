#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasFeature : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2375e20
    static const char * GetTypeName();
    // XP2 declaration 0x2375e30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2376190
    // XP2 declaration 0x2376280
    virtual ~CityHasFeature();
private:
    GameCore::FeatureTypes m_FeatureType;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnFeaturePlacedHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnFeatureRemovedHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnPlotAnnexedHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltHandle;  // 0xc0
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedHandle;  // 0xd0
};

} // namespace xp2::GameEffects::Requirements

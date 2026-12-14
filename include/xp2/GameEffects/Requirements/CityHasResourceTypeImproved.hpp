#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasResourceTypeImproved : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23767e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2376cc0
    // XP2 declaration 0x2376e30
    virtual ~CityHasResourceTypeImproved();
private:
    GameCore::ResourceTypes m_ResourceType;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerResourcesChangedHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnPlotAnnexedHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedHandle;  // 0xc0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementConstructedEventHandle;  // 0xd0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementDestroyedEventHandle;  // 0xe0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementPillagedEventHandle;  // 0xf0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementRepairedEventHandle;  // 0x100
};

} // namespace xp2::GameEffects::Requirements

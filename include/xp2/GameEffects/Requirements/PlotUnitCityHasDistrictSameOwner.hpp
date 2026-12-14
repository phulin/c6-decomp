#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotUnitCityHasDistrictSameOwner : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x23c8760
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c8b50
    // XP2 declaration 0x23c8c20
    virtual ~PlotUnitCityHasDistrictSameOwner();
private:
    GameCore::DistrictTypes m_eDistrictType;  // 0xa0
    bool m_bExactMatch;  // 0xa4
    bool m_bMustBeFunctioning;  // 0xa5
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictConstructedHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictDestroyedHandle;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictPillagedHandle;  // 0xc8
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictRepairedHandle;  // 0xd8
};

} // namespace xp2::GameEffects::Requirements

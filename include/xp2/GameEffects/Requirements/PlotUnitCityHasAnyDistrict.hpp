#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotUnitCityHasAnyDistrict : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c8160
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c84c0
    // XP2 declaration 0x23c85b0
    virtual ~PlotUnitCityHasAnyDistrict();
private:
    GameCore::DistrictTypes m_eDistrictType;  // 0x88
    bool m_bMustBeFunctioning;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictConstructedHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictDestroyedHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictPillagedHandle;  // 0xc0
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictRepairedHandle;  // 0xd0
};

} // namespace xp2::GameEffects::Requirements

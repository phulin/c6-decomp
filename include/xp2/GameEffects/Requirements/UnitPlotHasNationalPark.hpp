#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitPlotHasNationalPark : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23f4530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f48a0
    virtual ~UnitPlotHasNationalPark();
private:
    bool m_bSameOwner;  // 0x88
    int m_MinDistance;  // 0x8c
    int m_MaxDistance;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_NationalParkConstructedEventHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_NationalParkDestroyedEventHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0xb8
};

} // namespace xp2::GameEffects::Requirements

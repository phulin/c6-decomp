#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentBuildingTypeMatches : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x2389e70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238a0d0
    // XP2 declaration 0x238a180
    virtual ~PlotAdjacentBuildingTypeMatches();
private:
    GameCore::BuildingTypes m_eBuildingType;  // 0xa4
    xp2::Type<"GameCore::Message::Handle"> m_BuildingConstructedEventHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_BuildingDestroyedEventHandle;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_BuildingPillagedEventHandle;  // 0xc8
};

} // namespace xp2::GameEffects::Requirements

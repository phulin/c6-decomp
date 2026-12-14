#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentToWonder : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x238c360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x238c540
    // XP2 declaration 0x238c5f0
    virtual ~PlotAdjacentToWonder();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingConstructedHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingDestroyedHandle;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingPillagedHandle;  // 0xc8
};

} // namespace xp2::GameEffects::Requirements

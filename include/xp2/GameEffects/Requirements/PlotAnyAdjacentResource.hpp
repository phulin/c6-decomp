#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAnyAdjacentResource : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x23c5680
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c5ab0
    // XP2 declaration 0x23c5b60
    virtual ~PlotAnyAdjacentResource();
private:
    xp2::Type<"GameCore::Message::Handle"> m_PlotAnnexedHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_ResourceHarvestedHandle;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_PlayerResourcesPlotVisibilityChangedHandle;  // 0xc8
};

} // namespace xp2::GameEffects::Requirements

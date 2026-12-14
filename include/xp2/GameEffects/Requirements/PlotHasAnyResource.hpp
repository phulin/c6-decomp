#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotHasAnyResource : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x23c7540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c7970
    // XP2 declaration 0x23c7a20
    virtual ~PlotHasAnyResource();
private:
    xp2::Type<"GameCore::Message::Handle"> m_PlotAnnexedHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_ResourceHarvestedHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_PlayerResourcesPlotVisibilityChangedHandle;  // 0xc0
};

} // namespace xp2::GameEffects::Requirements

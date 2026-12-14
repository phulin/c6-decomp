#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentFriendlyTerritory : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x23c4a60
    // XP2 declaration 0x23c4ac0
    virtual ~PlotAdjacentFriendlyTerritory();
    // XP2 declaration 0x23c4af0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    xp2::Type<"GameCore::Message::Handle"> m_PlotAnnexedEventHandle;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements

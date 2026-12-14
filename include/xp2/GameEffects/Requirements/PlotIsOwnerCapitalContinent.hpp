#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotIsOwnerCapitalContinent : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238e800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24354e0
    virtual ~PlotIsOwnerCapitalContinent();
    // XP2 declaration 0x25482e0
    PlotIsOwnerCapitalContinent();
};

} // namespace xp2::GameEffects::Requirements

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentToLake : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x238bcc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24353a0
    virtual ~PlotAdjacentToLake();
    // XP2 declaration 0x253dcd0
    PlotAdjacentToLake();
};

} // namespace xp2::GameEffects::Requirements

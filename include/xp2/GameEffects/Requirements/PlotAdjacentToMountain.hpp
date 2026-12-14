#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentToMountain : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x238bd20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24353c0
    virtual ~PlotAdjacentToMountain();
    // XP2 declaration 0x253e4c0
    PlotAdjacentToMountain();
};

} // namespace xp2::GameEffects::Requirements

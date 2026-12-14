#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentToNaturalWonder : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x238bd80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24353e0
    virtual ~PlotAdjacentToNaturalWonder();
    // XP2 declaration 0x253ecb0
    PlotAdjacentToNaturalWonder();
};

} // namespace xp2::GameEffects::Requirements

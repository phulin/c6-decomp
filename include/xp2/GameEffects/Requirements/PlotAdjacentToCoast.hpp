#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentToCoast : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x238bc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435380
    virtual ~PlotAdjacentToCoast();
    // XP2 declaration 0x253d4e0
    PlotAdjacentToCoast();
};

} // namespace xp2::GameEffects::Requirements

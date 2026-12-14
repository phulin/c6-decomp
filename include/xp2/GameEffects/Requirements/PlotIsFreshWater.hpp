#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotIsFreshWater : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238e740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435480
    virtual ~PlotIsFreshWater();
    // XP2 declaration 0x2546b40
    PlotIsFreshWater();
};

} // namespace xp2::GameEffects::Requirements

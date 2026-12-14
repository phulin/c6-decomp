#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotDistrictIsDefended : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238cbf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435420
    virtual ~PlotDistrictIsDefended();
    // XP2 declaration 0x2541510
    PlotDistrictIsDefended();
};

} // namespace xp2::GameEffects::Requirements

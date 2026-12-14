#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotIsMountain : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x23c7bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24371b0
    virtual ~PlotIsMountain();
    // XP2 declaration 0x25d90d0
    PlotIsMountain();
};

} // namespace xp2::GameEffects::Requirements

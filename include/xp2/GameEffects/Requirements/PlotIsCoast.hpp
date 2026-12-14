#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotIsCoast : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238e6c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435440
    virtual ~PlotIsCoast();
    // XP2 declaration 0x2545b80
    PlotIsCoast();
};

} // namespace xp2::GameEffects::Requirements

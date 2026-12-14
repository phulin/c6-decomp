#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotIsLake : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238e7c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24354c0
    virtual ~PlotIsLake();
    // XP2 declaration 0x2547b00
    PlotIsLake();
};

} // namespace xp2::GameEffects::Requirements

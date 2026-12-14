#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotIsCoastalLand : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238e700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435460
    virtual ~PlotIsCoastalLand();
    // XP2 declaration 0x2546360
    PlotIsCoastalLand();
};

} // namespace xp2::GameEffects::Requirements

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotIsHills : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238e780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24354a0
    virtual ~PlotIsHills();
    // XP2 declaration 0x2547320
    PlotIsHills();
};

} // namespace xp2::GameEffects::Requirements

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotIsImpassable : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x23c7b60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437190
    virtual ~PlotIsImpassable();
    // XP2 declaration 0x25d88f0
    PlotIsImpassable();
};

} // namespace xp2::GameEffects::Requirements

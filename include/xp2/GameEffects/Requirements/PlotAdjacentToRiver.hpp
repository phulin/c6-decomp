#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentToRiver : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238c300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435400
    virtual ~PlotAdjacentToRiver();
    // XP2 declaration 0x253fcb0
    PlotAdjacentToRiver();
};

} // namespace xp2::GameEffects::Requirements

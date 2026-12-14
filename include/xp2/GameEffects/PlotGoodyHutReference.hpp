#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class PlotGoodyHutReference {
public:
    // XP2 declaration 0x23de1d0
    PlotGoodyHutReference();
    // XP2 declaration 0x23de1e0
    PlotGoodyHutReference(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes goody);
    // XP2 declaration 0x23de1f0
    bool operator==(const GameEffects::PlotGoodyHutReference & other) const;
    // XP2 declaration 0x23de210
    bool operator<(const GameEffects::PlotGoodyHutReference & other) const;
    // XP2 declaration 0x242f410
    static GameEffects::PlotGoodyHutReference Create(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes eAbility);
private:
    GameEffects::PlotReference Plot;  // 0x0
    GameCore::GoodyHutTypes eGoodyHut;  // 0x8
};

} // namespace xp2::GameEffects

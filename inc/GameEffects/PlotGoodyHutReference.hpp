#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }

#include "GameCore/GoodyHutTypes.hpp"
#include "GameEffects/PlotReference.hpp"

namespace GameEffects {

struct PlotGoodyHutReference {
    GameEffects::PlotReference Plot;
    GameCore::GoodyHutTypes eGoodyHut;
    // XP2 declaration 0x23de1d0
    PlotGoodyHutReference();
    // XP2 declaration 0x23de1e0
    PlotGoodyHutReference(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes goody);
    // XP2 declaration 0x242f410
    static GameEffects::PlotGoodyHutReference Create(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes eAbility);
    // XP2 declaration 0x23de1f0
    bool operator==(const GameEffects::PlotGoodyHutReference & other) const;
    // XP2 declaration 0x23de210
    bool operator<(const GameEffects::PlotGoodyHutReference & other) const;
};

} // namespace GameEffects

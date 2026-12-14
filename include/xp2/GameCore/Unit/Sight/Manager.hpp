#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit::Sight {

class Manager {
    // XP2 declaration 0x2c47a60
    static bool CanSeeDisplacedPlot(GameCore::PlayerTypes ePlayer, const GameCore::Map::Plot::Instance * origin, const GameCore::Map::Plot::Instance * destination, int dX, int dY, bool firstPlot, bool outerRing);
};

} // namespace xp2::GameCore::Unit::Sight

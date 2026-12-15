#pragma once

#include "GameCore/Game/StartingGrants.hpp"

namespace Simulation::TargetObservation {

// Both camp knowledge and the target scan ask for a layer-zero defender
// without an attacking unit. Camp knowledge has no observer.
struct Observer {
    GameCore::PlayerTypes owner;
    const Movement::Relations& relations;
    const GameCore::Map::Player::Visibility::Instance& visibility;
};

GameCore::Unit::Instance* BestDefender(Initialization::StartingGrants&, const PlotCoord&, const Observer*);

} // namespace Simulation::TargetObservation

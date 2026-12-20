#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace Simulation::Initialization { struct Initializer; }

namespace Simulation::Requirements {

const Initialization::Initializer* WMDGame(const Object& context);
int WMDPlayerScore(const GameCore::Player::Instance& player, int turn);

} // namespace Simulation::Requirements

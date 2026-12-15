#pragma once

#include "GameCore/Configuration/Player/Instance.hpp"
#include "Simulation/Initialization/Types.hpp"

namespace Simulation {

// Keep major orders external. These are the same actors admitted by CreateBehaviorTree.
bool operationNpc(const GameCore::Configuration::Player::Instance& config);

} // namespace Simulation

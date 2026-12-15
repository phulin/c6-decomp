#pragma once

#include "GameCore/Game/Initialization.hpp"

namespace Simulation {

// Keep major orders external. These are the same actors admitted by CreateBehaviorTree.
inline bool operationNpc(const GameCore::Configuration::Player::Instance& config) {
    return config.IsMinor() || config.level == Initialization::barbarian || config.level == Initialization::free_cities;
}

} // namespace Simulation

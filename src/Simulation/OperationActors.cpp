#include "Simulation/OperationActors.hpp"

namespace Simulation {

bool operationNpc(const GameCore::Configuration::Player::Instance& config) {
    return config.IsMinor() || config.level == Initialization::barbarian || config.level == Initialization::free_cities;
}

} // namespace Simulation

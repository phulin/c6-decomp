#pragma once

#include "GameCore/Unit/RockBand.hpp"

#include <array>

namespace Simulation::CultureOperations {

std::array<const Plot*, 4> diamond(const GameCore::Map::IInstance& map, const Plot* base);

} // namespace Simulation::CultureOperations

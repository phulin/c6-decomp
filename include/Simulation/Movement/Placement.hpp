#pragma once

#include "GameCore/PlotCoord.hpp"
#include "Simulation/Movement/Types.hpp"

#include <cstdint>
#include <functional>
#include <map>
#include <span>

namespace Simulation::Movement {

using Units = std::map<Id, Unit>;

// The formation overload forwards a fresh filter copy to each unit query.
using PlacementFilter = std::function<bool(const Plot*, const Unit*, const UnitDefinition*)>;
using UnitPlacement = std::function<std::int32_t(const Unit&, const PlotCoord&, std::uint32_t,
    PlotCoord*, std::int32_t, PlacementFilter)>;

using Occupants = std::span<const Unit* const>;

} // namespace Simulation::Movement

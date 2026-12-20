#pragma once

#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Yields.hpp"

namespace Simulation { struct WorkerPlot; }
namespace Simulation {

// One synchronous assignment borrows the caller's scratch storage. Keep
// missing plots in the array so citizen indices still match city hexspace.
WorkerInputs CityWorkers(GameCore::City::Placement& world, GameCore::City::Instance& city,
                         std::vector<WorkerPlot>& plots);

} // namespace Simulation

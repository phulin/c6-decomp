#pragma once

#include "Simulation/PlotYield/Types.hpp"

namespace GameCore::AI { struct ValueManager; }

namespace Simulation::PlotYield {

// XP2 accepts either a collection index or a type hash on yield queries.
[[nodiscard]] const Yield* FindYield(const GameCore::AI::ValueManager&, Hash key);
[[nodiscard]] Index FindYieldIndex(const GameCore::AI::ValueManager&, Hash key);

} // namespace Simulation::PlotYield

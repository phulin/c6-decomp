#pragma once

#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"

namespace Simulation {

// The NPC managers own copyable disconnect functions. Keep one native signal
// handle alive until the manager disconnects or drops its last copy.
NpcGame::Handle BindCampLocation(Initialization::Initializer& game, NpcGame::Receiver receiver);

} // namespace Simulation

#pragma once

namespace GameCore::Game::Climate { struct Manager; }

namespace Simulation {
namespace Initialization { struct Initializer; }
namespace World { struct RandomEvents; }

// Refresh the inputs shared by post-load event compilation and world turns.
void UpdateEventInputs(Initialization::Initializer&, World::RandomEvents&);
void UpdateClimatePlayers(Initialization::Initializer&, GameCore::Game::Climate::Manager&);
} // namespace Simulation

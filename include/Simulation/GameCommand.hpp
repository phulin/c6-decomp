#pragma once

#include <iosfwd>

namespace GameCore::Game { struct Instance; }

namespace Simulation {

// Read and execute one line of externally ordered simulation commands.
void game_command(std::istream& input, std::ostream& output, GameCore::Game::Instance& game);

}  // namespace Simulation

#pragma once

#include <iosfwd>

namespace GameCore::Game {
struct RandomEvents;
namespace Climate { struct Manager; }
}
namespace Simulation::Initialization { struct Initializer; }

namespace Serialization {

std::ostream& Write(std::ostream&, const GameCore::Game::Climate::Manager&);
std::istream& Read(std::istream&, GameCore::Game::Climate::Manager&, int turn);
std::ostream& Write(std::ostream&, const GameCore::Game::RandomEvents&);
std::istream& Read(std::istream&, GameCore::Game::RandomEvents&, Simulation::Initialization::Initializer&);

} // namespace Serialization

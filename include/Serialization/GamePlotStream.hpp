#pragma once

#include "Serialization/Stream.hpp"

namespace GameCore::Game {
struct ArchaeologicalRecord;
struct Archaeology;
struct NationalParks;
struct ParkData;
namespace Fallout {
struct Instance;
struct Manager;
struct NuclearReactors;
}
}

namespace Simulation::Initialization {
struct GameStream;
void RestorePlots(GameStream&);
}

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::Game::ParkData&);
IStream& operator>>(IStream&, GameCore::Game::ParkData&);
OStream& operator<<(OStream&, const GameCore::Game::NationalParks&);
IStream& operator>>(IStream&, GameCore::Game::NationalParks&);

OStream& operator<<(OStream&, const GameCore::Game::ArchaeologicalRecord&);
IStream& operator>>(IStream&, GameCore::Game::ArchaeologicalRecord&);
OStream& operator<<(OStream&, const GameCore::Game::Archaeology&);
IStream& operator>>(IStream&, GameCore::Game::Archaeology&);

OStream& operator<<(OStream&, const GameCore::Game::Fallout::Instance&);
IStream& operator>>(IStream&, GameCore::Game::Fallout::Instance&);
OStream& operator<<(OStream&, const GameCore::Game::Fallout::NuclearReactors&);
IStream& operator>>(IStream&, GameCore::Game::Fallout::NuclearReactors&);
OStream& operator<<(OStream&, const GameCore::Game::Fallout::Manager&);
IStream& operator>>(IStream&, GameCore::Game::Fallout::Manager&);

} // namespace Serialization

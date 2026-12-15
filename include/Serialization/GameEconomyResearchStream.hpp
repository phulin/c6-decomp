#pragma once

#include "Serialization/Stream.hpp"

namespace GameCore::Game {
namespace Economic { struct Manager; }
struct Culture;
struct GreatWork;
struct Techs;
} // namespace GameCore::Game

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::Game::Economic::Manager&);
IStream& operator>>(IStream&, GameCore::Game::Economic::Manager&);
OStream& operator<<(OStream&, const GameCore::Game::GreatWork&);
IStream& operator>>(IStream&, GameCore::Game::GreatWork&);
OStream& operator<<(OStream&, const GameCore::Game::Culture&);
IStream& operator>>(IStream&, GameCore::Game::Culture&);
OStream& operator<<(OStream&, const GameCore::Game::Techs&);
IStream& operator>>(IStream&, GameCore::Game::Techs&);

} // namespace Serialization

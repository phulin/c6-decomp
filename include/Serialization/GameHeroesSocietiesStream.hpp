#pragma once

#include "Serialization/Stream.hpp"

namespace GameCore::Game {
struct HeroesManager;
struct SecretSociety;
struct SecretSocietyManager;
} // namespace GameCore::Game

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::Game::HeroesManager&);
IStream& operator>>(IStream&, GameCore::Game::HeroesManager&);
OStream& operator<<(OStream&, const GameCore::Game::SecretSociety&);
IStream& operator>>(IStream&, GameCore::Game::SecretSociety&);
OStream& operator<<(OStream&, const GameCore::Game::SecretSocietyManager&);
IStream& operator>>(IStream&, GameCore::Game::SecretSocietyManager&);
} // namespace Serialization

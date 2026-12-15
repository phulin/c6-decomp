#pragma once

#include "Serialization/Stream.hpp"

namespace GameCore::ObjectPairing { struct Manager; }
namespace GameCore::Game {
struct NameManager;
namespace Gossip { struct Manager; class TurnVisibility; }
}

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::ObjectPairing::Manager&);
IStream& operator>>(IStream&, GameCore::ObjectPairing::Manager&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::TurnVisibility&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::TurnVisibility&);
OStream& operator<<(OStream&, const GameCore::Game::Gossip::Manager&);
IStream& operator>>(IStream&, GameCore::Game::Gossip::Manager&);
OStream& operator<<(OStream&, const GameCore::Game::NameManager&);
IStream& operator>>(IStream&, GameCore::Game::NameManager&);

} // namespace Serialization

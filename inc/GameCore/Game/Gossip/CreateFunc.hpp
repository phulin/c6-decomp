#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Gossip { struct Occurrence; }

namespace GameCore::Game::Gossip {

using CreateFunc = GameCore::Game::Gossip::Occurrence *();

} // namespace GameCore::Game::Gossip

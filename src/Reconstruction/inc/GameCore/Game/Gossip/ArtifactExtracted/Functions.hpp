#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::ArtifactExtracted {

// XP2 declaration 0x29b7a50
void Handler(GameCore::Unit::Instance * unit, GameCore::Map::Plot::Instance * plot, GameCore::GreatWorkTypes work);
// XP2 declaration 0x29b7ce0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b7bb0
void SubscribeToSignals();
// XP2 declaration 0x29b7c40
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::ArtifactExtracted

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::CampDestroyed {

// XP2 declaration 0x29b89a0
void Handler(GameCore::ImprovementTypes eImprovement, const GameCore::Unit::Instance * unit);
// XP2 declaration 0x29b8c70
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b8b40
void SubscribeToSignals();
// XP2 declaration 0x29b8bd0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::CampDestroyed

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::Gossip::UnitCreated {

// XP2 declaration 0x29c2420
void Handler(const GameCore::Unit::Instance * unit, const GameCore::City::Instance * city);
// XP2 declaration 0x29c27b0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c2680
void SubscribeToSignals();
// XP2 declaration 0x29c2710
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::UnitCreated

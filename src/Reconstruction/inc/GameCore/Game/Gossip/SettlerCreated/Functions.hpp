#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Unit { class Instance; }

namespace GameCore::Game::Gossip::SettlerCreated {

// XP2 declaration 0x29c2140
void Handler(const GameCore::Unit::Instance * unit, const GameCore::City::Instance * city);
// XP2 declaration 0x29c23f0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c22c0
void SubscribeToSignals();
// XP2 declaration 0x29c2350
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SettlerCreated

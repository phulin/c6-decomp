#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::VictoryStrategyChanged {

// XP2 declaration 0x29c27e0
void Handler(const GameCore::Player::Instance & player, int strategy, bool started);
// XP2 declaration 0x29c2b40
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c2a10
void SubscribeToSignals();
// XP2 declaration 0x29c2aa0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::VictoryStrategyChanged

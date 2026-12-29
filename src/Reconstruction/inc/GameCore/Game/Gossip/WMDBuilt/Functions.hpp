#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::WMDBuilt {

// XP2 declaration 0x29c2b70
void Handler(GameCore::Player::Instance * builder, int count);
// XP2 declaration 0x29c2e10
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c2ce0
void SubscribeToSignals();
// XP2 declaration 0x29c2d70
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::WMDBuilt

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::Denounced {

// XP2 declaration 0x29ba700
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB);
// XP2 declaration 0x29ba990
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29ba860
void SubscribeToSignals();
// XP2 declaration 0x29ba8f0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::Denounced

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::Delegation {

// XP2 declaration 0x29ba430
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB);
// XP2 declaration 0x29ba6d0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29ba5a0
void SubscribeToSignals();
// XP2 declaration 0x29ba630
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::Delegation

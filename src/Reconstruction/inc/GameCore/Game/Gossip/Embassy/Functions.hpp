#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::Embassy {

// XP2 declaration 0x29bb320
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB);
// XP2 declaration 0x29bb5c0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bb490
void SubscribeToSignals();
// XP2 declaration 0x29bb520
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::Embassy

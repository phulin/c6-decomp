#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::Gossip::DeclaredFriendship {

// XP2 declaration 0x29ba170
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB);
// XP2 declaration 0x29ba400
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29ba2d0
void SubscribeToSignals();
// XP2 declaration 0x29ba360
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::DeclaredFriendship

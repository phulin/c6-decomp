#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::Gossip::WarPreparation {

// XP2 declaration 0x29c33e0
void Handler(const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent);
// XP2 declaration 0x29c36a0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c3570
void SubscribeToSignals();
// XP2 declaration 0x29c3600
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::WarPreparation

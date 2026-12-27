#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Deal::Item { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::Gossip::TradeRenege {

// XP2 declaration 0x29c1e20
void Handler(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const GameCore::Diplomacy::Deal::Item::Instance & deal);
// XP2 declaration 0x29c2110
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c1fe0
void SubscribeToSignals();
// XP2 declaration 0x29c2070
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::TradeRenege

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal::Item { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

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

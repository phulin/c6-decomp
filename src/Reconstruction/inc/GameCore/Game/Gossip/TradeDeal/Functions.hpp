#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::TradeDeal {

// XP2 declaration 0x29c1ac0
void Handler(GameCore::PlayerTypes playerA, GameCore::PlayerTypes playerB, const GameCore::Diplomacy::Deal::Instance & deal);
// XP2 declaration 0x29c1df0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c1cc0
void SubscribeToSignals();
// XP2 declaration 0x29c1d50
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::TradeDeal

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::AnarchyBegins {

// XP2 declaration 0x29b77b0
void Handler(const GameCore::Player::Instance * player, GameCore::GovernmentTypes eNewGov, GameCore::GovernmentTypes eOldGov, int iTurns);
// XP2 declaration 0x29b7a20
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b78f0
void SubscribeToSignals();
// XP2 declaration 0x29b7980
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::AnarchyBegins

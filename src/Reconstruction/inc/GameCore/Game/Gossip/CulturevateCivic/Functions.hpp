#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::CulturevateCivic {

// XP2 declaration 0x29b9e30
void Handler(const GameCore::Player::Instance * player, GameCore::CivicTypes civic);
// XP2 declaration 0x29ba140
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29ba010
void SubscribeToSignals();
// XP2 declaration 0x29ba0a0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::CulturevateCivic

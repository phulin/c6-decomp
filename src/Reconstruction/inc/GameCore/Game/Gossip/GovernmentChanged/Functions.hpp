#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::GovernmentChanged {

// XP2 declaration 0x29bbb60
void Handler(const GameCore::Player::Instance * player, GameCore::GovernmentTypes eGovernment);
// XP2 declaration 0x29bbdd0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bbca0
void SubscribeToSignals();
// XP2 declaration 0x29bbd30
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::GovernmentChanged

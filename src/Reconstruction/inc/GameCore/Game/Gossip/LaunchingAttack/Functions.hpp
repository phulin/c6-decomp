#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::LaunchingAttack {

// XP2 declaration 0x29bc110
void Handler(const GameCore::Player::Instance & player, GameCore::PlayerTypes opponent, const char * operation);
// XP2 declaration 0x29bc3d0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bc2a0
void SubscribeToSignals();
// XP2 declaration 0x29bc330
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::LaunchingAttack

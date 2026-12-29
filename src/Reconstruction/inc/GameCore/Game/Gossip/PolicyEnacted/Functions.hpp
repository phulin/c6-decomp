#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::PolicyEnacted {

// XP2 declaration 0x29bd920
void Handler(GameCore::Player::Instance * player, GameCore::PolicyTypes policy);
// XP2 declaration 0x29bdc40
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bdb10
void SubscribeToSignals();
// XP2 declaration 0x29bdba0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::PolicyEnacted

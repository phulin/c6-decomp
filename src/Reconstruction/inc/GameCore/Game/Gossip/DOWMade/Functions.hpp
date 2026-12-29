#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::DOWMade {

// XP2 declaration 0x29bad90
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB, GameCore::WarTypes eWarType, bool);
// XP2 declaration 0x29bb020
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29baef0
void SubscribeToSignals();
// XP2 declaration 0x29baf80
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::DOWMade

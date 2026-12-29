#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::DOWReceived {

// XP2 declaration 0x29bb050
void Handler(const GameCore::Player::Instance * playerA, const GameCore::Player::Instance * playerB, GameCore::WarTypes eWarType, bool);
// XP2 declaration 0x29bb2f0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bb1c0
void SubscribeToSignals();
// XP2 declaration 0x29bb250
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::DOWReceived

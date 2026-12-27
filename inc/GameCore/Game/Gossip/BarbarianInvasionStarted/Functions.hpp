#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "GameCore/BarbarianNameTypes.hpp"

namespace GameCore::Game::Gossip::BarbarianInvasionStarted {

// XP2 declaration 0x29b7d10
void Handler(GameCore::BarbarianNameTypes tribe, const GameCore::City::Instance * target);
// XP2 declaration 0x29b7fc0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b7e90
void SubscribeToSignals();
// XP2 declaration 0x29b7f20
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::BarbarianInvasionStarted

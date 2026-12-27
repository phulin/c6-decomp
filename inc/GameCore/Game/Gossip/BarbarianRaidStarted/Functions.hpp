#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "GameCore/BarbarianNameTypes.hpp"

namespace GameCore::Game::Gossip::BarbarianRaidStarted {

// XP2 declaration 0x29b7ff0
void Handler(GameCore::BarbarianNameTypes tribe, const GameCore::City::Instance * target);
// XP2 declaration 0x29b82a0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b8170
void SubscribeToSignals();
// XP2 declaration 0x29b8200
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::BarbarianRaidStarted

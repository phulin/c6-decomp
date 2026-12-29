#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::ProjectStarted {

// XP2 declaration 0x29bdf40
void Handler(const GameCore::City::Instance * city, GameCore::ProjectTypes project);
// XP2 declaration 0x29be200
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29be0d0
void SubscribeToSignals();
// XP2 declaration 0x29be160
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::ProjectStarted

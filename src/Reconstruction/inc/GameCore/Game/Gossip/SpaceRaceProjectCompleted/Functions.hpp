#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::SpaceRaceProjectCompleted {

// XP2 declaration 0x29bf410
void Handler(const GameCore::City::Instance * city, GameCore::ProjectTypes project);
// XP2 declaration 0x29bf6c0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bf590
void SubscribeToSignals();
// XP2 declaration 0x29bf620
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpaceRaceProjectCompleted

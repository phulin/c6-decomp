#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::WonderStarted {

// XP2 declaration 0x29c36d0
void Handler(const GameCore::City::Instance * city, GameCore::BuildingTypes building);
// XP2 declaration 0x29c3990
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c3860
void SubscribeToSignals();
// XP2 declaration 0x29c38f0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::WonderStarted

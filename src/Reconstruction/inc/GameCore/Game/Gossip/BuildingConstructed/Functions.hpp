#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::BuildingConstructed {

// XP2 declaration 0x29b8610
void Handler(const GameCore::City::Instance * city, GameCore::BuildingTypes building, int plotIndex, bool originalConstruction);
// XP2 declaration 0x29b8970
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b8840
void SubscribeToSignals();
// XP2 declaration 0x29b88d0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::BuildingConstructed

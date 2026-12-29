#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::Pillage {

// XP2 declaration 0x29bd570
void Handler(const GameCore::Unit::Instance * unit, GameCore::ImprovementTypes improvement, GameCore::BuildingTypes building, GameCore::DistrictTypes district, int plotIndex);
// XP2 declaration 0x29bd8f0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bd7c0
void SubscribeToSignals();
// XP2 declaration 0x29bd850
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::Pillage

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::RockConcert {

// XP2 declaration 0x29bf0c0
void Handler(GameCore::Unit::Instance * pkBand, GameCore::PlotCoord kLocation, int iTourism, GameCore::RockBandResultTypes eResult);
// XP2 declaration 0x29bf3e0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bf2b0
void SubscribeToSignals();
// XP2 declaration 0x29bf340
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::RockConcert

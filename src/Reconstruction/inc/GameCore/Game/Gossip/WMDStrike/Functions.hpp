#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::WMDStrike {

// XP2 declaration 0x29c3110
void Handler(GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot, GameCore::WMDTypes eWMD);
// XP2 declaration 0x29c33b0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c3280
void SubscribeToSignals();
// XP2 declaration 0x29c3310
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::WMDStrike

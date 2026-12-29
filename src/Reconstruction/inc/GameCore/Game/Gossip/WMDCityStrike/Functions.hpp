#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Map::Plot { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::WMDCityStrike {

// XP2 declaration 0x29c2e40
void Handler(GameCore::City::Instance * city, const GameCore::Map::Plot::Instance * plot, GameCore::WMDTypes eWMD);
// XP2 declaration 0x29c30e0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c2fb0
void SubscribeToSignals();
// XP2 declaration 0x29c3040
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::WMDCityStrike

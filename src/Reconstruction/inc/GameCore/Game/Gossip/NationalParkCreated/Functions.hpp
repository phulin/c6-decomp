#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::NationalParkCreated {

// XP2 declaration 0x29bc690
void Handler(GameCore::PlayerTypes player, GameCore::PlotCoord kCoord);
// XP2 declaration 0x29bc980
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bc850
void SubscribeToSignals();
// XP2 declaration 0x29bc8e0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::NationalParkCreated

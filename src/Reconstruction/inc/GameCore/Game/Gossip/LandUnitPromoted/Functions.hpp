#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::LandUnitPromoted {

// XP2 declaration 0x29bbe00
void Handler(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes ePromotion);
// XP2 declaration 0x29bc0e0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bbfb0
void SubscribeToSignals();
// XP2 declaration 0x29bc040
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::LandUnitPromoted

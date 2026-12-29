#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::Gossip::NavalUnitPromoted {

// XP2 declaration 0x29bcc60
void Handler(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes ePromotion);
// XP2 declaration 0x29bcf40
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bce10
void SubscribeToSignals();
// XP2 declaration 0x29bcea0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::NavalUnitPromoted

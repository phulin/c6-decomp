#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Message { class Handle; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History::OnGreatPersonCreated {

// XP2 declaration 0x29e19c0
void HandleSignal(const GameCore::Unit::Instance * pkUnit, GameCore::GreatPersonIndividualTypes eIndividualType, GameCore::YieldTypes ePatronageYield, int iPatronagePercent);
// XP2 declaration 0x29e1950
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e1b50
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnGreatPersonCreated

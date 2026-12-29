#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Message { class Handle; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History::OnImprovementDestroyedByUnit {

// XP2 declaration 0x29e1fc0
void HandleSignal(GameCore::ImprovementTypes eImprovementType, const GameCore::Unit::Instance * pkUnit);
// XP2 declaration 0x29e1f50
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e2200
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnImprovementDestroyedByUnit

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Message { class Handle; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History::OnUnitTriggerGoodyHut {

// XP2 declaration 0x29e2dd0
void HandleSignal(const GameCore::Unit::Instance * pkUnit, GameCore::GoodyHutTypes eGoodyHutType);
// XP2 declaration 0x29e2d60
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e2ee0
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnUnitTriggerGoodyHut

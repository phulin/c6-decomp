#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Message { class Handle; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History::OnPlotTriggerGoodyHut {

// XP2 declaration 0x29e2f90
void HandleSignal(const GameCore::Map::Plot::Instance * pkPlot, GameCore::GoodyHutTypes eGoodyHutType);
// XP2 declaration 0x29e2f20
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e30a0
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnPlotTriggerGoodyHut

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Message { class Handle; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History::OnFindWonder {

// XP2 declaration 0x29e1dc0
void HandleSignal(GameCore::PlayerTypes ePlayer, GameCore::FeatureTypes eNaturalWonder, GameCore::PlotCoord kLocation);
// XP2 declaration 0x29e1d50
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e1f10
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnFindWonder

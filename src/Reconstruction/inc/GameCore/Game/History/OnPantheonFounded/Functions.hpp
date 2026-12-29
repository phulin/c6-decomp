#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Message { class Handle; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History::OnPantheonFounded {

// XP2 declaration 0x29e22d0
void HandleSignal(GameCore::PlayerTypes ePlayer, GameCore::BeliefTypes eBelief);
// XP2 declaration 0x29e2260
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e23f0
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnPantheonFounded

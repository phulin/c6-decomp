#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Message { class Handle; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History::OnPlayerLevyMilitary {

// XP2 declaration 0x29e27a0
void HandleSignal(GameCore::PlayerTypes eLevyingPlayer, GameCore::PlayerTypes eProvidingPlayer);
// XP2 declaration 0x29e2730
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e2930
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnPlayerLevyMilitary

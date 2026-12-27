#pragma once

#include "Libraries.hpp"

namespace GameCore::Message { class Handle; }

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::History::OnPlayerLevyMilitary {

// XP2 declaration 0x29e27a0
void HandleSignal(GameCore::PlayerTypes eLevyingPlayer, GameCore::PlayerTypes eProvidingPlayer);
// XP2 declaration 0x29e2730
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e2930
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnPlayerLevyMilitary

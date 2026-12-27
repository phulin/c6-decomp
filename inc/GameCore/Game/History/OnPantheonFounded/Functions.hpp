#pragma once

#include "Libraries.hpp"

namespace GameCore::Message { class Handle; }

#include "GameCore/BeliefTypes.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::History::OnPantheonFounded {

// XP2 declaration 0x29e22d0
void HandleSignal(GameCore::PlayerTypes ePlayer, GameCore::BeliefTypes eBelief);
// XP2 declaration 0x29e2260
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e23f0
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnPantheonFounded

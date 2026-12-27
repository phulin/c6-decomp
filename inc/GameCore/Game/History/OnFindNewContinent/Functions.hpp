#pragma once

#include "Libraries.hpp"

namespace GameCore::Message { class Handle; }

#include "GameCore/ContinentTypes.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::History::OnFindNewContinent {

// XP2 declaration 0x29e1c00
void HandleSignal(GameCore::PlayerTypes ePlayer, GameCore::ContinentTypes eContinent);
// XP2 declaration 0x29e1b90
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e1d10
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnFindNewContinent

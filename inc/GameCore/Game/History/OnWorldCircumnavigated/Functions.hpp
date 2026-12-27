#pragma once

#include "Libraries.hpp"

namespace GameCore::Message { class Handle; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::History::OnWorldCircumnavigated {

// XP2 declaration 0x29e3360
void HandleSignal(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation);
// XP2 declaration 0x29e32f0
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e3460
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnWorldCircumnavigated

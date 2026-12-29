#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Message { class Handle; }
namespace GameCore::Player { class Instance; }

namespace GameCore::Game::History::OnPlayersMet {

// XP2 declaration 0x29e2a00
void HandleSignal(const GameCore::Player::Instance * pkFirstPlayer, const GameCore::Player::Instance * pkSecondPlayer);
// XP2 declaration 0x29e2990
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e2d20
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnPlayersMet

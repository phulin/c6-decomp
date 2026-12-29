#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Message { class Handle; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History::OnWarDeclared {

// XP2 declaration 0x29e3150
void HandleSignal(const GameCore::Player::Instance * pkInitator, const GameCore::Player::Instance * pkRecipient, GameCore::WarTypes eWarType, bool bIsJointWar);
// XP2 declaration 0x29e30e0
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e32b0
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnWarDeclared

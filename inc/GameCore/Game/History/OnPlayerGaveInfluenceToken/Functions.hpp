#pragma once

#include "Libraries.hpp"

namespace GameCore::Message { class Handle; }
namespace GameCore::Player { class Instance; }

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::History::OnPlayerGaveInfluenceToken {

// XP2 declaration 0x29e24a0
void HandleSignal(const GameCore::Player::Instance * pkGivingPlayer, const GameCore::Player::Instance * pkReceivingPlayer, int iNumTokens, GameCore::PlayerTypes eSuzerainBeforeChange, bool bLevyActiveBeforeChange);
// XP2 declaration 0x29e2430
GameCore::Message::Handle SubscribeToSignal();
// XP2 declaration 0x29e26f0
void UnsubscribeFromSignal(GameCore::Message::Handle handle);

} // namespace GameCore::Game::History::OnPlayerGaveInfluenceToken

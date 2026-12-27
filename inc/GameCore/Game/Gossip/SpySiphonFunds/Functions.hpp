#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::Gossip::SpySiphonFunds {

// XP2 declaration 0x29c1380
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29c16f0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c15c0
void SubscribeToSignals();
// XP2 declaration 0x29c1650
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpySiphonFunds

#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::Gossip::SpyDisruptRocketry {

// XP2 declaration 0x29bfdc0
void Handler(GameCore::PlayerTypes eSpyPlayer, GameCore::City::Instance * pkCity, bool bDetected);
// XP2 declaration 0x29c0130
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29c0000
void SubscribeToSignals();
// XP2 declaration 0x29c0090
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::SpyDisruptRocketry

#pragma once

#include "Libraries.hpp"

namespace GameCore::Game::Gossip { class Manager; }

#include "GameCore/GreatWorkTypes.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::Gossip::RelicReceived {

// XP2 declaration 0x29be230
void Handler(GameCore::PlayerTypes ePlayer, GameCore::GreatWorkTypes work);
// XP2 declaration 0x29be4b0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29be380
void SubscribeToSignals();
// XP2 declaration 0x29be410
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::RelicReceived

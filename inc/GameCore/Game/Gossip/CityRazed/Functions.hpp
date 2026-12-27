#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::Gossip::CityRazed {

// XP2 declaration 0x29b94e0
void Handler(GameCore::PlayerTypes ePreviousOwner, const GameCore::City::Instance * razedCity);
// XP2 declaration 0x29b9770
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b9640
void SubscribeToSignals();
// XP2 declaration 0x29b96d0
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::CityRazed

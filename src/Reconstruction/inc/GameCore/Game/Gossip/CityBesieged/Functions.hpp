#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::CityBesieged {

// XP2 declaration 0x29b8ca0
void Handler(const GameCore::City::Instance * newCity);
// XP2 declaration 0x29b8ef0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b8dc0
void SubscribeToSignals();
// XP2 declaration 0x29b8e50
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::CityBesieged

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::CityFounded {

// XP2 declaration 0x29b8f20
void Handler(const GameCore::City::Instance * newCity, bool bCopiedCity);
// XP2 declaration 0x29b91c0
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29b9090
void SubscribeToSignals();
// XP2 declaration 0x29b9120
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::CityFounded

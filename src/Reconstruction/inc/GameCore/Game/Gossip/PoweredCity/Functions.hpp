#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Gossip { class Manager; }

namespace GameCore::Game::Gossip::PoweredCity {

// XP2 declaration 0x29bdc70
void Handler(const GameCore::City::Instance * city, bool bFirstTime);
// XP2 declaration 0x29bdf10
void Register(GameCore::Game::Gossip::Manager & kManager);
// XP2 declaration 0x29bdde0
void SubscribeToSignals();
// XP2 declaration 0x29bde70
void UnsubscribeFromSignals();

} // namespace GameCore::Game::Gossip::PoweredCity
